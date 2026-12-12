/**
 * @file SupplierBody.h
 * @brief Declares the private state for Supplier.
 */

#ifndef SUPPLIERBODY_H
#define SUPPLIERBODY_H

#include "HandleBody.h"
#include <string>

/** @brief Private registration and contact data shared by Supplier handles. */
struct SupplierBody : public Body {
    int id; ///< Supplier identifier.
    std::string name; ///< Supplier name.
    std::string cnpj; ///< Brazilian corporate taxpayer identifier.
    std::string contact; ///< Contact details.
    std::string deliveryTerms; ///< Agreed delivery conditions.
    bool active; ///< Whether the supplier can receive shipment requests.

    /** @brief Copies every supplier field from another body. */
    void copyFrom(const SupplierBody& other) {
        id = other.id;
        name = other.name;
        cnpj = other.cnpj;
        contact = other.contact;
        deliveryTerms = other.deliveryTerms;
        active = other.active;
    }
};

#endif
