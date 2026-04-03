// Campus.cpp
#include "Campus.h"
#include <stdexcept>

#include "DesignByContract.h"

Campus::Campus(const string& name, const string& id) {
    this->name = name;
    this->identifier = id;
    ENSURE(isValid(), "Campus should have valid data.");
}

bool Campus::isValid() const {
    return !name.empty() && !identifier.empty();
}

const string& Campus::getName() const { return name; }
const string& Campus::getIdentifier() const { return identifier; }