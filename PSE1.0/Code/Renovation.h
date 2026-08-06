#ifndef RENOVATION_H
#define RENOVATION_H

#include <string>
#include <chrono>
using namespace std;

/**
 * @class Renovation
 * @brief Registreert een renovatieperiode voor een specifieke zaal.
 *
 * Tijdens een renovatie is een Room niet beschikbaar voor meetings.
 * De periode wordt vastgelegd via een start- en einddatum.
 */
class Renovation {
private:
    string roomId;
    chrono::year_month_day startDate;
    chrono::year_month_day endDate;

public:
    /**
    * @brief Constructor voor Renovation.
    * @param roomId  identifier van de kamer.
    * @param start startdatum van de renovatie.
    * @param end eindddatum van de renovatie
    * @post    ENSURE(isValid(), "Renovation should have valid data.");
    */
    Renovation(const string& roomId,
               chrono::year_month_day start,
               chrono::year_month_day end);

    /**
    * @brief Deze functie controleert of de huidige Renovation geldig is.
    * @details Verifieert of er niets uit de constructor nutteloze data bezit.
    * @details Een Renovation is valid als roomId niet leeg is en startDate niet na endDate valt.
    * @return true als de Renovation valid is.
    */
     [[nodiscard]] bool isValid() const;
    /**
    * @brief Deze functie geeft de Roomid van de Renovation terug.
    * @return De RoomID als string.
    * @pre     REQUIRE(isValid(), "Renovation must be valid to get room ID.");
    */
    [[nodiscard]] const string& getRoomId() const;
    /**
    * @brief Deze functie geeft de startdatum van de Renovation terug.
    * @return De startdatum als chrono::year_month_day.
    * @pre     REQUIRE(isValid(), "Renovation must be valid to get start date.");
    */
    [[nodiscard]] chrono::year_month_day getStartDate() const;
    /**
    * @brief Deze functie geeft de einddatum van de Renovation terug.
    * @return De einddatum als chrono::year_month_day.
    * @pre     REQUIRE(isValid(), "Renovation must be valid to get end date.");
    */
    [[nodiscard]] chrono::year_month_day getEndDate() const;
};

#endif