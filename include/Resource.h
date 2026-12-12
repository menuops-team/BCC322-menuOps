/**
 * @file Resource.h
 * @brief Declares the resource entity used by the burger inventory system.
 */

#ifndef RESOURCE_H
#define RESOURCE_H

#include <memory>
#include <string>
#include "IResource.h"

#include "HandleBody.h"
struct ResourceBody;

/**
 * @class Resource
 * @brief Represents a resource type managed by the application.
 */
class Resource : public IResource, public Handle<ResourceBody> {
    friend class UnitResourceTests; ///< Lets the unit tests inspect private state.
    friend class BurgerFactory;
private:

    explicit Resource(const std::string& name);
    Resource(const Resource& other);
    Resource(int id, const std::string& name);

public:
    /** Creates a resource awaiting a persistent identifier. */
    static Resource create(const std::string& name);
    static std::unique_ptr<Resource> restore(int id, const std::string& name);

    /**
     * @brief Assigns another resource to this one.
     * @param other Resource to copy.
     * @return Reference to this resource.
     */
    Resource& operator=(const Resource& other);

    /**
     * @brief Destroys the resource object.
     */
    ~Resource() override;

    /**
     * @brief Returns the resource identifier.
     * @return Resource identifier.
     */
    int getId() const;

    /**
     * @brief Returns the resource name.
     * @return Resource name.
     */
    std::string getName() const;

    /**
     * @brief Sets the resource identifier.
     * @param id New resource identifier.
     * @throws std::invalid_argument If id is not positive.
     */
    void setId(int id);

    /**
     * @brief Sets the resource name.
     * @param name New resource name.
     * @throws std::invalid_argument If name is empty or whitespace only.
     */
    void setName(const std::string& name);
    /**
     * @brief Verifies whether this resource has the specified identifier.
     * @param id Identifier to compare.
     * @return true if the identifiers match, false otherwise.
     */
    bool hasId(int id) const override;

    /**
     * @brief Verifies whether this resource has the specified name.
     * @param name Name to compare.
     * @return true if the names match, false otherwise.
     */
    bool hasName(const std::string& name) const override;

};

#endif
