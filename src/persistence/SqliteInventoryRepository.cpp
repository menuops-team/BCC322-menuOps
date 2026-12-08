#include "SqliteInventoryRepository.h"

#include <sqlite3.h>
#include <stdexcept>

#include "SqliteSchema.h"

namespace {

using Statement = std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)>;

void checkResult(sqlite3* database, int result, int expected = SQLITE_OK) {
    if (result != expected) {
        throw std::runtime_error(database ? sqlite3_errmsg(database) : sqlite3_errstr(result));
    }
}

void execute(sqlite3* database, const char* sql) {
    checkResult(database, sqlite3_exec(database, sql, nullptr, nullptr, nullptr));
}

Statement prepare(sqlite3* database, const char* sql) {
    sqlite3_stmt* statement = nullptr;
    checkResult(database, sqlite3_prepare_v2(database, sql, -1, &statement, nullptr));
    return Statement(statement, sqlite3_finalize);
}

void bindText(sqlite3* database, sqlite3_stmt* statement, int index, const std::string& value) {
    checkResult(database, sqlite3_bind_text64(statement, index, value.data(), value.size(),
                                              SQLITE_TRANSIENT, SQLITE_UTF8));
}

int insertAndGetId(sqlite3* database, sqlite3_stmt* statement, const char* duplicateMessage) {
    const int result = sqlite3_step(statement);
    if (result == SQLITE_CONSTRAINT && sqlite3_extended_errcode(database) == SQLITE_CONSTRAINT_UNIQUE) {
        throw std::runtime_error(duplicateMessage);
    }
    checkResult(database, result, SQLITE_ROW);
    const int id = sqlite3_column_int(statement, 0);
    checkResult(database, sqlite3_step(statement), SQLITE_DONE);
    return id;
}

void migrate(sqlite3* database) {
    execute(database, "BEGIN IMMEDIATE");
    try {
        int version;
        {
            const auto statement = prepare(database, "PRAGMA user_version");
            checkResult(database, sqlite3_step(statement.get()), SQLITE_ROW);
            version = sqlite3_column_int(statement.get(), 0);
        }

        if (version != 0 && version != 1) {
            throw std::runtime_error("Unsupported MenuOps database version.");
        }

        // The first version may have been opened before supplier support was added.
        execute(database, initialSchema);
        if (version == 0) {
            execute(database, "PRAGMA user_version = 1");
        }
        execute(database, "COMMIT");
    } catch (...) {
        sqlite3_exec(database, "ROLLBACK", nullptr, nullptr, nullptr);
        throw;
    }
}

std::string readText(sqlite3_stmt* statement, int column) {
    const auto* value = reinterpret_cast<const char*>(sqlite3_column_text(statement, column));
    if (value == nullptr) {
        throw std::runtime_error("Could not read a text value from the database.");
    }
    return std::string(value, sqlite3_column_bytes(statement, column));
}

ResourceView readResource(sqlite3_stmt* statement) {
    return {sqlite3_column_int(statement, 0), readText(statement, 1)};
}

SupplierView readSupplier(sqlite3_stmt* statement) {
    return {sqlite3_column_int(statement, 0), readText(statement, 1), readText(statement, 2),
            readText(statement, 3), readText(statement, 4), sqlite3_column_int(statement, 5) != 0};
}

} // namespace

void SqliteInventoryRepository::CloseDatabase::operator()(sqlite3* connection) const noexcept {
    sqlite3_close(connection);
}

SqliteInventoryRepository::SqliteInventoryRepository(const std::string& databasePath) {
    sqlite3* connection = nullptr;
    const int result = sqlite3_open(databasePath.c_str(), &connection);
    database_.reset(connection);
    checkResult(connection, result);
    checkResult(connection, sqlite3_busy_timeout(connection, 5000));
    execute(connection, "PRAGMA foreign_keys = ON");
    migrate(connection);
}

int SqliteInventoryRepository::insertResource(const std::string& name) {
    sqlite3* database = database_.get();
    const auto statement = prepare(database, "INSERT INTO resources(name) VALUES (?) RETURNING id");
    bindText(database, statement.get(), 1, name);
    return insertAndGetId(database, statement.get(), "Resource already exists.");
}

std::optional<ResourceView> SqliteInventoryRepository::findResource(int resourceId) const {
    sqlite3* database = database_.get();
    const auto statement = prepare(database, "SELECT id, name FROM resources WHERE id = ?");
    checkResult(database, sqlite3_bind_int(statement.get(), 1, resourceId));
    const int result = sqlite3_step(statement.get());
    if (result == SQLITE_DONE) {
        return std::nullopt;
    }
    checkResult(database, result, SQLITE_ROW);
    return readResource(statement.get());
}

std::vector<ResourceView> SqliteInventoryRepository::getResources() const {
    sqlite3* database = database_.get();
    const auto statement = prepare(database, "SELECT id, name FROM resources ORDER BY id");
    std::vector<ResourceView> resources;

    int result = sqlite3_step(statement.get());
    while (result == SQLITE_ROW) {
        resources.push_back(readResource(statement.get()));
        result = sqlite3_step(statement.get());
    }
    checkResult(database, result, SQLITE_DONE);
    return resources;
}

bool SqliteInventoryRepository::setShelfLife(int resourceId, int days) {
    sqlite3* database = database_.get();
    const auto statement = prepare(database,
        "UPDATE resources SET shelf_life_days = ? WHERE id = ? RETURNING id");
    checkResult(database, sqlite3_bind_int(statement.get(), 1, days));
    checkResult(database, sqlite3_bind_int(statement.get(), 2, resourceId));
    const int result = sqlite3_step(statement.get());
    if (result == SQLITE_DONE) {
        return false;
    }
    checkResult(database, result, SQLITE_ROW);
    checkResult(database, sqlite3_step(statement.get()), SQLITE_DONE);
    return true;
}

std::optional<int> SqliteInventoryRepository::findShelfLife(int resourceId) const {
    sqlite3* database = database_.get();
    const auto statement = prepare(database, "SELECT shelf_life_days FROM resources WHERE id = ?");
    checkResult(database, sqlite3_bind_int(statement.get(), 1, resourceId));
    const int result = sqlite3_step(statement.get());
    if (result == SQLITE_DONE) {
        return std::nullopt;
    }
    checkResult(database, result, SQLITE_ROW);
    if (sqlite3_column_type(statement.get(), 0) == SQLITE_NULL) {
        return std::nullopt;
    }
    return sqlite3_column_int(statement.get(), 0);
}

int SqliteInventoryRepository::insertSupplier(const std::string& name, const std::string& cnpj,
    const std::string& contact, const std::string& deliveryTerms) {
    sqlite3* database = database_.get();
    const auto statement = prepare(database,
        "INSERT INTO suppliers(name, cnpj, contact, delivery_terms) VALUES (?, ?, ?, ?) RETURNING id");
    bindText(database, statement.get(), 1, name);
    bindText(database, statement.get(), 2, cnpj);
    bindText(database, statement.get(), 3, contact);
    bindText(database, statement.get(), 4, deliveryTerms);
    return insertAndGetId(database, statement.get(), "Supplier already exists.");
}

std::optional<SupplierView> SqliteInventoryRepository::findSupplier(int supplierId) const {
    sqlite3* database = database_.get();
    const auto statement = prepare(database,
        "SELECT id, name, cnpj, contact, delivery_terms, active FROM suppliers WHERE id = ?");
    checkResult(database, sqlite3_bind_int(statement.get(), 1, supplierId));
    const int result = sqlite3_step(statement.get());
    if (result == SQLITE_DONE) {
        return std::nullopt;
    }
    checkResult(database, result, SQLITE_ROW);
    return readSupplier(statement.get());
}

std::vector<SupplierView> SqliteInventoryRepository::getSuppliers() const {
    sqlite3* database = database_.get();
    const auto statement = prepare(database,
        "SELECT id, name, cnpj, contact, delivery_terms, active FROM suppliers ORDER BY id");
    std::vector<SupplierView> suppliers;

    int result = sqlite3_step(statement.get());
    while (result == SQLITE_ROW) {
        suppliers.push_back(readSupplier(statement.get()));
        result = sqlite3_step(statement.get());
    }
    checkResult(database, result, SQLITE_DONE);
    return suppliers;
}
