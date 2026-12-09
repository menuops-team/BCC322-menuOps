/**
 * @file Resource.cpp
 * @brief Implements the resource validation and metadata update logic.
 */

#include "Resource.h"

#include <stdexcept>
#include "bodies/ResourceBody.h"
#include "bodies/CopyOnWrite.h"

using namespace std;

Resource::Resource(const Resource& other) : Handle<ResourceBody>(other) {}

Resource::Resource(int id, const std::string& name) {
    setId(id);
    setName(name);
}

Resource& Resource::operator=(const Resource& other) {
    Handle<ResourceBody>::operator=(other);
    return *this;
}

Resource::~Resource() = default;

int Resource::getId() const {
    return pImpl_->id;
}
string Resource::getName() const {
    return pImpl_->name;
}

void Resource::setId(int id) {
    makeUnique(pImpl_);
    if (id <= 0) {
        throw invalid_argument("Resource ID must be positive");
    }
    pImpl_->id = id;
}
void Resource::setName(const string& name) {
    makeUnique(pImpl_);
    if (name.find_first_not_of(" \t\n\r\f\v") == string::npos) {
        throw invalid_argument("Resource name must not be empty or whitespace-only");
    }
    pImpl_->name = name;
}

bool Resource::hasId(int id) const { return pImpl_->id == id; }
bool Resource::hasName(const string& name) const { return pImpl_->name == name; }
