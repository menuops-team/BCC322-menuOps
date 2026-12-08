#ifndef DATEBODY_H
#define DATEBODY_H

#include "HandleBody.h"

struct DateBody : public Body {
    int day;
    int month;
    int year;
};

#endif
