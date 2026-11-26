/**
 * @file ISupplierRepository.h
 * @brief Declares the supplier repository interface.
 */

#ifndef ISUPPLIER_REPOSITORY_H
#define ISUPPLIER_REPOSITORY_H

#include <vector>

class Supplier;

/**
 * @class ISupplierRepository
 * @brief Defines operations for storing and querying suppliers.
 */
class ISupplierRepository {
public:
    /** @brief Destroys the repository through its interface. */
    virtual ~ISupplierRepository() = default;

    /**
     * @brief Stores a supplier.
     * @param supplier Supplier to store. The repository assumes ownership.
     */
    virtual void addSupplier(Supplier* supplier) = 0;

    /**
     * @brief Searches for a supplier by identifier.
     * @param id Identifier to search for.
     * @return Pointer to the supplier, or nullptr if it is not found.
     * @note The returned pointer is borrowed and must not be deleted by the caller.
     */
    virtual Supplier* searchSupplier(int id) const = 0;

    /**
     * @brief Returns the stored suppliers.
     * @return Read-only reference to the supplier collection.
     * @note The repository retains ownership of the pointed-to suppliers.
     */
    virtual const std::vector<Supplier*>& getSuppliers() const = 0;
};

#endif