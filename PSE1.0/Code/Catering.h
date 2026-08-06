#ifndef CATERING_H
#define CATERING_H

#include <string>

/**
 * @class Catering
 * @brief Koppelt een cateringdienst aan een campus en slaat de bijbehorende CO2-kost op.
 *
 * Een Campus kan al dan niet catering aanbieden. Als dat zo is, wordt een Catering-object
 * aangemaakt met de campus-identifier en de CO2-uitstoot van de cateringdienst.
 */
class Catering {
private:
    std::string campusId;
    float co2;

public:

    /**
* @brief Constructor voor Catering.
* @param campusId  identifier van de Campus.
* @param co2 hoeveelheid CO2 uitstoot.
* @post    ENSURE(isValid(), "Catering must have a non-empty campus ID and a positive CO2 value after construction.");
*/
    Catering(const std::string& campusId, float co2);
    /**
     * @brief Deze functie controleert of de huidige Catering geldig is.
     * @details Verifieert of er niets uit de constructor nutteloze data bezit.
     * @details Een Catering is valid als de campusId niet leeg is en de CO2-waarde positief is.
     * @return true als de Catering valid is.
     */
    bool isValid() const;
    /**
    * @brief Deze functie geeft de naam van de CampusID terug.
    * @return De naam als string.
    * @pre     REQUIRE(isValid(), "Catering must be valid to get its campus ID.");
    */
    const std::string& getCampusId() const;
    /**
* @brief Deze functie geeft de CO2 uitstoot terug.
* @return De CO2 als CO2-object.
* @pre     REQUIRE(isValid(), "Catering must be valid to get its CO2 value.");
*/
    int getCO2() const;
};

#endif
