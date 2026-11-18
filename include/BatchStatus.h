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
    AVAILABLE,          ///< Batch is valid and available for use.
    NEAR_EXPIRATION,    ///< Batch is close to expiry and should be prioritized.
    EXPIRED,            ///< Batch has already expired.
    DEPLETED            ///< Batch has no remaining quantity.
};

#endif