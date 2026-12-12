#ifndef ISUPPLIER_QUERIES_H
#define ISUPPLIER_QUERIES_H

#include <vector>

#include "ResourceBatchViews.h"

class ISupplierQueries {
public:
    virtual ~ISupplierQueries() = default;
    /** @brief Returns snapshots of all registered suppliers. */
    virtual std::vector<SupplierView> getSuppliers() const = 0;
};

#endif
