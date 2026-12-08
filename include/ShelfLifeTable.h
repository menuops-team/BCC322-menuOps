/**
 * @file ShelfLifeTable.h
 * @brief Declares the shelf-life registry used to calculate expiration windows.
 */

#ifndef SHELFLIFETABLE_H
#define SHELFLIFETABLE_H

#include <map>

#include "HandleBody.h"
struct ShelfLifeTableBody;

/**
 * @class ShelfLifeTable
 * @brief Stores the shelf-life period associated with each resource identifier.
 */
class ShelfLifeTable {
    friend class UnitShelfLifeTableTests;
private:

public:
    /**
     * @brief Constructs an empty shelf-life table.
     */
    ShelfLifeTable();

    /**
     * @brief Copy constructor.
     * @param other Table to copy from.
     */
    ShelfLifeTable(const ShelfLifeTable& other);

    /**
     * @brief Destroys the shelf-life table.
     */
    virtual ~ShelfLifeTable();

    /**
     * @brief Copies another shelf-life table.
     * @param other Table to assign.
     * @return Reference to this table.
     */
    ShelfLifeTable& operator=(const ShelfLifeTable& other);

    /**
     * @brief Defines the shelf life for a given resource.
     * @param resourceId Identifier of the resource.
     * @param days Number of days the resource remains valid.
     */
    void setShelfLife(int resourceId, int days);

    /**
     * @brief Returns the shelf-life value for a resource.
     * @param resourceId Identifier of the resource.
     * @return Number of days of shelf life or -1 if not found.
     */
    int getShelfLife(int resourceId) const;

    /**
     * @brief Checks whether a resource exists in the table.
     * @param resourceId Identifier to check.
     * @return true if the resource is registered, false otherwise.
     */
    bool containsResource(int resourceId) const;

    /**
     * @brief Removes a resource from the table.
     * @param resourceId Identifier to remove.
     * @return true if the resource was removed, false otherwise.
     */
    bool removeResource(int resourceId);

    /**
     * @brief Removes all resource entries from the table.
     */
    void clear();

private:
    Handle<ShelfLifeTableBody> pImpl_;
};

#endif
