/**
 * @file Supplier.cpp
 * @brief Implements supplier data management and validation.
 */

#include "Supplier.h"

#include <stdexcept>
#include "bodies/SupplierBody.h"
#include "bodies/CopyOnWrite.h"
using namespace std;

/**
 * @brief Constructs Supplier and copies the existing state into the new object.
 */
Supplier::Supplier(const Supplier& other) : Handle<SupplierBody>(other) {}

/**
 * @brief Constructs Supplier and initializes the object.
 */
Supplier::Supplier(int id, const std::string& name, const std::string& cnpj,
    const std::string& contact, const std::string& deliveryTerms) {
    setId(id);
    setName(name);
    setCnpj(cnpj);
    setContact(contact);
    setDeliveryTerms(deliveryTerms);
    setActive(true);
}

/**
 * @brief Assigns another Supplier state to this object.
 */
Supplier& Supplier::operator=(const Supplier& other) {
    Handle<SupplierBody>::operator=(other);
    return *this;
}

Supplier::~Supplier() = default;

int Supplier::getId() const {
    return pImpl_->id;
}

string Supplier::getName() const {
    return pImpl_->name;
}

string Supplier::getCnpj() const {
    return pImpl_->cnpj;
}

string Supplier::getContact() const {
    return pImpl_->contact;
}

string Supplier::getDeliveryTerms() const {
    return pImpl_->deliveryTerms;
}

bool Supplier::isActive() const {
    return pImpl_->active;
}

bool Supplier::canReceiveShipments() const {
    return pImpl_->active;
}

void Supplier::setId(int id) {
    makeUnique(pImpl_);
    pImpl_->id = id;
}

void Supplier::setName(const string& name) {
    makeUnique(pImpl_);
    pImpl_->name = name;
}

void Supplier::setCnpj(const string& cnpj) {
    makeUnique(pImpl_);
    pImpl_->cnpj = cnpj;
}

void Supplier::setContact(const string& contact) {
    makeUnique(pImpl_);
    pImpl_->contact = contact;
}

void Supplier::setDeliveryTerms(const string& deliveryTerms) {
    makeUnique(pImpl_);
    pImpl_->deliveryTerms = deliveryTerms;
}

void Supplier::setActive(bool active) {
    makeUnique(pImpl_);
    pImpl_->active = active;
}

Supplier Supplier::create(const std::string& name, const std::string& cnpj,
                          const std::string& contact, const std::string& deliveryTerms) {
    if (name.empty() || cnpj.empty()) throw std::runtime_error("Invalid supplier data.");
    return Supplier(0, name, cnpj, contact, deliveryTerms);
}

std::unique_ptr<Supplier> Supplier::restore(int id, const std::string& name, const std::string& cnpj,
    const std::string& contact, const std::string& deliveryTerms, bool active) {
    auto supplier = std::unique_ptr<Supplier>(new Supplier(id, name, cnpj, contact, deliveryTerms));
    supplier->setActive(active);
    return supplier;
}
