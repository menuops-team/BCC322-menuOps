/**
 * @file Resource.cpp
 * @brief Implements the resource validation and metadata update logic.
 */

#include "Resource.h"

#include <stdexcept>

using namespace std;

Resource::Resource(const Resource& other) {
   setId(other.getId());
    setName(other.getName()); 
}

Resource::Resource(int id, const std::string& name) {
    setId(id);
    setName(name);
}

Resource& Resource::operator=(const Resource& other) {
    if (this != &other) {
        id = other.id;
        name = other.name;
    }
    return *this;
}

Resource::~Resource() = default;

int Resource::getId() const {
    return id;
}
string Resource::getName() const {
    return name;
}

void Resource::setId(int id) {
    if (id <= 0) {
        throw invalid_argument("Resource ID must be positive");
    }
    this->id = id;
}
void Resource::setName(const string& name) {
    if (name.find_first_not_of(" \t\n\r\f\v") == string::npos) {
        throw invalid_argument("Resource name must not be empty or whitespace-only");
    }
    this->name = name;
}

bool Resource::hasId(int id) const { return this->id == id; }
bool Resource::hasName(const string& name) const { return this->name == name; }
