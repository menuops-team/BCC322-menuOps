/**
 * @file ResourceBatchServiceBody.h
 * @brief Declares the private state for ResourceBatchService.
 */

#ifndef RESOURCEBATCHSERVICEBODY_H
#define RESOURCEBATCHSERVICEBODY_H

#include "HandleBody.h"
#include "IInventoryRepository.h"

/** @brief Private dependencies retained by ResourceBatchService. */
struct ResourceBatchServiceBody : public Body {
    IInventoryRepository* inventoryRepository = nullptr; ///< Non-owning write repository; must outlive the service.
};

#endif
