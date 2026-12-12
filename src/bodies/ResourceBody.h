/**
 * @file ResourceBody.h
 * @brief Declares the private state for Resource.
 */

#ifndef RESOURCEBODY_H
#define RESOURCEBODY_H

#include "HandleBody.h"
#include <string>

/** @brief Private identity and display data shared by Resource handles. */
struct ResourceBody : public Body {
    int id; ///< Resource identifier.
    std::string name; ///< Resource name.

    /** @brief Copies the identifier and name from another resource body. */
    void copyFrom(const ResourceBody& other) {
        id = other.id;
        name = other.name;
    }
};

#endif
