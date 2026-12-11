/**
 * @file ResourceBatchQueryServiceBody.h
 * @brief Declares the private state for ResourceBatchQueryService.
 */

#ifndef RESOURCEBATCHQUERYSERVICEBODY_H
#define RESOURCEBATCHQUERYSERVICEBODY_H

#include "HandleBody.h"
#include "IInventoryRepository.h"

/** @brief Private dependencies retained by ResourceBatchQueryService. */
struct ResourceBatchQueryServiceBody : public Body {
    const IInventoryRepository* inventoryRepository_ = nullptr; ///< Non-owning read repository; must outlive the service.
};

#endif
