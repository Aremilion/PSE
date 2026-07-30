// Building.cpp
#include "Building.h"
#include "HelperFunctie.h"
#include "DesignByContract.h"



Building::Building(const string& name, const string& id, Campus* campus) {
    this->name = HelperFunctie::trim(name);
    this->identifier = HelperFunctie::trim(id);
    this->campus = campus;
    ENSURE(isValid(), "Building should have valid data.");
}



bool Building::isValid() const {
    return !name.empty() && !identifier.empty() && campus != nullptr &&
            !HelperFunctie::isWhitespaceOnly(name) && !HelperFunctie::isWhitespaceOnly(identifier) ;
}



const string& Building::getName() const {
    REQUIRE(isValid(), "Building must be valid to get its name.");
    return name;
}


const string& Building::getIdentifier() const {
    REQUIRE(isValid(), "Building must be valid to get its identifier.");
    return identifier;
}


Campus* Building::getCampus() const {
    REQUIRE(isValid(), "Building must be valid to get its campus.");
    return campus;
}