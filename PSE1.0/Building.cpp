// Building.cpp
#include "Building.h"
#include "Helperfunctie.h"
#include "DesignByContract.h"


/**
* @brief Constructor voor Building.
* @param name  naam van het gebouw.
* @param id De identifier van de Building.
* @param campus de campus waar het gebouw zich plaatsvind.
* @post De aangemaakte Building moet valid zijn.
*     ENSURE(isValid() , "Building should have valid data.");
*/
Building::Building(const string& name, const string& id, Campus* campus) {
    this->name = name;
    this->identifier = id;
    this->campus = campus;
    ENSURE(isValid(), "Building should have valid data.");
}


/**
* @brief Deze functie controleert of de huidige Building geldig is.
* @details Verifieert of er niets uit de constructor nutteloze data bezit.
* @return true als de Building valid is.
* @pre Alle Buildings hebben een niet lege naam.
* @pre alle BUildings hebben een niet-lege identifier.
*  @pre alle Buildings hebben een niet-lege pointer nr de campus.
*/
bool Building::isValid() const {
    return !name.empty() && !identifier.empty() && campus != nullptr &&
            !isWhitespaceOnly(name) && !isWhitespaceOnly(identifier) ;
}


/**
* @brief Deze functie geeft de name van de Building terug.
* @return De naam als string.
* @pre Building is valid.
*/
const string& Building::getName() const { return name; }

/**
* @brief Deze functie geeft de identifier van de Building terug.
* @return De identifier als string.
* @pre Building is valid.
*/
const string& Building::getIdentifier() const { return identifier; }

/**
* @brief Deze functie geeft de campus van de Building terug.
* @return De campus als pointer.
* @pre Building is valid.
*/
Campus* Building::getCampus() const { return campus; }