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

void migrate(sqlite3* database) {
    execute(database, "BEGIN IMMEDIATE");
    try {
        int version;
        {
            const auto statement = prepare(database, "PRAGMA user_version");
            checkResult(database, sqlite3_step(statement.get()), SQLITE_ROW);
            version = sqlite3_column_int(statement.get(), 0);
        }

        if (version == 0) {
            execute(database, resourceMigration);
            execute(database, "PRAGMA user_version = 1");
        } else if (version != 1) {
            throw std::runtime_error("Unsupported MenuOps database version.");
        }
        execute(database, "COMMIT");
    } catch (...) {
        sqlite3_exec(database, "ROLLBACK", nullptr, nullptr, nullptr);
        throw;
    }
}

ResourceView readResource(sqlite3_stmt* statement) {
    const auto* name = reinterpret_cast<const char*>(sqlite3_column_text(statement, 1));
    if (name == nullptr) {
        throw std::runtime_error("Could not read the resource name.");
    }
    return {sqlite3_column_int(statement, 0),
            std::string(name, sqlite3_column_bytes(statement, 1))};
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
    checkResult(database, sqlite3_bind_text64(statement.get(), 1, name.data(), name.size(),
                                              SQLITE_TRANSIENT, SQLITE_UTF8));

    const int result = sqlite3_step(statement.get());
    if (result == SQLITE_CONSTRAINT && sqlite3_extended_errcode(database) == SQLITE_CONSTRAINT_UNIQUE) {
        throw std::runtime_error("Resource already exists.");
    }
    checkResult(database, result, SQLITE_ROW);
    const int id = sqlite3_column_int(statement.get(), 0);
    checkResult(database, sqlite3_step(statement.get()), SQLITE_DONE);
    return id;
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
