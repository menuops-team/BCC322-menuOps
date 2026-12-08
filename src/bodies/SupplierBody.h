#ifndef SUPPLIERBODY_H
#define SUPPLIERBODY_H

#include "HandleBody.h"
#include <string>

struct SupplierBody : public Body {
    int id;
    std::string name;
    std::string cnpj;
    std::string contact;
    std::string deliveryTerms;
    bool active;
};

#endif
