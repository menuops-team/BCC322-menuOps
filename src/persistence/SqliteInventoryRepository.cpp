/**
 * @file SqliteInventoryRepository.cpp
 * @brief Implements the SqliteInventoryRepository persistence adapter.
 */

#include "SqliteInventoryRepository.h"

#include <sqlite3.h>
#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <utility>

#include "BatchOpeningPolicy.h"
#include "SqliteSchema.h"
#include "bodies/SqliteInventoryRepositoryBody.h"

namespace {

using Statement = std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)>;

/** @brief Converts unexpected SQLite result codes into runtime errors. */
void checkResult(sqlite3* database, int result, int expected = SQLITE_OK) {
    if (result != expected) {
        throw std::runtime_error(database ? sqlite3_errmsg(database) : sqlite3_errstr(result));
    }
}

/** @brief Executes a SQL statement that does not return rows. */
void execute(sqlite3* database, const char* sql) {
    checkResult(database, sqlite3_exec(database, sql, nullptr, nullptr, nullptr));
}

class WriteTransaction {
public:
    /** @brief Begins an immediate transaction to serialize database writes. */
    explicit WriteTransaction(sqlite3* database) : database_(database) {
        execute(database_, "BEGIN IMMEDIATE");
    }

    WriteTransaction(const WriteTransaction&) = delete;
    WriteTransaction& operator=(const WriteTransaction&) = delete;

    /** @brief Rolls back automatically unless the transaction was committed. */
    ~WriteTransaction() {
        if (!committed_) {
            sqlite3_exec(database_, "ROLLBACK", nullptr, nullptr, nullptr);
        }
    }

    /** @brief Commits the transaction and disables rollback. */
    void commit() {
        execute(database_, "COMMIT");
        committed_ = true;
    }

private:
    sqlite3* database_;
    bool committed_ = false;
};

/** @brief Prepares a SQL statement with automatic finalization on scope exit. */
Statement prepare(sqlite3* database, const char* sql) {
    sqlite3_stmt* statement = nullptr;
    checkResult(database, sqlite3_prepare_v2(database, sql, -1, &statement, nullptr));
    return Statement(statement, sqlite3_finalize);
}

/** @brief Binds UTF-8 text with transient ownership to a prepared statement. */
void bindText(sqlite3* database, sqlite3_stmt* statement, int index, const std::string& value) {
    checkResult(database, sqlite3_bind_text64(statement, index, value.data(), value.size(),
                                              SQLITE_TRANSIENT, SQLITE_UTF8));
}

/** @brief Executes an insert, returns its row identifier, and reports duplicates clearly. */
int insertAndGetId(sqlite3* database, sqlite3_stmt* statement, const char* duplicateMessage = nullptr) {
    const int result = sqlite3_step(statement);
    if (duplicateMessage && result == SQLITE_CONSTRAINT &&
        sqlite3_extended_errcode(database) == SQLITE_CONSTRAINT_UNIQUE) {
        throw std::runtime_error(duplicateMessage);
    }
    checkResult(database, result, SQLITE_ROW);
    const int id = sqlite3_column_int(statement, 0);
    checkResult(database, sqlite3_step(statement), SQLITE_DONE);
    return id;
}

/** @brief Executes an update and reports whether it returned a matching row. */
bool updateReturnedRow(sqlite3* database, sqlite3_stmt* statement) {
    const int result = sqlite3_step(statement);
    if (result == SQLITE_DONE) {
        return false;
    }
    checkResult(database, result, SQLITE_ROW);
    checkResult(database, sqlite3_step(statement), SQLITE_DONE);
    return true;
}

/** @brief Adds the unit-price column to databases created by earlier versions. */
void ensureShipmentItemPrices(sqlite3* database) {
    {
        const auto statement = prepare(database,
            "SELECT 1 FROM pragma_table_info('shipment_items') WHERE name = 'unit_purchase_price'");
        const int result = sqlite3_step(statement.get());
        if (result == SQLITE_ROW) return;
        checkResult(database, result, SQLITE_DONE);
    }

    execute(database, R"sql(
        ALTER TABLE shipment_items ADD COLUMN unit_purchase_price REAL NOT NULL DEFAULT 0
            CHECK (unit_purchase_price >= 0 AND unit_purchase_price <= 1.7976931348623157e308)
    )sql");
}

/**
 * @brief Applies the supported SQLite schema migrations atomically.
 * @throws std::runtime_error If the database schema version is unsupported.
 */
void migrate(sqlite3* database) {
    WriteTransaction transaction(database);
    int version;
    {
        const auto statement = prepare(database, "PRAGMA user_version");
        checkResult(database, sqlite3_step(statement.get()), SQLITE_ROW);
        version = sqlite3_column_int(statement.get(), 0);
    }

    if (version != 0 && version != 1) {
        throw std::runtime_error("Unsupported MenuOps database version.");
    }

    // Earlier development builds created only part of the initial schema.
    execute(database, initialSchema);
    ensureShipmentItemPrices(database);
    if (version == 0) {
        execute(database, "PRAGMA user_version = 1");
    }
    transaction.commit();
}

/** @brief Reads a non-null text column, throwing when SQLite returns null. */
std::string readText(sqlite3_stmt* statement, int column) {
    const auto* value = reinterpret_cast<const char*>(sqlite3_column_text(statement, column));
    if (value == nullptr) {
        throw std::runtime_error("Could not read a text value from the database.");
    }
    return std::string(value, sqlite3_column_bytes(statement, column));
}

// Persistence rows are private to this adapter. Neither entity restoration nor SQL
// parsing depends on the shape of a public read projection.
struct ResourceRow {
    int id;
    std::string name;
};

struct SupplierRow {
    int id;
    std::string name;
    std::string cnpj;
    std::string contact;
    std::string deliveryTerms;
    bool active;
};

struct ShipmentRow {
    int id;
    int supplierId;
    Date receiptDate;
    bool accepted;
    std::map<int, double> resources;
    std::map<int, double> unitPurchasePrices;
};

struct BatchRow {
    int id;
    int resourceId;
    int shipmentId;
    double quantity;
    double purchasePrice;
    Date expirationDate;
    BatchStatus status;
};

/** @brief Parses a resource row. */
ResourceRow readResource(sqlite3_stmt* statement) {
    return {sqlite3_column_int(statement, 0), readText(statement, 1)};
}

/** @brief Parses a supplier row. */
SupplierRow readSupplier(sqlite3_stmt* statement) {
    return {sqlite3_column_int(statement, 0), readText(statement, 1), readText(statement, 2),
            readText(statement, 3), readText(statement, 4), sqlite3_column_int(statement, 5) != 0};
}

/** @brief Formats a date as zero-padded ISO 8601 calendar text. */
std::string formatDate(const Date& date) {
    std::ostringstream value;
    value.imbue(std::locale::classic());
    value << std::setfill('0') << std::setw(4) << date.getYear()
          << '-' << std::setw(2) << date.getMonth() << '-' << std::setw(2) << date.getDay();
    return value.str();
}

/** @brief Parses and validates a stored ISO calendar date. */
Date readDate(sqlite3_stmt* statement, int column) {
    std::istringstream value(readText(statement, column));
    value.imbue(std::locale::classic());
    int year, month, day;
    char yearSeparator, monthSeparator;
    if (!(value >> std::noskipws >> year >> yearSeparator >> month >> monthSeparator >> day) ||
        yearSeparator != '-' || monthSeparator != '-' || value.peek() != std::char_traits<char>::eof()) {
        throw std::runtime_error("Invalid stored date.");
    }

    const Date date(day, month, year);
    if (!date.isValid()) {
        throw std::runtime_error("Invalid stored date.");
    }
    return date;
}

constexpr char shipmentRows[] =
    "SELECT s.id, s.supplier_id, s.receipt_date, s.accepted, i.resource_id, i.quantity, i.unit_purchase_price "
    "FROM shipments s LEFT JOIN shipment_items i ON i.shipment_id = s.id ";

/** @brief Groups joined shipment and item rows into persistence rows. */
std::vector<ShipmentRow> readShipments(sqlite3* database, sqlite3_stmt* statement) {
    std::vector<ShipmentRow> shipments;
    int result = sqlite3_step(statement);
    while (result == SQLITE_ROW) {
        const int shipmentId = sqlite3_column_int(statement, 0);
        if (shipments.empty() || shipments.back().id != shipmentId) {
            shipments.push_back({shipmentId, sqlite3_column_int(statement, 1), readDate(statement, 2),
                                 sqlite3_column_int(statement, 3) != 0, {}, {}});
        }
        if (sqlite3_column_type(statement, 4) != SQLITE_NULL) {
            const int resourceId = sqlite3_column_int(statement, 4);
            shipments.back().resources.emplace(resourceId, sqlite3_column_double(statement, 5));
            shipments.back().unitPurchasePrices.emplace(resourceId, sqlite3_column_double(statement, 6));
        }
        result = sqlite3_step(statement);
    }
    checkResult(database, result, SQLITE_DONE);
    return shipments;
}

std::unique_ptr<Shipment> readShipment(sqlite3* database, int shipmentId) {
    const std::string sql = std::string(shipmentRows) + "WHERE s.id = ? ORDER BY i.resource_id";
    const auto statement = prepare(database, sql.c_str());
    checkResult(database, sqlite3_bind_int(statement.get(), 1, shipmentId));
    const auto shipments = readShipments(database, statement.get());
    if (shipments.empty()) return nullptr;

    const ShipmentRow& saved = shipments.front();
    return Shipment::restore(saved.id, saved.supplierId, saved.receiptDate,
                             saved.accepted, saved.resources, saved.unitPurchasePrices);
}

std::optional<int> readShelfLife(sqlite3* database, int resourceId) {
    const auto statement = prepare(database, "SELECT shelf_life_days FROM resources WHERE id = ?");
    checkResult(database, sqlite3_bind_int(statement.get(), 1, resourceId));
    const int result = sqlite3_step(statement.get());
    if (result == SQLITE_DONE) return std::nullopt;
    checkResult(database, result, SQLITE_ROW);
    if (sqlite3_column_type(statement.get(), 0) == SQLITE_NULL) return std::nullopt;
    return sqlite3_column_int(statement.get(), 0);
}

bool shipmentHasBatches(sqlite3* database, int shipmentId) {
    const auto statement = prepare(database, "SELECT EXISTS(SELECT 1 FROM batches WHERE shipment_id = ?)");
    checkResult(database, sqlite3_bind_int(statement.get(), 1, shipmentId));
    checkResult(database, sqlite3_step(statement.get()), SQLITE_ROW);
    return sqlite3_column_int(statement.get(), 0) != 0;
}

std::vector<BatchRow> readBatches(sqlite3* database) {
    const auto statement = prepare(database, R"sql(
        SELECT id, resource_id, shipment_id, quantity, purchase_price, expiration_date, status
        FROM batches ORDER BY id
    )sql");

    std::vector<BatchRow> batches;
    auto* row = statement.get();
    int result = sqlite3_step(row);
    while (result == SQLITE_ROW) {
        batches.push_back({sqlite3_column_int(row, 0), sqlite3_column_int(row, 1),
                           sqlite3_column_int(row, 2), sqlite3_column_double(row, 3),
                           sqlite3_column_double(row, 4), readDate(row, 5),
                           static_cast<BatchStatus>(sqlite3_column_int(row, 6))});
        result = sqlite3_step(row);
    }
    checkResult(database, result, SQLITE_DONE);
    return batches;
}

} // namespace

SqliteInventoryRepository::~SqliteInventoryRepository() = default;

SqliteInventoryRepository::SqliteInventoryRepository(const std::string& databasePath) {
    sqlite3* connection = nullptr;
    const int result = sqlite3_open(databasePath.c_str(), &connection);
    pImpl_->database_.reset(connection);
    checkResult(connection, result);
    checkResult(connection, sqlite3_busy_timeout(connection, 5000));
    execute(connection, "PRAGMA foreign_keys = ON");
    migrate(connection);
}

int SqliteInventoryRepository::insertResource(const Resource& resource) {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    sqlite3* database = pImpl_->database_.get();
    const auto statement = prepare(database, "INSERT INTO resources(name) VALUES (?) RETURNING id");
    bindText(database, statement.get(), 1, resource.getName());
    return insertAndGetId(database, statement.get(), "Resource already exists.");
}

std::unique_ptr<Resource> SqliteInventoryRepository::findResource(int resourceId) const {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    sqlite3* database = pImpl_->database_.get();
    const auto statement = prepare(database, "SELECT id, name FROM resources WHERE id = ?");
    checkResult(database, sqlite3_bind_int(statement.get(), 1, resourceId));
    const int result = sqlite3_step(statement.get());
    if (result == SQLITE_DONE) {
        return nullptr;
    }
    checkResult(database, result, SQLITE_ROW);
    const auto resource = readResource(statement.get());
    return Resource::restore(resource.id, resource.name);
}

std::vector<ResourceView> SqliteInventoryRepository::getResources() const {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    sqlite3* database = pImpl_->database_.get();
    const auto statement = prepare(database, "SELECT id, name FROM resources ORDER BY id");
    std::vector<ResourceView> resources;

    int result = sqlite3_step(statement.get());
    while (result == SQLITE_ROW) {
        auto row = readResource(statement.get());
        resources.push_back({row.id, std::move(row.name)});
        result = sqlite3_step(statement.get());
    }
    checkResult(database, result, SQLITE_DONE);
    return resources;
}

bool SqliteInventoryRepository::setShelfLife(int resourceId, int days) {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    sqlite3* database = pImpl_->database_.get();
    const auto statement = prepare(database,
        "UPDATE resources SET shelf_life_days = ? WHERE id = ? RETURNING id");
    checkResult(database, sqlite3_bind_int(statement.get(), 1, days));
    checkResult(database, sqlite3_bind_int(statement.get(), 2, resourceId));
    return updateReturnedRow(database, statement.get());
}

std::optional<int> SqliteInventoryRepository::findShelfLife(int resourceId) const {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    return readShelfLife(pImpl_->database_.get(), resourceId);
}

int SqliteInventoryRepository::insertSupplier(const Supplier& supplier) {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    sqlite3* database = pImpl_->database_.get();
    const auto statement = prepare(database,
        "INSERT INTO suppliers(name, cnpj, contact, delivery_terms, active) VALUES (?, ?, ?, ?, ?) RETURNING id");
    bindText(database, statement.get(), 1, supplier.getName());
    bindText(database, statement.get(), 2, supplier.getCnpj());
    bindText(database, statement.get(), 3, supplier.getContact());
    bindText(database, statement.get(), 4, supplier.getDeliveryTerms());
    checkResult(database, sqlite3_bind_int(statement.get(), 5, supplier.isActive()));
    return insertAndGetId(database, statement.get(), "Supplier already exists.");
}

std::unique_ptr<Supplier> SqliteInventoryRepository::findSupplier(int supplierId) const {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    sqlite3* database = pImpl_->database_.get();
    const auto statement = prepare(database,
        "SELECT id, name, cnpj, contact, delivery_terms, active FROM suppliers WHERE id = ?");
    checkResult(database, sqlite3_bind_int(statement.get(), 1, supplierId));
    const int result = sqlite3_step(statement.get());
    if (result == SQLITE_DONE) {
        return nullptr;
    }
    checkResult(database, result, SQLITE_ROW);
    const auto supplier = readSupplier(statement.get());
    return Supplier::restore(supplier.id, supplier.name, supplier.cnpj, supplier.contact,
                             supplier.deliveryTerms, supplier.active);
}

std::vector<SupplierView> SqliteInventoryRepository::getSuppliers() const {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    sqlite3* database = pImpl_->database_.get();
    const auto statement = prepare(database,
        "SELECT id, name, cnpj, contact, delivery_terms, active FROM suppliers ORDER BY id");
    std::vector<SupplierView> suppliers;

    int result = sqlite3_step(statement.get());
    while (result == SQLITE_ROW) {
        auto row = readSupplier(statement.get());
        suppliers.push_back({row.id, std::move(row.name), std::move(row.cnpj),
                             std::move(row.contact), std::move(row.deliveryTerms), row.active});
        result = sqlite3_step(statement.get());
    }
    checkResult(database, result, SQLITE_DONE);
    return suppliers;
}

int SqliteInventoryRepository::insertShipment(const Shipment& shipment) {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    sqlite3* database = pImpl_->database_.get();
    WriteTransaction transaction(database);

    const auto statement = prepare(database,
        "INSERT INTO shipments(supplier_id, receipt_date, accepted) VALUES (?, ?, ?) RETURNING id");
    checkResult(database, sqlite3_bind_int(statement.get(), 1, shipment.getSupplierId()));
    bindText(database, statement.get(), 2, formatDate(shipment.getReceiptDate()));
    checkResult(database, sqlite3_bind_int(statement.get(), 3, shipment.isAccepted()));
    const int shipmentId = insertAndGetId(database, statement.get());

    const auto insertItem = prepare(database,
        "INSERT INTO shipment_items(shipment_id, resource_id, quantity, unit_purchase_price) VALUES (?, ?, ?, ?)");
    checkResult(database, sqlite3_bind_int(insertItem.get(), 1, shipmentId));
    for (const auto& [resourceId, quantity] : shipment.getResources()) {
        checkResult(database, sqlite3_bind_int(insertItem.get(), 2, resourceId));
        checkResult(database, sqlite3_bind_double(insertItem.get(), 3, quantity));
        checkResult(database, sqlite3_bind_double(insertItem.get(), 4, shipment.getUnitPurchasePrice(resourceId)));
        checkResult(database, sqlite3_step(insertItem.get()), SQLITE_DONE);
        checkResult(database, sqlite3_reset(insertItem.get()));
    }

    transaction.commit();
    return shipmentId;
}

std::unique_ptr<Shipment> SqliteInventoryRepository::findShipment(int shipmentId) const {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    return readShipment(pImpl_->database_.get(), shipmentId);
}

std::vector<ShipmentView> SqliteInventoryRepository::getShipments() const {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    sqlite3* database = pImpl_->database_.get();
    const std::string sql = std::string(shipmentRows) + "ORDER BY s.id, i.resource_id";
    const auto statement = prepare(database, sql.c_str());
    auto rows = readShipments(database, statement.get());
    std::vector<ShipmentView> shipments;
    shipments.reserve(rows.size());
    for (auto& row : rows) {
        shipments.push_back({row.id, row.supplierId, row.receiptDate, row.accepted,
                             std::move(row.resources), std::move(row.unitPurchasePrices)});
    }
    return shipments;
}

bool SqliteInventoryRepository::saveShipmentAcceptance(const Shipment& shipment) {
    if (!shipment.isAccepted()) return false;

    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    sqlite3* database = pImpl_->database_.get();
    WriteTransaction transaction(database);
    const auto current = readShipment(database, shipment.getId());
    if (!current || current->getResources() != shipment.getResources()) return false;

    const auto statement = prepare(database, R"sql(
        UPDATE shipments SET accepted = 1
        WHERE id = ? AND accepted = 0
              AND EXISTS (SELECT 1 FROM shipment_items WHERE shipment_id = shipments.id)
        RETURNING id
    )sql");
    checkResult(database, sqlite3_bind_int(statement.get(), 1, shipment.getId()));
    const bool updated = updateReturnedRow(database, statement.get());
    transaction.commit();
    return updated;
}

bool SqliteInventoryRepository::hasBatchesForShipment(int shipmentId) const {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    return shipmentHasBatches(pImpl_->database_.get(), shipmentId);
}

OpenBatchesResult SqliteInventoryRepository::insertBatchesForShipment(
    int shipmentId, const std::vector<BatchDraft>& drafts) {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    sqlite3* database = pImpl_->database_.get();
    WriteTransaction transaction(database);
    const auto shipment = readShipment(database, shipmentId);
    if (!shipment) return {OpenBatchesStatus::ShipmentNotFound, {}};
    const auto blocker = BatchOpeningPolicy::blocker(
        *shipment, shipmentHasBatches(database, shipmentId));
    if (blocker) return {*blocker, {}};
    shipment->validateDrafts(drafts);
    for (const BatchDraft& draft : drafts) {
        const auto shelfLife = readShelfLife(database, draft.resourceId);
        if (!BatchOpeningPolicy::shelfLifeUnchanged(draft, shelfLife)) {
            return {OpenBatchesStatus::ShelfLifeChanged, {}};
        }
    }

    const auto insert = prepare(database, R"sql(
        INSERT INTO batches(shipment_id, resource_id, quantity, purchase_price, expiration_date, status)
        VALUES (?, ?, ?, ?, ?, ?) RETURNING id
    )sql");
    checkResult(database, sqlite3_bind_int(insert.get(), 1, shipmentId));

    OpenBatchesResult result{OpenBatchesStatus::Opened, {}};
    result.batchIds.reserve(drafts.size());
    for (const BatchDraft& draft : drafts) {
        checkResult(database, sqlite3_bind_int(insert.get(), 2, draft.resourceId));
        checkResult(database, sqlite3_bind_double(insert.get(), 3, draft.quantity));
        checkResult(database, sqlite3_bind_double(insert.get(), 4, draft.purchasePrice));
        bindText(database, insert.get(), 5, formatDate(draft.expirationDate));
        checkResult(database, sqlite3_bind_int(insert.get(), 6, static_cast<int>(draft.status)));
        result.batchIds.push_back(insertAndGetId(database, insert.get()));
        checkResult(database, sqlite3_reset(insert.get()));
    }

    transaction.commit();
    return result;
}

std::vector<BatchView> SqliteInventoryRepository::getBatches() const {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    const auto rows = readBatches(pImpl_->database_.get());
    std::vector<BatchView> batches;
    batches.reserve(rows.size());
    for (const auto& row : rows) {
        batches.push_back({row.id, row.resourceId, row.shipmentId, row.quantity,
                           row.purchasePrice, row.expirationDate, row.status});
    }
    return batches;
}

std::vector<Batch> SqliteInventoryRepository::getBatchEntities() const {
    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    const auto rows = readBatches(pImpl_->database_.get());
    std::vector<Batch> batches;
    batches.reserve(rows.size());
    for (const auto& row : rows) {
        batches.emplace_back(row.id, row.resourceId, row.shipmentId, row.quantity,
                             row.purchasePrice, row.expirationDate, row.status);
    }
    return batches;
}

void SqliteInventoryRepository::saveBatchStatuses(const std::vector<Batch>& batches) {
    if (batches.empty()) return;

    const std::lock_guard<std::mutex> lock(pImpl_->mutex_);
    sqlite3* database = pImpl_->database_.get();
    WriteTransaction transaction(database);
    const auto update = prepare(database, "UPDATE batches SET status = ? WHERE id = ? RETURNING id");

    for (const Batch& batch : batches) {
        checkResult(database, sqlite3_bind_int(update.get(), 1, static_cast<int>(batch.getStatus())));
        checkResult(database, sqlite3_bind_int(update.get(), 2, batch.getId()));
        if (!updateReturnedRow(database, update.get())) {
            throw std::runtime_error("Batch not found.");
        }
        checkResult(database, sqlite3_reset(update.get()));
    }

    transaction.commit();
}
