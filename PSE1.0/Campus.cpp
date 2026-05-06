// Campus.cpp
#include "Campus.h"
#include <stdexcept>
#include "HelperFunctie.h"
#include "DesignByContract.h"




Campus::Campus(const string& name, const string& id) {
    this->name = HelperFunctie::trim(name);
    this->identifier = HelperFunctie::trim(id);
    this->campusHasCatering = false;
    ENSURE(isValid(), "Campus should have valid data.");
}


bool Campus::isValid() const {
    //REQUIRE ....
    return !name.empty() && !identifier.empty() &&
        !HelperFunctie::isWhitespaceOnly(name) && !HelperFunctie::isWhitespaceOnly(identifier);
}

const string& Campus::getName() const { return name; }


const string& Campus::getIdentifier() const { return identifier; }

bool Campus::getCampusHasCatering() const {
    return campusHasCatering;
}

void Campus::setCampusHasCatering(bool value) {
    this->campusHasCatering = value;
}
