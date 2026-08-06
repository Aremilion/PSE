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
    * @post    ENSURE(isValid(), "Campus should have valid data.");
    */
    Campus(const string& name, const string& id);

    /**
    * @brief Deze functie controleert of de huidige Campus geldig is.
    * @details Verifieert of er niets uit de constructor nutteloze data bezit.
    * @details Een Campus is valid als naam en identifier niet leeg of whitespace zijn.
    * @return true als de Campus valid is.
    */
    bool isValid() const;
    /**
    * @brief Deze functie geeft de naam van de Campus terug.
    * @return De naam als string.
    * @pre     REQUIRE(isValid(), "Campus must be valid to get its name.");
    */
    const string& getName() const;

    /**
    * @brief Deze functie geeft de identifier van de Campus terug.
    * @return De identifier als string.
    * @pre     REQUIRE(isValid(), "Campus must be valid to get its identifier.");
    */
    const string& getIdentifier() const;

    /**
    * @brief Deze functie geeft terug of de Campus catering heeft.
    * @return true als de campus catering heeft, anders false.
    * @pre     REQUIRE(isValid(), "Campus must be valid to get its catering flag.");
    */
    bool getCampusHasCatering() const;

    /**
    * @brief Deze functie zet de catering-flag van de Campus.
    * @param value De nieuwe waarde voor de catering-flag (default true).
    * @pre     REQUIRE(isValid(), "Campus must be valid before setting its catering flag.");
    * @post    ENSURE(isValid(), "Campus must remain valid after setting its catering flag.");
    * @post    ENSURE(campusHasCatering == value, "Campus::setCampusHasCatering must set the catering flag to exactly the given value.");
    */
    void setCampusHasCatering(bool value = true);
};



#endif