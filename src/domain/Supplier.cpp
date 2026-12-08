/**
 * @file Supplier.cpp
 * @brief Implements supplier data management and validation.
 */

#include "../include/Supplier.h"
#include "bodies/SupplierBody.h"
using namespace std;

Supplier::Supplier(const Supplier& other) : pImpl_(other.pImpl_) {}

Supplier::Supplier(int id, const std::string& name, const std::string& cnpj,
    const std::string& contact, const std::string& deliveryTerms) : pImpl_(new SupplierBody) {
    setId(id);
    setName(name);
    setCnpj(cnpj);
    setContact(contact);
    setDeliveryTerms(deliveryTerms);
    setActive(true);
}

Supplier& Supplier::operator=(const Supplier& other) {
    pImpl_ = other.pImpl_;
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
    pImpl_->id = id;
}

void Supplier::setName(const string& name) {
    pImpl_->name = name;
}

void Supplier::setCnpj(const string& cnpj) {
    pImpl_->cnpj = cnpj;
}

void Supplier::setContact(const string& contact) {
    pImpl_->contact = contact;
}

void Supplier::setDeliveryTerms(const string& deliveryTerms) {
    pImpl_->deliveryTerms = deliveryTerms;
}

void Supplier::setActive(bool active) {
    pImpl_->active = active;
}
