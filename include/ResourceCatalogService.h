#ifndef RESOURCE_CATALOG_SERVICE_H
#define RESOURCE_CATALOG_SERVICE_H

#include "IResourceCatalog.h"

class IResourceCatalogRepository;

/** Adds resources using only the catalog persistence contract. */
class ResourceCatalogService final : public IResourceCatalog {
public:
    /** The repository is borrowed and must outlive this service. */
    explicit ResourceCatalogService(IResourceCatalogRepository& repository);
    int createResource(const std::string& name) override;

private:
    IResourceCatalogRepository& repository_;
};

#endif
