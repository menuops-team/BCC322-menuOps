#include "BurgerStore.h"
#include "ResourceBatchQueryService.h"
#include "ResourceBatchService.h"
#include "ShipmentDraft.h"
#include "SqliteInventoryRepository.h"

#include <sqlite3.h>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace {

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

void require(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

template <typename Action>
void requireError(Action action, const char* expectedMessage) {
    try {
        action();
    } catch (const std::runtime_error& error) {
        if (std::string(error.what()) != expectedMessage) {
            throw;
        }
        return;
    }
    throw std::runtime_error(std::string("Expected error: ") + expectedMessage);
}

void executeTestSql(const std::string& databasePath, const char* sql) {
    sqlite3* connection = nullptr;
    const int result = sqlite3_open(databasePath.c_str(), &connection);
    const std::unique_ptr<sqlite3, decltype(&sqlite3_close)> database(connection, sqlite3_close);
    require(result == SQLITE_OK, "Could not open the SQLite test fixture.");
    const int status = sqlite3_exec(database.get(), sql, nullptr, nullptr, nullptr);
    require(status == SQLITE_OK, sqlite3_errmsg(database.get()));
}

void testResourcePersistence(const std::string& databasePath) {
    int resourceId;
    {
        SqliteInventoryRepository resources(databasePath);
        BurgerStore store;
        ResourceBatchService commands(store, resources);
        resourceId = commands.createResource("Blend d'Angus");
        require(!resources.findShelfLife(resourceId), "New resources should have no shelf life.");
        commands.setShelfLife(resourceId, 7);
        require(!resources.setShelfLife(resourceId + 1, 7), "An unknown resource was updated.");
    }

    SqliteInventoryRepository resources(databasePath);
    BurgerStore store;
    ResourceBatchService commands(store, resources);
    ResourceBatchQueryService queries(store, resources);

    const auto resource = resources.findResource(resourceId);
    require(resource && resource->name == "Blend d'Angus", "Resource was lost after reopening.");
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
    ShipmentDraft draft(supplierId, Date(28, 10, 2026));
    draft.resources.emplace(resourceId, 20.0);
    const int shipmentId = commands.createShipment(draft);
    require(commands.acceptShipment(shipmentId, {20.0}), "The shipment was not accepted.");
    require(commands.openBatches(shipmentId).size() == 1, "The persisted resource did not produce a batch.");
    const auto batches = queries.getBatches();
    require(batches.size() == 1 && batches.front().expirationDate == Date(4, 11, 2026),
            "Batch expiration should use the saved shelf life.");
}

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
        BurgerStore store;
        ResourceBatchService commands(store, repository);
        const auto resource = repository.findResource(7);
        require(resource && resource->name == "Insumo anterior" && repository.findShelfLife(7) == 5,
                "Opening an earlier database should preserve its resources.");
        supplierId = commands.createSupplier(name, cnpj, contact, terms);
        inactiveId = commands.createSupplier("Fornecedor inativo", "02.345.678/0001-90", "", "");
    }
    executeTestSql(databasePath, "UPDATE suppliers SET active = 0 WHERE cnpj = '02.345.678/0001-90'");

    SqliteInventoryRepository repository(databasePath);
    BurgerStore store;
    ResourceBatchService commands(store, repository);
    ResourceBatchQueryService queries(store, repository);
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
    const int shipmentId = commands.createShipment(supplierId, receiptDate);
    const auto shipments = queries.getShipments();
    require(shipments.size() == 1 && shipments.front().id == shipmentId &&
            shipments.front().supplierId == supplierId, "The shipment should use the saved supplier.");
    requireError([&] {
        commands.createShipment(inactiveId, receiptDate);
    }, "Supplier is inactive.");
    requireError([&] {
        commands.createShipment(inactiveId + 1, receiptDate);
    }, "Supplier not found.");
}

} // namespace

int main() {
    try {
        const TemporaryDirectory directory;
        testResourcePersistence((directory.path / "menuops.sqlite3").u8string());
        testSupplierPersistence((directory.path / "previous-schema.sqlite3").u8string());
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
