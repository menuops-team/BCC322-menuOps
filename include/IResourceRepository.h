#ifndef IRESOURCE_REPOSITORY_H
#define IRESOURCE_REPOSITORY_H

#include <vector>

class Resource;

/** Interface for storing and querying resources. */
class IResourceRepository {
public:
    virtual ~IResourceRepository() = default;
    virtual void addResource(Resource* resource) = 0;
    virtual Resource* searchResource(int id) const = 0;
    virtual const std::vector<Resource*>& getResources() const = 0;
};

#endif
