#ifndef SQLITE_INVENTORY_REPOSITORY_H
#define SQLITE_INVENTORY_REPOSITORY_H

#include <memory>

#include "IInventoryRepository.h"

struct sqlite3;

class SqliteInventoryRepository final : public IInventoryRepository {
public:
    explicit SqliteInventoryRepository(const std::string& databasePath);

    int insertResource(const std::string& name) override;
    std::optional<ResourceView> findResource(int resourceId) const override;
    std::vector<ResourceView> getResources() const override;
    bool setShelfLife(int resourceId, int days) override;
    std::optional<int> findShelfLife(int resourceId) const override;

private:
    struct CloseDatabase {
        void operator()(sqlite3* connection) const noexcept;
    };

    std::unique_ptr<sqlite3, CloseDatabase> database_;
};

#endif
