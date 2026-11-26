/**
 * @file IResourceRepository.h
 * @brief Declares the resource repository interface.
 */

#ifndef IRESOURCE_REPOSITORY_H
#define IRESOURCE_REPOSITORY_H

#include <vector>

class Resource;

/**
 * @class IResourceRepository
 * @brief Defines operations for storing and querying resources.
 */
class IResourceRepository {
public:
    /** @brief Destroys the repository through its interface. */
    virtual ~IResourceRepository() = default;

    /**
     * @brief Stores a resource.
     * @param resource Resource to store. The repository assumes ownership.
     */
    virtual void addResource(Resource* resource) = 0;

    /**
     * @brief Searches for a resource by identifier.
     * @param id Identifier to search for.
     * @return Pointer to the resource, or nullptr if it is not found.
     * @note The returned pointer is borrowed and must not be deleted by the caller.
     */
    virtual Resource* searchResource(int id) const = 0;

    /**
     * @brief Returns the stored resources.
     * @return Read-only reference to the resource collection.
     * @note The repository retains ownership of the pointed-to resources.
     */
    virtual const std::vector<Resource*>& getResources() const = 0;
};

#endif