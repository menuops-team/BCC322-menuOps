#include "BurgerStore.h"
#include "ResourceBatchQueryService.h"
#include "ResourceBatchService.h"
#include "ShipmentDraft.h"
#include "SqliteInventoryRepository.h"

#include <chrono>
#include <filesystem>
#include <iostream>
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

    bool duplicateRejected = false;
    try {
        commands.createResource("Blend d'Angus");
    } catch (const std::runtime_error& error) {
        duplicateRejected = std::string(error.what()) == "Resource already exists.";
    }
    require(duplicateRejected, "A duplicate resource name should be rejected.");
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

} // namespace

int main() {
    try {
        const TemporaryDirectory directory;
        testResourcePersistence((directory.path / "menuops.sqlite3").u8string());
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
