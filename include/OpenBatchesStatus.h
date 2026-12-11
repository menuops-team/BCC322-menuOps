#ifndef OPEN_BATCHES_STATUS_H
#define OPEN_BATCHES_STATUS_H

/**
 * @file OpenBatchesStatus.h
 * @brief Declares the outcome values for opening shipment batches.
 */

/**
 * @enum OpenBatchesStatus
 * @brief Describes the outcome of attempting to open batches for a shipment.
 *
 * This value type is independent of OpenBatchesResult so domain rules can
 * report their decision without depending on the operation result DTO.
 */
enum class OpenBatchesStatus {
    Opened,             ///< Batches were opened successfully.
    AlreadyOpened,      ///< Batches for this shipment were opened previously.
    ShipmentNotFound,   ///< The shipment does not exist.
    ShipmentNotAccepted,///< The shipment has not been accepted.
    EmptyShipment,      ///< The shipment contains no resources.
    MissingShelfLife,   ///< No valid shelf life is configured for a resource.
    ShelfLifeChanged    ///< A draft's shelf life differs from the current value.
};

#endif
