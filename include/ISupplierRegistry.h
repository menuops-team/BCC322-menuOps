#ifndef ISUPPLIER_REGISTRY_H
#define ISUPPLIER_REGISTRY_H

#include <string>

class ISupplierRegistry {
public:
    virtual ~ISupplierRegistry() = default;
    virtual int createSupplier(const std::string& name, const std::string& cnpj,
        const std::string& contact, const std::string& deliveryTerms) = 0;
};

#endif
