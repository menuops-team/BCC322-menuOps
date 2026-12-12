#ifndef IRESOURCE_QUERIES_H
#define IRESOURCE_QUERIES_H

#include <vector>

#include "ResourceBatchViews.h"

class IResourceQueries {
public:
    virtual ~IResourceQueries() = default;
    /** @brief Returns snapshots of all registered resources. */
    virtual std::vector<ResourceView> getResources() const = 0;
};

#endif
