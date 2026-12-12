#if defined(USE_LN)
#include "IResourceCatalogRepository.h"
#include "Resource.h"
#include "ResourceCatalogService.h"

class Catalog final : public IResourceCatalogRepository {
public:
    int insertResource(const Resource& resource) override {
        return resource.getName() == "Farinha" ? 5 : 0;
    }
};

int main() {
    Catalog repository;
    ResourceCatalogService service(repository);
    return service.createResource("Farinha") == 5 ? 0 : 1;
}
#elif defined(USE_DA)
#include "Resource.h"
#include "SqliteInventoryRepository.h"

int main() {
    SqliteInventoryRepository repository(":memory:");
    repository.insertResource(Resource::create("Farinha"));
    return repository.getResources().size() == 1 ? 0 : 1;
}
#elif defined(USE_InMemory)
#include "BurgerStore.h"
#include "InMemoryInventoryRepository.h"

int main() {
    BurgerStore store;
    InMemoryInventoryRepository repository(store);
    repository.insertResource(Resource::create("Farinha"));
    return repository.getResources().size() == 1 ? 0 : 1;
}
#elif defined(USE_GUI)
#include "MainWindow.h"
#include <QApplication>

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    MainWindow window({});
    return window.windowTitle().isEmpty() ? 1 : 0;
}
#endif
