#ifndef ROOM_H
#define ROOM_H

#include <string>
#include "Campus.h"
#include "Building.h"

using namespace std;

class Room {
private:
    string name;
    string identifier;
    int capacity;
    Campus* campus;
    Building* building;

public:

    /**
    * @brief Constructor voor Room.
    * @param name De naam van de room.
    * @param id De identifier van de room.
    * @param capacity De capaciteit van de room.
    * @pre De aangemaakte Room moet valid zijn.
    */
    Room(const string& name, const string& id, int capacity , Building* building , Campus* campus );

    /**
    * @brief Deze functie geeft de naam van de Room terug.
    * @return De naam van de Room als string.
    * @pre Room is valid.
    */
    [[nodiscard]] string getName() const;

    /**
    * @brief Deze functie geeft de identifier van de Room terug.
    * @return De identifier van de Room als string.
    * @pre Room is valid.
    */
    [[nodiscard]] string getIdentifier() const;

    /**
    * @brief Deze functie geeft de capacity van de Room terug.
    * @return De capacity van de Room als integer.
    * @pre Room is valid.
    */
    [[nodiscard]] int getCapacity() const;

    /**
* @brief Deze functie geeft de campus van de Room terug.
* @return De Campus van de Room als Campus-element.
* @pre Room is valid.
*/
    [[nodiscard]] Campus* getCampus() const;

    /**
* @brief Deze functie geeft de Building van de Room terug.
* @return De Building van de Room als Building element.
* @pre Room is valid.
*/
    [[nodiscard]] Building* getBuilding() const;

    /**
    * @brief Deze functie controleert of de Room geldig is.
    * @details Een Room is valid als de naam en identifier niet leeg of whitespace zijn,
    * en de capaciteit niet negatief is.
    * @return true als de Room valid is, false indien niet.
    */
    [[nodiscard]] bool isValid() const;
};

#endif