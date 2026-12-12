#ifndef SUPPLIER_REGISTRY_SERVICE_H
#define SUPPLIER_REGISTRY_SERVICE_H

#include "ISupplierRegistry.h"

class ISupplierRegistryRepository;

/** Registers suppliers using only the supplier persistence contract. */
class SupplierRegistryService final : public ISupplierRegistry {
public:
    /** The repository is borrowed and must outlive this service. */
    explicit SupplierRegistryService(ISupplierRegistryRepository& repository);
    int createSupplier(const std::string& name, const std::string& cnpj,
        const std::string& contact, const std::string& deliveryTerms) override;

private:
    ISupplierRegistryRepository& repository_;
};

#endif
