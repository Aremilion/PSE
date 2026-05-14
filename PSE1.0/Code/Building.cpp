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



const string& Building::getName() const { return name; }


const string& Building::getIdentifier() const { return identifier; }


Campus* Building::getCampus() const { return campus; }