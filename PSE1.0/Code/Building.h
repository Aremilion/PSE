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
    * @post De aangemaakte Building moet valid zijn.
    *     ENSURE(isValid() , "Building should have valid data.");
    */
    Building(const string& name, const string& id, Campus* campus);
    /**
    * @brief Deze functie controleert of de huidige Building geldig is.
    * @details Verifieert of er niets uit de constructor nutteloze data bezit.
    * @return true als de Building valid is.
    * @pre Alle Buildings hebben een niet lege naam.
    * @pre alle BUildings hebben een niet-lege identifier.
    *  @pre alle Buildings hebben een niet-lege pointer nr de campus.
    */
    bool isValid() const;
    /**
    * @brief Deze functie geeft de name van de Building terug.
    * @return De naam als string.
    * @pre Building is valid.
    */
    const string& getName() const;
    /**
    * @brief Deze functie geeft de identifier van de Building terug.
    * @return De identifier als string.
    * @pre Building is valid.
    */
    const string& getIdentifier() const;
    /**
    * @brief Deze functie geeft de campus van de Building terug.
    * @return De campus als pointer.
    * @pre Building is valid.
    */
    Campus* getCampus() const;
};

#endif