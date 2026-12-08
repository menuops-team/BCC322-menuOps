#ifndef RESOURCEBODY_H
#define RESOURCEBODY_H

#include "HandleBody.h"
#include <string>

struct ResourceBody : public Body {
    int id;
    std::string name;
};

#endif
