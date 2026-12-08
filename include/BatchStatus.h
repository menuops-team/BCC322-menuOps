/**
 * @file BatchStatus.h
 * @brief Defines the possible statuses of a product batch.
 */

#ifndef BATCHSTATUS_H
#define BATCHSTATUS_H

/**
 * @enum BatchStatus
 * @brief Indicates the current condition of a batch in inventory.
 */
enum class BatchStatus {
    AVAILABLE = 0,          ///< Batch is valid and available for use.
    NEAR_EXPIRATION = 1,    ///< Batch is close to expiry and should be prioritized.
    EXPIRED = 2,            ///< Batch has already expired.
    DEPLETED = 3            ///< Batch has no remaining quantity.
};

#endif
