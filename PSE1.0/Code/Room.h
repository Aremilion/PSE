#ifndef ROOM_H
#define ROOM_H

#include <string>
#include <unordered_set>
#include <vector>
#include <chrono>
#include "Campus.h"
#include "Building.h"
#include "Renovation.h"

using namespace std;

/**
 * @class Room
 * @brief Stelt een vergaderzaal voor binnen een gebouw op een campus.
 *
 * Een Room heeft een naam, een unieke identifier, een capaciteit en is gekoppeld
 * aan een Building en een Campus. Renovaties kunnen worden bijgehouden om te
 * bepalen of de zaal beschikbaar is op een bepaalde datum.
 */
class Room {
private:
    string name;
    string identifier;
    int capacity;
    Campus* campus;
    Building* building;
    vector<Renovation> renovations;

public:
    /**
     * @brief Constructor voor Room.
     * @param name De naam van de Room.
     * @param id De identifier van de Room.
     * @param capacity De capaciteit van de Room.
     * @param building Wijzer naar het gebouw waar de Room zich bevindt.
     * @param campus Wijzer naar de campus waar de Room zich bevindt.
     * @post De aangemaakte Room moet valid zijn.
     */
    Room(const string& name, const string& id, int capacity,
         Building* building, Campus* campus);

    /**
     * @brief Geeft de naam van de Room terug.
     * @pre isValid() moet waar zijn.
     * @return De naam als string.
     */
    [[nodiscard]] string getName() const;

    /**
     * @brief Geeft de identifier van de Room terug.
     * @pre isValid() moet waar zijn.
     * @return De identifier als string.
     */
    [[nodiscard]] string getIdentifier() const;

    /**
     * @brief Geeft de capaciteit van de Room terug.
     * @pre isValid() moet waar zijn.
     * @return De capaciteit als integer.
     */
    [[nodiscard]] int getCapacity() const;

    /**
     * @brief Geeft de campus van de Room terug.
     * @pre isValid() moet waar zijn.
     * @return Wijzer naar de Campus.
     */
    [[nodiscard]] Campus* getCampus() const;

    /**
     * @brief Geeft het gebouw van de Room terug.
     * @pre isValid() moet waar zijn.
     * @return Wijzer naar het Building.
     */
    [[nodiscard]] Building* getBuilding() const;

    /**
     * @brief Voegt een Renovation toe aan deze Room.
     * @param r De Renovation om toe te voegen.
     * @pre r.getRoomId() moet gelijk zijn aan de identifier van deze Room.
     * @pre isValid() moet waar zijn.
     */
    void addRenovation(const Renovation& r);

    /**
     * @brief Controleert of deze Room in renovatie is op een gegeven datum.
     * @param date De datum om te controleren.
     * @pre isValid() moet waar zijn.
     * @return true als de Room in renovatie is op die datum, false anders.
     */
    [[nodiscard]] bool isUnderRenovation(chrono::year_month_day date) const;

    /**
     * @brief Controleert of de Room bezet is op basis van een set van bezette ruimtes.
     * @details Bezetting wordt per Room EN per datum bijgehouden, niet enkel per Room,
     *          zodat dezelfde Room op verschillende datums onafhankelijk bezet kan zijn.
     * @param occupiedRooms Set van identifiers van bezette ruimtes, gecombineerd met een datum.
     * @param date De datum waarop de bezetting gecontroleerd wordt.
     * @return true als deze Room op die datum bezet is, false anders.
     * @pre isValid() moet waar zijn.
     * @pre date.ok() moet waar zijn (geldige kalenderdatum).
     */
    [[nodiscard]] bool isOccupied(const unordered_set<string>& occupiedRooms, chrono::year_month_day date) const;

    /**
     * @brief Markeert deze Room als bezet in de gegeven set.
     * @details Bezetting wordt per Room EN per datum geregistreerd, niet enkel per Room,
     *          zodat dezelfde Room op verschillende datums onafhankelijk bezet kan worden.
     * @param occupiedRooms Set van identifiers van bezette ruimtes, gecombineerd met een datum.
     * @param date De datum waarop de bezetting geregistreerd wordt.
     * @pre isValid() moet waar zijn.
     * @pre date.ok() moet waar zijn (geldige kalenderdatum).
     * @post De Room blijft valid na het markeren als bezet.
     * @post isOccupied(occupiedRooms, date) geeft true terug voor deze Room en datum.
     */
    void markOccupied(unordered_set<string>& occupiedRooms, chrono::year_month_day date) const;

    /**
     * @brief Controleert of de Room geldig is.
     * @details Een Room is valid als naam en identifier niet leeg of whitespace zijn,
     *          capaciteit niet negatief is, en campus en building niet nullptr zijn.
     * @return true als de Room valid is, false anders.
     */
    [[nodiscard]] bool isValid() const;
};

#endif