#include "ResourceCatalogService.h"

#include "IResourceCatalogRepository.h"
#include "Resource.h"

ResourceCatalogService::ResourceCatalogService(IResourceCatalogRepository& repository)
    : repository_(repository) {}

int ResourceCatalogService::createResource(const std::string& name) {
    return repository_.insertResource(Resource::create(name));
}
