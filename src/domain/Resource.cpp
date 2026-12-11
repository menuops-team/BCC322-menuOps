/**
 * @file Resource.cpp
 * @brief Implements the resource validation and metadata update logic.
 */

#include "Resource.h"

#include <stdexcept>
#include "bodies/ResourceBody.h"
#include "bodies/CopyOnWrite.h"

using namespace std;

/**
 * @brief Constructs Resource and copies the existing state into the new object.
 */
Resource::Resource(const Resource& other) : Handle<ResourceBody>(other) {}

Resource::Resource(const std::string& name) {
    pImpl_->id = 0;
    setName(name);
}

Resource::Resource(int id, const std::string& name) : Resource(name) {
    setId(id);
}

Resource& Resource::operator=(const Resource& other) {
    Handle<ResourceBody>::operator=(other);
    return *this;
}

/**
 * @copydoc Resource::~Resource
 */
Resource::~Resource() = default;

/**
 * @copydoc Resource::getId
 */
int Resource::getId() const {
    return pImpl_->id;
}
/**
 * @copydoc Resource::getName
 */
string Resource::getName() const {
    return pImpl_->name;
}

/**
 * @copydoc Resource::setId
 */
void Resource::setId(int id) {
    makeUnique(pImpl_);
    if (id <= 0) {
        throw invalid_argument("Resource ID must be positive");
    }
    pImpl_->id = id;
}
/**
 * @copydoc Resource::setName
 */
void Resource::setName(const string& name) {
    makeUnique(pImpl_);
    if (name.find_first_not_of(" \t\n\r\f\v") == string::npos) {
        throw invalid_argument("Resource name must not be empty or whitespace-only");
    }
    pImpl_->name = name;
}

/**
 * @copydoc Resource::hasId
 */
bool Resource::hasId(int id) const { return pImpl_->id == id; }
/**
 * @copydoc Resource::hasName
 */
bool Resource::hasName(const string& name) const { return pImpl_->name == name; }

Resource Resource::create(const std::string& name) {
    try {
        return Resource(name);
    } catch (const std::invalid_argument&) {
        throw std::runtime_error("Invalid resource data.");
    }
}

std::unique_ptr<Resource> Resource::restore(int id, const std::string& name) {
    return std::unique_ptr<Resource>(new Resource(id, name));
}
