#ifndef SHELFLIFETABLEBODY_H
#define SHELFLIFETABLEBODY_H

#include "HandleBody.h"
#include <map>

struct ShelfLifeTableBody : public Body {
    std::map<int, int> shelfLifeDays;

    void copyFrom(const ShelfLifeTableBody& other) {
        shelfLifeDays = other.shelfLifeDays;
    }
};

#endif
