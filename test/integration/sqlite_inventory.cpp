/**
 * @file sqlite_inventory.cpp
 * @brief Integration tests for SQLite inventory persistence.
 */

#include "BurgerFactory.h"
#include "BatchDraft.h"
#include "DateInput.h"
#include "OpenBatchesResult.h"
#include "ResourceBatchQueryService.h"
#include "ResourceBatchService.h"
#include "Shipment.h"
#include "ShipmentDraft.h"
#include "SqliteInventoryRepository.h"

#include <sqlite3.h>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

namespace {

/** @brief Creates a temporary directory and removes it when the fixture is destroyed. */
class TemporaryDirectory {
public:
    TemporaryDirectory()
        : path(std::filesystem::temp_directory_path() /
               ("menuops-sqlite-" + std::to_string(
                    std::chrono::steady_clock::now().time_since_epoch().count()))) {
        if (!std::filesystem::create_directory(path)) {
            throw std::runtime_error("Could not create a temporary test directory.");
        }
    }

    ~TemporaryDirectory() {
        std::error_code error;
        std::filesystem::remove_all(path, error);
    }

    const std::filesystem::path path;
};

/** @brief Fails the current integration test when a condition is false. */
void require(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

/** @brief Converts a domain date to the application input value. */
DateInput inputDate(const Date& date) {
    return {date.getDay(), date.getMonth(), date.getYear()};
}

/** @brief Seeds an empty shipment directly in the repository for defensive tests. */
int insertEmptyShipmentForTest(SqliteInventoryRepository& repository, int supplierId,
                               const Date& receiptDate) {
    return repository.insertShipment(Shipment::create(supplierId, receiptDate));
}

/** @brief Verifies that an action throws an exception with the expected message. */
template <typename Action>
void requireError(Action action, const char* expectedMessage) {
    try {
        action();
    } catch (const std::exception& error) {
        if (std::string(error.what()) != expectedMessage) {
            throw;
        }
        return;
    }
    throw std::runtime_error(std::string("Expected error: ") + expectedMessage);
}

/** @brief Executes SQL used to prepare or migrate an integration-test database. */
void executeTestSql(const std::string& databasePath, const char* sql) {
    sqlite3* connection = nullptr;
    const int result = sqlite3_open(databasePath.c_str(), &connection);
    const std::unique_ptr<sqlite3, decltype(&sqlite3_close)> database(connection, sqlite3_close);
    require(result == SQLITE_OK, "Could not open the SQLite test fixture.");
    const int status = sqlite3_exec(database.get(), sql, nullptr, nullptr, nullptr);
    require(status == SQLITE_OK, sqlite3_errmsg(database.get()));
}

/** @brief Verifies that resources and shelf-life data persist after reopening SQLite. */
void testResourcePersistence(const std::string& databasePath) {
    int resourceId;
    {
        SqliteInventoryRepository resources(databasePath);
        ResourceBatchService commands(resources);
        resourceId = commands.createResource("Blend d'Angus");
        require(!resources.findShelfLife(resourceId), "New resources should have no shelf life.");
        commands.setShelfLife(resourceId, 7);
        require(!resources.setShelfLife(resourceId + 1, 7), "An unknown resource was updated.");
    }

    SqliteInventoryRepository resources(databasePath);
    ResourceBatchService commands(resources);
    ResourceBatchQueryService queries(resources);

    const auto resource = resources.findResource(resourceId);
    require(resource && resource->getName() == "Blend d'Angus", "Resource was lost after reopening.");
    require(resources.findShelfLife(resourceId) == 7, "Shelf life was lost after reopening.");

    const auto listed = queries.getResources();
    require(listed.size() == 1 && listed.front().id == resourceId &&
            listed.front().name == "Blend d'Angus", "The read service did not list the saved resource.");

    requireError([&] {
        commands.createResource("Blend d'Angus");
    }, "Resource already exists.");
    require(queries.getResources().size() == 1, "The duplicate changed the persisted resource list.");
    require(commands.createResource("Pão") > resourceId, "A new resource should get a different ID.");

    const int supplierId = commands.createSupplier("Frigorífico", "123", "Contato", "Semanal");
    ShipmentDraft draft(supplierId, DateInput{28, 10, 2026});
    draft.resources.emplace(resourceId, 20.0);
    const int shipmentId = commands.createShipment(draft);
    require(commands.acceptShipment({shipmentId, {{resourceId, 20.0}}}), "The shipment was not accepted.");
    const auto opened = commands.openBatches(shipmentId);
    require(opened.status == OpenBatchesStatus::Opened && opened.batchIds.size() == 1,
            "The persisted resource did not produce a batch.");
    const auto batches = queries.getBatches();
    require(batches.size() == 1 && batches.front().expirationDate == Date(4, 11, 2026),
            "Batch expiration should use the saved shelf life.");
}

/** @brief Verifies supplier persistence and migration from the previous schema. */
void testSupplierPersistence(const std::string& databasePath) {
    executeTestSql(databasePath, R"sql(
        CREATE TABLE resources (
            id INTEGER PRIMARY KEY CHECK (id BETWEEN 1 AND 2147483647),
            name TEXT NOT NULL UNIQUE,
            shelf_life_days INTEGER
        );
        INSERT INTO resources VALUES (7, 'Insumo anterior', 5);
        PRAGMA user_version = 1;
    )sql");

    const std::string name = "Frigorífico d'Ouro";
    const std::string cnpj = "01.234.567/0001-89";
    const std::string contact = "contato@example.com";
    const std::string terms = "Entrega às terças";
    int supplierId;
    int inactiveId;
    {
        SqliteInventoryRepository repository(databasePath);
        ResourceBatchService commands(repository);
        const auto resource = repository.findResource(7);
        require(resource && resource->getName() == "Insumo anterior" && repository.findShelfLife(7) == 5,
                "Opening an earlier database should preserve its resources.");
        supplierId = commands.createSupplier(name, cnpj, contact, terms);
        inactiveId = commands.createSupplier("Fornecedor inativo", "02.345.678/0001-90", "", "");
    }
    executeTestSql(databasePath, "UPDATE suppliers SET active = 0 WHERE cnpj = '02.345.678/0001-90'");

    SqliteInventoryRepository repository(databasePath);
    ResourceBatchService commands(repository);
    ResourceBatchQueryService queries(repository);
    const auto suppliers = queries.getSuppliers();
    require(suppliers.size() == 2, "Suppliers should remain listed after reopening the database.");
    const auto& supplier = suppliers.front();
    require(supplier.id == supplierId && supplier.name == name && supplier.cnpj == cnpj &&
            supplier.contact == contact && supplier.deliveryTerms == terms && supplier.active,
            "The saved supplier fields did not survive reopening.");
    require(suppliers.back().id == inactiveId && !suppliers.back().active,
            "The inactive supplier status did not survive reopening.");

    requireError([&] {
        commands.createSupplier("Outro fornecedor", cnpj, "", "");
    }, "Supplier already exists.");
    require(queries.getSuppliers().size() == 2, "The duplicate changed the supplier list.");

    const Date receiptDate(28, 10, 2026);
    ShipmentDraft shipmentDraft(supplierId, inputDate(receiptDate));
    shipmentDraft.resources.emplace(7, 1.0);
    const int shipmentId = commands.createShipment(shipmentDraft);
    const auto shipments = queries.getShipments();
    require(shipments.size() == 1 && shipments.front().id == shipmentId &&
            shipments.front().supplierId == supplierId, "The shipment should use the saved supplier.");
    requireError([&] {
        ShipmentDraft inactiveDraft(inactiveId, inputDate(receiptDate));
        inactiveDraft.resources.emplace(7, 1.0);
        commands.createShipment(inactiveDraft);
    }, "Supplier is inactive.");
    requireError([&] {
        ShipmentDraft missingSupplierDraft(inactiveId + 1, inputDate(receiptDate));
        missingSupplierDraft.resources.emplace(7, 1.0);
        commands.createShipment(missingSupplierDraft);
    }, "Supplier not found.");
}

/** @brief Verifies shipment, item, and batch persistence across repository instances. */
void testShipmentPersistence(const std::string& databasePath) {
    const Date receiptDate(29, 2, 2024);
    constexpr double blendPrice = 22.75;
    constexpr double breadPrice = 3.5;
    int supplierId, blendId, breadId, shipmentId, emptyShipmentId;
    {
        SqliteInventoryRepository repository(databasePath);
        ResourceBatchService commands(repository);
        ResourceBatchQueryService queries(repository);
        supplierId = commands.createSupplier("Frigorífico", "03.456.789/0001-01", "", "Semanal");
        blendId = commands.createResource("Blend");
        breadId = commands.createResource("Pão");
        commands.setShelfLife(blendId, 7);
        commands.setShelfLife(breadId, 2);

        auto invalid = Shipment::restore(0, supplierId, receiptDate, false,
            {{blendId, 20.5}, {breadId + 1, 12.0}}, {});
        requireError([&] { repository.insertShipment(*invalid); }, "FOREIGN KEY constraint failed");
        require(queries.getShipments().empty(),
                "A failure on the second item should roll back the whole shipment.");

        ShipmentDraft draft(supplierId, inputDate(receiptDate));
        draft.resources.emplace(breadId, 12.0);
        draft.resources.emplace(blendId, 20.5);
        draft.unitPurchasePrices.emplace(breadId, breadPrice);
        draft.unitPurchasePrices.emplace(blendId, -1.0);
        requireError([&] { commands.createShipment(draft); },
                     "Unit purchase price must be non-negative and finite.");
        require(queries.getShipments().empty(), "An invalid item price should leave the database unchanged.");
        draft.unitPurchasePrices.at(blendId) = blendPrice;
        shipmentId = commands.createShipment(draft);
        emptyShipmentId = insertEmptyShipmentForTest(repository, supplierId, receiptDate);
    }

    {
        SqliteInventoryRepository repository(databasePath);
        SqliteInventoryRepository concurrentReader(databasePath);
        ResourceBatchService commands(repository);
        ResourceBatchQueryService queries(repository);
        const auto shipments = queries.getShipments();
        require(shipments.size() == 2, "The shipments were lost after reopening.");
        const auto& shipment = shipments.front();
        require(shipment.id == shipmentId && shipment.supplierId == supplierId &&
                shipment.receiptDate == receiptDate && !shipment.accepted &&
                shipment.resources.size() == 2 && shipment.resources.at(blendId) == 20.5 &&
                shipment.resources.at(breadId) == 12.0, "The pending shipment fields were not restored.");
        require(shipment.unitPurchasePrices.at(blendId) == blendPrice &&
                shipment.unitPurchasePrices.at(breadId) == breadPrice,
                "Declared prices should survive reopening before acceptance.");
        require(shipments.back().id == emptyShipmentId && shipments.back().resources.empty() &&
                !commands.acceptShipment({emptyShipmentId, {}}),
                "An empty shipment should stay pending.");
        const auto empty = repository.findShipment(emptyShipmentId);
        require(empty && !repository.saveShipmentAcceptance(*empty),
                "The repository should not accept a pending or empty shipment snapshot.");
        require(!commands.acceptShipment({shipmentId, {{blendId, 20.0}, {breadId, 12.0}}}) &&
                !commands.acceptShipment({shipmentId, {{blendId, 20.5}, {breadId, std::numeric_limits<double>::quiet_NaN()}}}),
                "A mismatched measurement should leave the shipment pending.");

        require(!commands.acceptShipment({shipmentId, {{blendId, 20.5}, {breadId + 1000, 12.0}}}) &&
                !commands.acceptShipment({shipmentId, {{blendId, 20.5}}}),
                "Unexpected or missing resource IDs should be rejected.");

        const auto alteredSnapshot = concurrentReader.findShipment(shipmentId);
        require(alteredSnapshot && !alteredSnapshot->isAccepted(), "The shipment should still be pending.");
        alteredSnapshot->addResource(blendId, 1.0);
        require(alteredSnapshot->accept({{breadId, 12.0}, {blendId, 21.5}}) &&
                !concurrentReader.saveShipmentAcceptance(*alteredSnapshot),
                "An altered stale declaration should not be accepted into persistent storage.");
        const auto staleSnapshot = concurrentReader.findShipment(shipmentId);
        require(staleSnapshot && !staleSnapshot->isAccepted(), "The rejected snapshot should remain pending.");
        require(commands.acceptShipment({shipmentId, {{breadId, 12.0}, {blendId, 20.5}}}), "Acceptance did not succeed.");
        require(staleSnapshot->accept({{breadId, 12.0}, {blendId, 20.5}}) &&
                !concurrentReader.saveShipmentAcceptance(*staleSnapshot),
                "A second connection should not accept the same shipment again.");
    }

    std::vector<int> batchIds;
    {
        SqliteInventoryRepository repository(databasePath);
        ResourceBatchService commands(repository);
        ResourceBatchQueryService queries(repository);
        const auto saved = repository.findShipment(shipmentId);
        require(saved && saved->isAccepted() && saved->getResources().size() == 2,
                "Acceptance and the items should survive another restart.");
        require(!commands.acceptShipment({shipmentId, {{breadId, 12.0}, {blendId, 20.5}}}),
                "An accepted shipment should not be accepted again.");

        executeTestSql(databasePath, R"sql(
            CREATE TRIGGER fail_second_batch BEFORE INSERT ON batches
            WHEN NEW.resource_id = (SELECT id FROM resources WHERE name = 'Pão')
            BEGIN
                SELECT RAISE(ABORT, 'Batch write failed');
            END;
        )sql");
        requireError([&] { commands.openBatches(shipmentId); }, "Batch write failed");
        require(queries.getBatches().empty(), "The first batch should be rolled back with the second.");
        executeTestSql(databasePath, "DROP TRIGGER fail_second_batch");

        const auto opened = commands.openBatches(shipmentId);
        batchIds = opened.batchIds;
        const auto duplicateOpen = commands.openBatches(shipmentId);
        require(opened.status == OpenBatchesStatus::Opened && batchIds.size() == 2 &&
                duplicateOpen.status == OpenBatchesStatus::AlreadyOpened && duplicateOpen.batchIds.empty(),
                "An accepted shipment should open all its batches once.");
    }

    {
        SqliteInventoryRepository repository(databasePath);
        ResourceBatchService commands(repository);
        ResourceBatchQueryService queries(repository);
        const auto batches = queries.getBatches();
        require(batches.size() == 2, "Both batches should survive reopening.");
        const auto& blend = batches.front();
        const auto& bread = batches.back();
        require(blend.id == batchIds[0] && blend.resourceId == blendId &&
                blend.shipmentId == shipmentId && blend.quantity == 20.5 && blend.purchasePrice == blendPrice &&
                blend.expirationDate == Date(7, 3, 2024) && blend.status == BatchStatus::AVAILABLE,
                "The blend batch fields were not restored.");
        require(bread.id == batchIds[1] && bread.resourceId == breadId &&
                bread.shipmentId == shipmentId && bread.quantity == 12.0 && bread.purchasePrice == breadPrice &&
                bread.expirationDate == Date(2, 3, 2024) && bread.status == BatchStatus::AVAILABLE,
                "The bread batch fields were not restored.");
        require(commands.openBatches(shipmentId).status == OpenBatchesStatus::AlreadyOpened &&
                repository.insertBatchesForShipment(shipmentId, {}).status == OpenBatchesStatus::AlreadyOpened,
                "Reopening a shipment should keep the existing batches.");

        const auto priority = queries.getPriorityBatches();
        require(priority.size() == 2 && priority[0].id == bread.id && priority[1].id == blend.id,
                "Persisted batches should be prioritized by expiration.");
        commands.reevaluateBatchStatus(DateInput{5, 3, 2024});
    }

    SqliteInventoryRepository repository(databasePath);
    ResourceBatchService commands(repository);
    ResourceBatchQueryService queries(repository);
    const auto batches = queries.getBatches();
    require(batches.size() == 2 && batches[0].status == BatchStatus::NEAR_EXPIRATION &&
            batches[1].status == BatchStatus::EXPIRED, "Reevaluated statuses should survive reopening.");
    const auto queryPriority = queries.getPriorityBatches();
    require(queryPriority.size() == 1 && queryPriority.front().id == batchIds[0],
            "The query service should exclude expired batches from consumption priority.");
}

/** @brief Runs the open-batches result contract against the SQLite adapter. */
void testOpenBatchesContract(const std::string& databasePath) {
    SqliteInventoryRepository repository(databasePath);
    ResourceBatchService commands(repository);
    ResourceBatchQueryService queries(repository);
    const int supplierId = commands.createSupplier("Fornecedor", "99", "", "");
    const int perishableId = commands.createResource("Carne");
    commands.setShelfLife(perishableId, 10);

    require(commands.openBatches(999).status == OpenBatchesStatus::ShipmentNotFound,
            "An unknown shipment should report ShipmentNotFound.");

    ShipmentDraft pendingDraft(supplierId, DateInput{10, 11, 2026});
    pendingDraft.resources.emplace(perishableId, 1.0);
    const int pendingId = commands.createShipment(pendingDraft);
    require(commands.openBatches(pendingId).status == OpenBatchesStatus::ShipmentNotAccepted,
            "A pending shipment should report ShipmentNotAccepted.");

    const int emptyId = repository.insertShipment(*Shipment::restore(0, supplierId,
        Date(10, 11, 2026), true, {}, {}));
    const auto empty = commands.openBatches(emptyId);
    require(empty.status == OpenBatchesStatus::EmptyShipment && empty.batchIds.empty(),
            "An accepted empty shipment should report EmptyShipment.");

    ShipmentDraft acceptedDraft(supplierId, DateInput{10, 11, 2026});
    acceptedDraft.resources.emplace(perishableId, 2.0);
    const int acceptedId = commands.createShipment(acceptedDraft);
    require(commands.acceptShipment({acceptedId, {{perishableId, 2.0}}}),
            "The shipment should be accepted for the open-batches contract.");
    const auto opened = commands.openBatches(acceptedId);
    require(opened.status == OpenBatchesStatus::Opened && opened.batchIds.size() == 1,
            "An accepted shipment with shelf life should open.");
    const auto repeated = commands.openBatches(acceptedId);
    require(repeated.status == OpenBatchesStatus::AlreadyOpened && repeated.batchIds.empty(),
            "An opened shipment should report AlreadyOpened without new IDs.");

    const int noShelfLifeId = commands.createResource("Alface");
    ShipmentDraft missingLifeDraft(supplierId, DateInput{10, 11, 2026});
    missingLifeDraft.resources.emplace(noShelfLifeId, 1.0);
    const int missingLifeShipment = commands.createShipment(missingLifeDraft);
    require(commands.acceptShipment({missingLifeShipment, {{noShelfLifeId, 1.0}}}),
            "The missing-shelf-life shipment should be accepted.");
    require(commands.openBatches(missingLifeShipment).status == OpenBatchesStatus::MissingShelfLife,
            "A missing shelf life should report MissingShelfLife.");

    const int staleShipment = commands.createShipment(acceptedDraft);
    require(commands.acceptShipment({staleShipment, {{perishableId, 2.0}}}),
            "The stale-draft shipment should be accepted.");
    const auto staleSnapshot = repository.findShipment(staleShipment);
    require(static_cast<bool>(staleSnapshot),
            "The accepted shipment should be readable for stale-draft setup.");
    const auto staleDrafts = staleSnapshot->draftBatches({{perishableId, 10}});
    commands.setShelfLife(perishableId, 9);
    require(repository.insertBatchesForShipment(staleShipment, staleDrafts).status ==
                OpenBatchesStatus::ShelfLifeChanged,
            "Changed shelf life should reject stale batch drafts.");
    require(!repository.hasBatchesForShipment(staleShipment),
            "Rejected stale drafts should not create batches.");

    // Match the in-memory contract for the conflicting state: pending takes
    // precedence over an existing batch.
    const std::string insertConflictBatch =
        "INSERT INTO batches(shipment_id, resource_id, quantity, purchase_price, expiration_date, status) VALUES (" +
        std::to_string(pendingId) + ", " + std::to_string(perishableId) +
        ", 1, 0, '2026-11-20', 0)";
    executeTestSql(databasePath, insertConflictBatch.c_str());
    require(commands.openBatches(pendingId).status == OpenBatchesStatus::ShipmentNotAccepted,
            "Pending should take precedence over AlreadyOpened through openBatches.");
    require(repository.insertBatchesForShipment(pendingId, {}).status ==
                OpenBatchesStatus::ShipmentNotAccepted,
            "The SQLite repository should preserve the same status precedence.");
    require(queries.getBatches().size() == 2,
            "Only the opened shipment and the explicitly seeded conflicting batch should exist.");
}

/** @brief Verifies loading and using shipment items without a stored unit price. */
void testLegacyShipmentItemPrice(const std::string& databasePath) {
    int resourceId, shipmentId;
    {
        SqliteInventoryRepository repository(databasePath);
        ResourceBatchService commands(repository);
        resourceId = commands.createResource("Blend");
        commands.setShelfLife(resourceId, 7);
        const int supplierId = commands.createSupplier("Frigorífico", "123", "", "");
        ShipmentDraft draft(supplierId, DateInput{28, 10, 2026});
        draft.resources.emplace(resourceId, 10.0);
        shipmentId = commands.createShipment(draft);
        require(commands.acceptShipment({shipmentId, {{resourceId, 10.0}}}), "Could not create an accepted legacy shipment.");
    }
    executeTestSql(databasePath, "ALTER TABLE shipment_items DROP COLUMN unit_purchase_price");

    SqliteInventoryRepository repository(databasePath);
    ResourceBatchService commands(repository);
    const auto shipment = repository.findShipment(shipmentId);
    require(shipment && shipment->isAccepted() && shipment->getResources().at(resourceId) == 10.0 &&
            shipment->getUnitPurchasePrice(resourceId) == 0.0,
            "Existing shipment items should retain their quantities and get a zero price by default.");
    const auto opened = commands.openBatches(shipmentId);
    require(opened.status == OpenBatchesStatus::Opened && opened.batchIds.size() == 1,
            "The legacy shipment should still open a batch.");
    ResourceBatchQueryService queries(repository);
    const auto batches = queries.getBatches();
    require(batches.size() == 1 && batches.front().purchasePrice == 0.0,
            "A batch opened from a legacy item should use its default price.");
}

} // namespace

/** @brief Runs all SQLite persistence integration tests. */
int main() {
    try {
        const TemporaryDirectory directory;
        testResourcePersistence((directory.path / "menuops.sqlite3").u8string());
        testSupplierPersistence((directory.path / "previous-schema.sqlite3").u8string());
        testShipmentPersistence((directory.path / "shipments.sqlite3").u8string());
        testOpenBatchesContract((directory.path / "open-batches.sqlite3").u8string());
        testLegacyShipmentItemPrice((directory.path / "previous-item-schema.sqlite3").u8string());
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
