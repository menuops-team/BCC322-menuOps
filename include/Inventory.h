/**
 * @file Inventory.h
 * @brief Declares the inventory container that stores batches.
 */

#ifndef INVENTORY_H
#define INVENTORY_H

#include <vector>
#include "Batch.h"

#include "HandleBody.h"
struct InventoryBody;

/**
 * @class Inventory
 * @brief Represents a list of batches that form the current stock state.
 */
class Inventory : public Handle<InventoryBody> {
    friend class UnitHandleBodyTests;
    friend class UnitInventoryTests; ///< Lets the unit tests inspect private state.
private:

public:
    /** @brief Constructs an empty inventory. */
    Inventory();

    /**
     * @brief Creates an inventory initialized with a given batch list.
     * @param batches Initial list of batches.
     */
    explicit Inventory(const std::vector<Batch>& batches);

    /**
     * @brief Copy constructor.
     * @param other Inventory to copy from.
     */
    Inventory(const Inventory& other);

    /**
     * @brief Copies the content of another inventory.
     * @param other Inventory to assign.
     * @return Reference to this inventory.
     */
    Inventory& operator=(const Inventory& other);

    /**
     * @brief Destroys the inventory.
     */
    virtual ~Inventory();

    /**
     * @brief Adds a batch to the inventory.
     * @param batch Batch to store.
     */
    void addBatch(const Batch& batch);

    /**
     * @brief Removes a batch by position.
     * @param index Zero-based index of the batch to remove.
     * @return true if the batch was removed, false otherwise.
     */
    bool removeBatch(int index);

    /**
     * @brief Returns the mutable batch collection.
     * @return Reference to the vector of batches.
     */
    std::vector<Batch>& getBatches();

    /**
     * @brief Returns the read-only batch collection.
     * @return Constant reference to the vector of batches.
     */
    const std::vector<Batch>& getBatches() const;

    /**
     * @brief Returns the number of batches stored.
     * @return Number of batches.
     */
    int getBatchCount() const;

    /**
     * @brief Checks whether the inventory is empty.
     * @return true if there are no batches, false otherwise.
     */
    bool isEmpty() const;

    /**
     * @brief Removes all batches from the inventory.
     */
    void clear();

};

#endif
