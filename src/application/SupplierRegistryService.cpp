#include "SupplierRegistryService.h"

#include "ISupplierRegistryRepository.h"
#include "Supplier.h"

SupplierRegistryService::SupplierRegistryService(ISupplierRegistryRepository& repository)
    : repository_(repository) {}

int SupplierRegistryService::createSupplier(const std::string& name, const std::string& cnpj,
                                         const std::string& contact,
                                         const std::string& deliveryTerms) {
    return repository_.insertSupplier(Supplier::create(name, cnpj, contact, deliveryTerms));
}
