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
    return !name.empty() && !identifier.empty() &&
        !HelperFunctie::isWhitespaceOnly(name) && !HelperFunctie::isWhitespaceOnly(identifier);
}

const string& Campus::getName() const {
    REQUIRE(isValid(), "Campus must be valid to get its name.");
    return name;
}


const string& Campus::getIdentifier() const {
    REQUIRE(isValid(), "Campus must be valid to get its identifier.");
    return identifier;
}

bool Campus::getCampusHasCatering() const {
    REQUIRE(isValid(), "Campus must be valid to get its catering flag.");
    return campusHasCatering;
}

void Campus::setCampusHasCatering(bool value) {
    REQUIRE(isValid(), "Campus must be valid before setting its catering flag.");
    this->campusHasCatering = value;
    ENSURE(isValid(), "Campus must remain valid after setting its catering flag.");
    ENSURE(campusHasCatering == value, "Campus::setCampusHasCatering must set the catering flag to exactly the given value.");
}
