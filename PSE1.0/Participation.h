#ifndef PARTICIPATION_H
#define PARTICIPATION_H

#include <string>

using namespace std;

class Participation {
private:
    string meetingId;
    string userName;
    bool isExternal;

public:
    /**
    * @brief Default constructor voor Participation.
    */
    Participation();

    /**
    * @brief Constructor voor Participation.
    * @param meetingId De identifier van de meeting waaraan deelgenomen wordt.
    * @param userName De naam van de deelnemer.
    * @post De Participation moet valid zijn.
    */
    Participation(const string& meetingId, const string& userName , bool isExternal);

    /**
    * @brief Deze functie geeft de meeting identifier van de Participation terug.
    * @return De meeting identifier als string.
    * @pre Participation is valid.
    */
    [[nodiscard]] string getMeetingId() const;

    /**
    * @brief Deze functie geeft de gebruikersnaam van de Participation terug.
    * @return De gebruikersnaam als string.
    * @pre Participation is valid.
    */
    [[nodiscard]] string getUserName() const;
    /**
    * @brief Deze functie geeft terug of een participant extern is.
    * @return bool of hij/zij extern is.
    * @pre Participation is valid.
    */
    [[nodiscard]] bool getIsExternal() const;

    /**
    * @brief Deze functie controleert of de Participation geldig is.
    * @details Een Participation is valid als meetingId en userName niet leeg of whitespace zijn.
    * @return true indien de Participation valid is, anders false.
    */
    [[nodiscard]] bool isValid() const;

};

#endif