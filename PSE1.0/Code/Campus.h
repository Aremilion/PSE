// Campus.h
#ifndef CAMPUS_H
#define CAMPUS_H

#include <string>
using namespace std;

/**
 * @class Campus
 * @brief Stelt een universiteitscampus voor met een naam, identifier en catering-flag.
 *
 * Een Campus is de hoogste locatie-eenheid in het systeem. Gebouwen en zalen
 * zijn eraan gekoppeld. De catering-flag geeft aan of er cateringdiensten
 * beschikbaar zijn op deze campus.
 */
class Campus {
private:
    string name;
    string identifier;
    bool campusHasCatering;

public:
    /**
    * @brief Constructor voor Campus.
    * @param name  naam van de Campus.
    * @param id De identifier van de Campus.
    * @post De aangemaakte Campus moet valid zijn.
    * ENSURE(isValid() , "Campus should have valid data.");
    */
    Campus(const string& name, const string& id);

    /**
    * @brief Deze functie controleert of de huidige Campus geldig is.
    * @details Verifieert of er niets uit de constructor nutteloze data bezit.
    * @return true als de Campus valid is.
    * @pre Alle Campussen hebben een niet lege naam.
    * @pre alle Campissen hebben een niet-lege identifier.
    * @post Er is een valid Campus object.
    */
    bool isValid() const;
    /**
    * @brief Deze functie geeft de naam van de Campus terug.
    * @return De naam als string.
    * @pre Campus is valid.
    */
    const string& getName() const;

    /**
    * @brief Deze functie geeft de identifier van de Campus terug.
    * @return De identifier als string.
    * @pre Campus is valid.
    */
    const string& getIdentifier() const;

    /**
    * @brief Deze functie geeft terug of de Campus catering heeft.
    * @return true als de campus catering heeft, anders false.
    * @pre Campus is valid.
    */
    bool getCampusHasCatering() const;

    /**
    * @brief Deze functie zet de catering-flag van de Campus.
    * @param value De nieuwe waarde voor de catering-flag (default true).
    * @pre Campus is valid.
    * @post Campus blijft valid.
    * @post campusHasCatering == value.
    */
    void setCampusHasCatering(bool value = true);
};



#endif