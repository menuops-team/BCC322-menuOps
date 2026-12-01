#ifndef IBATCH_H
#define IBATCH_H

/**
 * @file IBatch.h
 * @brief Defines the behavioral contract for an inventory batch.
 */

/**
 * @class IBatch
 * @brief Describes batch usability independently of its representation.
 */
class IBatch {
public:
    /** @brief Destroys the batch through its interface. */
    virtual ~IBatch() = default;

    /**
     * @brief Checks whether the batch can currently be consumed.
     * @return true if the batch is usable; otherwise false.
     */
    virtual bool isUsable() const = 0;
};

#endif
