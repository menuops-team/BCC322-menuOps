#ifndef SQLITEINVENTORYREPOSITORYBODY_H
#define SQLITEINVENTORYREPOSITORYBODY_H

#include <memory>
#include <mutex>
#include <sqlite3.h>
#include "HandleBody.h"

struct SqliteInventoryRepositoryBody : public Body {
    struct CloseDatabase {
        void operator()(sqlite3* connection) const noexcept { sqlite3_close(connection); }
    };
    std::unique_ptr<sqlite3, CloseDatabase> database_;
    mutable std::mutex mutex_;
};

#endif
