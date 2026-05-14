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
* @param CO2 hoeveelheid CO2 uitstoot.
* @post De aangemaakte Catering moet valid zijn.
*     ENSURE(isValid() , "Catering should have valid data.");
*/
    Catering() : campusId(""), co2(0) {}
    /**
* @brief Constructor voor Catering.
* @param campusId  identifier van de Campus.
* @param CO2 hoeveelheid CO2 uitstoot.
* @post De aangemaakte Catering moet valid zijn.
*     ENSURE(isValid() , "Catering should have valid data.");
*/
    Catering(const std::string& campusId, float co2)
        : campusId(campusId), co2(co2) {}
    /**
     * @brief Deze functie controleert of de huidige Catering geldig is.
     * @details Verifieert of er niets uit de constructor nutteloze data bezit.
     * @return true als de Catering valid is.
     * @pre alle Campissen hebben een niet-lege identifier.
     * @post Er is een valid Catering object.
     */
    bool isValid() const {
        return !campusId.empty() && co2 > 0;
    }
    /**
    * @brief Deze functie geeft de naam van de CampusID terug.
    * @return De naam als string.
    * @pre Campus is valid.
    */
    const std::string& getCampusId() const { return campusId; }
    /**
* @brief Deze functie geeft de CO2 uitstoot terug.
* @return De CO2 als CO2-object.
* @pre Catering is valid.
*/
    int getCO2() const { return co2; }
};

#endif
