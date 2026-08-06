// Building.h
#ifndef BUILDING_H
#define BUILDING_H

#include <string>
#include "Campus.h"
using namespace std;

/**
 * @class Building
 * @brief Stelt een gebouw voor op een campus.
 *
 * Een Building heeft een naam en een unieke identifier, en is altijd gekoppeld
 * aan precies één Campus. Zalen (Room) bevinden zich in een Building.
 */
class Building {
private:
    string name;
    string identifier;
    Campus* campus;

public:
    /**
    * @brief Constructor voor Building.
    * @param name  naam van het gebouw.
    * @param id De identifier van de Building.
    * @param campus de campus waar het gebouw zich plaatsvind.
    * @post    ENSURE(isValid(), "Building should have valid data.");
    */
    Building(const string& name, const string& id, Campus* campus);
    /**
    * @brief Deze functie controleert of de huidige Building geldig is.
    * @details Verifieert of er niets uit de constructor nutteloze data bezit.
    * @details Een Building is valid als naam en identifier niet leeg of whitespace zijn,
    *          en de pointer naar de campus niet nullptr is.
    * @return true als de Building valid is.
    */
    bool isValid() const;
    /**
    * @brief Deze functie geeft de name van de Building terug.
    * @return De naam als string.
    * @pre     REQUIRE(isValid(), "Building must be valid to get its name.");
    */
    const string& getName() const;
    /**
    * @brief Deze functie geeft de identifier van de Building terug.
    * @return De identifier als string.
    * @pre     REQUIRE(isValid(), "Building must be valid to get its identifier.");
    */
    const string& getIdentifier() const;
    /**
    * @brief Deze functie geeft de campus van de Building terug.
    * @return De campus als pointer.
    * @pre     REQUIRE(isValid(), "Building must be valid to get its campus.");
    */
    Campus* getCampus() const;
};

#endif