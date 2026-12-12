#ifndef IRESOURCE_CATALOG_REPOSITORY_H
#define IRESOURCE_CATALOG_REPOSITORY_H

class Resource;

/** Persistence needed to add resources to the catalog. */
class IResourceCatalogRepository {
public:
    virtual ~IResourceCatalogRepository() = default;
    /** Inserts a resource and returns the assigned identifier. */
    virtual int insertResource(const Resource& resource) = 0;
};

#endif
