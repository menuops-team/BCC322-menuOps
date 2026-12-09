#ifndef RESOURCEBODY_H
#define RESOURCEBODY_H

#include "HandleBody.h"
#include <string>

struct ResourceBody : public Body {
    int id;
    std::string name;

    void copyFrom(const ResourceBody& other) {
        id = other.id;
        name = other.name;
    }
};

#endif
