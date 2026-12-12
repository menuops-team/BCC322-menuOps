#ifndef IRESOURCE_CATALOG_H
#define IRESOURCE_CATALOG_H

#include <string>

class IResourceCatalog {
public:
    virtual ~IResourceCatalog() = default;
    virtual int createResource(const std::string& name) = 0;
};

#endif
