/**
 * @file SqliteInventoryRepositoryBody.h
 * @brief Declares the private state for SqliteInventoryRepository.
 */

#ifndef SQLITEINVENTORYREPOSITORYBODY_H
#define SQLITEINVENTORYREPOSITORYBODY_H

#include <memory>
#include <mutex>
#include <sqlite3.h>
#include "HandleBody.h"

/** @brief Private SQLite connection state shared by repository handles. */
struct SqliteInventoryRepositoryBody : public Body {
    /** @brief Closes a database connection when its owning pointer is destroyed. */
    struct CloseDatabase {
        /** @brief Closes the SQLite connection supplied by the owning pointer. */
        void operator()(sqlite3* connection) const noexcept { sqlite3_close(connection); }
    };
    std::unique_ptr<sqlite3, CloseDatabase> database_; ///< Owned SQLite connection.
    mutable std::mutex mutex_; ///< Serializes access to the connection.
};

#endif
