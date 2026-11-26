#ifndef ISUPPLIER_REPOSITORY_H
#define ISUPPLIER_REPOSITORY_H

#include <vector>

class Supplier;

/** Interface for storing and querying suppliers. */
class ISupplierRepository {
public:
    virtual ~ISupplierRepository() = default;
    virtual void addSupplier(Supplier* supplier) = 0;
    virtual Supplier* searchSupplier(int id) const = 0;
    virtual const std::vector<Supplier*>& getSuppliers() const = 0;
};

#endif