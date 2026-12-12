#ifndef IRECEIVING_REPOSITORY_H
#define IRECEIVING_REPOSITORY_H

#include <memory>
#include <optional>
#include <vector>

#include "BatchDraft.h"
#include "OpenBatchesResult.h"
#include "Resource.h"
#include "Shipment.h"
#include "Supplier.h"

/** Persistence needed to receive shipments and atomically open their batches. */
class IReceivingRepository {
public:
    virtual ~IReceivingRepository() = default;
    /** Lookup results are owned copies, or nullptr when absent. */
    virtual std::unique_ptr<Resource> findResource(int resourceId) const = 0;
    /** Returns an owned supplier copy, or nullptr when absent. */
    virtual std::unique_ptr<Supplier> findSupplier(int supplierId) const = 0;
    /** Returns the configured shelf life in days, or an empty optional when absent. */
    virtual std::optional<int> findShelfLife(int resourceId) const = 0;
    /** Persists a shipment and returns its assigned identifier. */
    virtual int insertShipment(const Shipment& shipment) = 0;
    /** Returns an owned shipment copy, or nullptr when absent. */
    virtual std::unique_ptr<Shipment> findShipment(int shipmentId) const = 0;
    /** Saves only if the stored shipment is still pending and matches.
     * @return true if saved; false if it is missing, changed or already accepted.
     */
    virtual bool saveShipmentAcceptance(const Shipment& shipment) = 0;
    /** Checks whether any inventory batches are already stored for the shipment. */
    virtual bool hasBatchesForShipment(int shipmentId) const = 0;
    /** Checks the current shipment and persists the complete set atomically.
     * A failed operation must not persist a partial set of batches.
     */
    virtual OpenBatchesResult insertBatchesForShipment(
        int shipmentId, const std::vector<BatchDraft>& drafts) = 0;
};

#endif
