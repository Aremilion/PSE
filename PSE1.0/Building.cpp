// Building.cpp
#include "Building.h"
#include "Helperfunctie.h"
#include "DesignByContract.h"



Building::Building(const string& name, const string& id, Campus* campus) {
    this->name = trim(name);
    this->identifier = trim(id);
    this->campus = campus;
    ENSURE(isValid(), "Building should have valid data.");
}



bool Building::isValid() const {
    return !name.empty() && !identifier.empty() && campus != nullptr &&
            !isWhitespaceOnly(name) && !isWhitespaceOnly(identifier) ;
}



const string& Building::getName() const { return name; }


const string& Building::getIdentifier() const { return identifier; }


Campus* Building::getCampus() const { return campus; }