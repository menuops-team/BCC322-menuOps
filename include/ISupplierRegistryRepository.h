#ifndef ISUPPLIER_REGISTRY_REPOSITORY_H
#define ISUPPLIER_REGISTRY_REPOSITORY_H

class Supplier;

/** Persistence needed to register suppliers. */
class ISupplierRegistryRepository {
public:
    virtual ~ISupplierRegistryRepository() = default;
    /** Inserts a supplier and returns the assigned identifier. */
    virtual int insertSupplier(const Supplier& supplier) = 0;
};

#endif
