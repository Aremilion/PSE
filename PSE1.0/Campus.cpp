// Campus.cpp
#include "Campus.h"
#include <stdexcept>
#include "Helperfunctie.h"
#include "DesignByContract.h"



/**
* @brief Constructor voor Campus.
* @param name  naam van de Campus.
* @param id De identifier van de Campus.
* @post De aangemaakte Campus moet valid zijn.
*     ENSURE(isValid() , "Campus should have valid data.");
*/
Campus::Campus(const string& name, const string& id) {
    this->name = name;
    this->identifier = id;
    ENSURE(isValid(), "Campus should have valid data.");
}

/**
* @brief Deze functie controleert of de huidige Campus geldig is.
* @details Verifieert of er niets uit de constructor nutteloze data bezit.
* @return true als de Campus valid is.
* @pre Alle Campussen hebben een niet lege naam.
* @pre alle Campissen hebben een niet-lege identifier.
* @post Er is een valid Campus object.
*/
bool Campus::isValid() const {
    return !name.empty() && !identifier.empty() &&
        !isWhitespaceOnly(name) && !isWhitespaceOnly(identifier);
}
/**
* @brief Deze functie geeft de naam van de Campus terug.
* @return De naam als string.
* @pre Campus is valid.
*/
const string& Campus::getName() const { return name; }

/**
* @brief Deze functie geeft de identifier van de Campus terug.
* @return De identifier als string.
* @pre Campus is valid.
*/
const string& Campus::getIdentifier() const { return identifier; }