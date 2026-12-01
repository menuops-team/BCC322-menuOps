/**
 * @file Supplier.h
 * @brief Declares the supplier entity and its contractual data.
 */

#ifndef SUPPLIER_H
#define SUPPLIER_H

#include <string>
#include "ISupplier.h"

/**
 * @class Supplier
 * @brief Represents a supplier that can provide resources and shipments.
 */
class Supplier : public ISupplier {
    friend class UnitSupplierTests; ///< Lets the unit tests inspect private state.
private:
    int id;
    std::string name;
    std::string cnpj;
    std::string contact;
    std::string deliveryTerms;
    bool active;

public:
    Supplier() = delete;

    /**
     * @brief Copy constructor.
     * @param other Supplier to copy from.
     */
    Supplier(const Supplier& other);

    /**
     * @brief Constructs a supplier with its business information.
     * @param id Unique supplier identifier.
     * @param name Supplier business name.
     * @param cnpj Supplier registry number.
     * @param contact Contact information.
     * @param deliveryTerms Delivery conditions offered by the supplier.
     */
    Supplier(int id, const std::string& name, const std::string& cnpj,
        const std::string& contact, const std::string& deliveryTerms);

    /**
     * @brief Assigns another supplier to this one.
     * @param other Supplier to copy.
     * @return Reference to this supplier.
     */
    Supplier& operator=(const Supplier& other);

    /**
     * @brief Destroys the supplier object.
     */
    ~Supplier() override = default;

    /**
     * @brief Returns the supplier identifier.
     * @return Supplier identifier.
     */
    int getId() const;

    /**
     * @brief Returns the supplier name.
     * @return Supplier name.
     */
    std::string getName() const;

    /**
     * @brief Returns the supplier CNPJ.
     * @return Supplier registration number.
     */
    std::string getCnpj() const;

    /**
     * @brief Returns the contact information.
     * @return Supplier contact.
     */
    std::string getContact() const;

    /**
     * @brief Returns the delivery terms.
     * @return Delivery conditions.
     */
    std::string getDeliveryTerms() const;

    /**
     * @brief Indicates whether the supplier is active.
     * @return true if the supplier is enabled, false otherwise.
     */
    bool isActive() const;

    /**
     * @brief Checks whether this supplier can receive shipment requests.
     * @return true if the supplier is active, false otherwise.
     */
    bool canReceiveShipments() const override;

    /**
     * @brief Sets the supplier identifier.
     * @param id New supplier identifier.
     */
    void setId(int id);

    /**
     * @brief Sets the supplier name.
     * @param name New supplier name.
     */
    void setName(const std::string& name);

    /**
     * @brief Sets the supplier CNPJ.
     * @param cnpj New supplier registry number.
     */
    void setCnpj(const std::string& cnpj);

    /**
     * @brief Sets the contact information.
     * @param contact New supplier contact.
     */
    void setContact(const std::string& contact);

    /**
     * @brief Sets the delivery terms.
     * @param deliveryTerms New delivery conditions.
     */
    void setDeliveryTerms(const std::string& deliveryTerms);

    /**
     * @brief Sets the supplier activity state.
     * @param active true to enable the supplier, false to disable it.
     */
    void setActive(bool active);
};

#endif
