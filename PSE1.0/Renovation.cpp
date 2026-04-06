#include "Renovation.h"
#include "DesignByContract.h"

/**
* @brief Constructor voor Renovation.
* @param roomId  identifier van de kamer.
* @param start startdatum van de renovatie.
* @param end eindddatum van de renovatie
* @post De aangemaakte Renovation moet valid zijn.
*     ENSURE(isValid() , "Renovations should have valid data.");
*/
Renovation::Renovation(const string& roomId,
                       chrono::year_month_day start,
                       chrono::year_month_day end) {
    this->roomId    = roomId;
    this->startDate = start;
    this->endDate   = end;
    ENSURE(isValid(), "Renovation should have valid data.");
}

/**
* @brief Deze functie controleert of de huidige Renovation geldig is.
* @details Verifieert of er niets uit de constructor nutteloze data bezit.
* @return true als de Renovation valid is.
* @pre Alle Renovation hebben een niet lege Roomid.
*  @pre alle einddata vallen na de begindatum.
*/
bool Renovation::isValid() const {
    return !roomId.empty() && startDate <= endDate;
}


/**
* @brief Deze functie geeft de Roomid van de Renovation terug.
* @return De naam als string.
* @pre Renovation is valid.
*/
const string& Renovation::getRoomId() const {
    REQUIRE(isValid(), "Renovation must be valid to get room ID.");
    return roomId;
}

/**
* @brief Deze functie geeft de startdatum van de Renovation terug.
* @return De naam als chrono::year_month_day.
* @pre Renovation is valid.
*/
chrono::year_month_day Renovation::getStartDate() const {
    REQUIRE(isValid(), "Renovation must be valid to get start date.");
    return startDate;
}


/**
* @brief Deze functie geeft de einddatum van de Renovation terug.
* @return De naam als chrono::year_month_day.
* @pre Renovation is valid.
*/
chrono::year_month_day Renovation::getEndDate() const {
    REQUIRE(isValid(), "Renovation must be valid to get end date.");
    return endDate;
}