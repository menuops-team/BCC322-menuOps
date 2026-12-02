#ifndef IRESOURCE_H
#define IRESOURCE_H

#include <string>

/**
 * @file IResource.h
 * @brief Defines the behavioral contract for a resource.
 */

/**
 * @class IResource
 * @brief Describes resource identity without prescribing its storage.
 */
class IResource {
public:
    /** @brief Destroys the resource through its interface. */
    virtual ~IResource() = default;

    /**
     * @brief Checks whether this resource has the given identifier.
     * @param id Identifier to compare.
     * @return true if the identifier matches; otherwise false.
     */
    virtual bool hasId(int id) const = 0;

    /**
     * @brief Checks whether this resource has the given name.
     * @param name Name to compare.
     * @return true if the name matches; otherwise false.
     */
    virtual bool hasName(const std::string& name) const = 0;
};

#endif
