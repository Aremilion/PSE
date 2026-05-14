#ifndef PARTICIPATION_H
#define PARTICIPATION_H

#include <string>

using namespace std;

enum class ParticipationType {
    Internal,
    External
};

class Participation {
private:
    string meetingId;
    string userName;
    ParticipationType type;

public:
    static constexpr int    CO2_INTERNAL        = 120;
    static constexpr int    CO2_EXTERNAL        = 1200;
    static constexpr int    CO2_ONLINE          = 30;
    static constexpr double CATERING_COST_INTERNAL = 10.59;
    static constexpr double CATERING_COST_EXTERNAL = 20.79;

    /**
    * @brief Default constructor voor Participation.
    */
    Participation();

    /**
    * @brief Constructor voor Participation.
    * @param meetingId De identifier van de meeting waaraan deelgenomen wordt.
    * @param userName De naam van de deelnemer.
    * @param type Het type deelnemer (Internal of External).
    * @post De Participation moet valid zijn.
    */
    Participation(const string& meetingId, const string& userName, ParticipationType type);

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
    * @brief Geeft het type deelnemer terug.
    * @return ParticipationType (Internal of External).
    * @pre Participation is valid.
    */
    [[nodiscard]] ParticipationType getType() const;

    /**
    * @brief Convenience: geeft true terug als de deelnemer extern is.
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
