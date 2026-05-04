// Campus.cpp
#include "Campus.h"
#include <stdexcept>
#include "Helperfunctie.h"
#include "DesignByContract.h"




Campus::Campus(const string& name, const string& id) {
    this->name = trim(name);
    this->identifier = trim(id);
    this->campusHasCatering = false;
    ENSURE(isValid(), "Campus should have valid data.");
}


bool Campus::isValid() const {
    //REQUIRE ....
    return !name.empty() && !identifier.empty() &&
        !isWhitespaceOnly(name) && !isWhitespaceOnly(identifier);
}

const string& Campus::getName() const { return name; }


const string& Campus::getIdentifier() const { return identifier; }

bool Campus::getCampusHasCatering() const {
    return campusHasCatering;
}

void Campus::setCampusHasCatering(bool value) {
    this->campusHasCatering = value;
}
