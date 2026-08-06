#ifndef PARTICIPATION_H
#define PARTICIPATION_H

#include <string>

using namespace std;

/**
 * @enum ParticipationType
 * @brief Geeft aan of een deelnemer intern (medewerker) of extern (bezoeker) is.
 */
enum class ParticipationType {
    Internal, ///< Interne medewerker van de organisatie.
    External  ///< Externe bezoeker of gast.
};

/**
 * @class Participation
 * @brief Stelt de deelname van één persoon aan een meeting voor.
 *
 * Bevat de meeting-identifier, de naam van de deelnemer en het type (intern/extern).
 * Houdt ook de vaste CO2- en cateringkosten per deelnemertype bij als class-constanten.
 */
class Participation {
private:
    string meetingId;
    string userName;
    ParticipationType type;

public:
    static constexpr int    CO2_INTERNAL           = 120;   ///< CO2-uitstoot (g) per interne deelnemer bij fysieke meeting.
    static constexpr int    CO2_EXTERNAL           = 1200;  ///< CO2-uitstoot (g) per externe deelnemer bij fysieke meeting.
    static constexpr int    CO2_ONLINE             = 30;    ///< CO2-uitstoot (g) per deelnemer bij online meeting.
    static constexpr double CATERING_COST_INTERNAL = 10.59; ///< Cateringkost (€) per interne deelnemer.
    static constexpr double CATERING_COST_EXTERNAL = 20.79; ///< Cateringkost (€) per externe deelnemer.

    /**
    * @brief Default constructor voor Participation.
    * @details Bestaat enkel als technisch vangnet; er is geen geldige lege Participation.
    *          Roept altijd ENSURE(isValid()) aan, wat altijd faalt (meetingId/userName
    *          zijn leeg), dus deze constructor breekt het programma bewust af.
    * @post    ENSURE(isValid(), "Participation default constructor was called without being followed by valid data; this is never expected in production and is treated as a contract violation.");
    */
    Participation();

    /**
    * @brief Constructor voor Participation.
    * @param meetingId De identifier van de meeting waaraan deelgenomen wordt.
    * @param userName De naam van de deelnemer.
    * @param type Het type deelnemer (Internal of External).
    * @post    ENSURE(isValid(), "All data for participation object should be valid.");
    */
    Participation(const string& meetingId, const string& userName, ParticipationType type);

    /**
    * @brief Deze functie geeft de meeting identifier van de Participation terug.
    * @return De meeting identifier als string.
    * @pre     REQUIRE(isValid(), "Meetingidentifier data should be valid.");
    */
    [[nodiscard]] string getMeetingId() const;

    /**
    * @brief Deze functie geeft de gebruikersnaam van de Participation terug.
    * @return De gebruikersnaam als string.
    * @pre     REQUIRE(isValid(), "Username data should be valid.");
    */
    [[nodiscard]] string getUserName() const;

    /**
    * @brief Geeft het type deelnemer terug.
    * @return ParticipationType (Internal of External).
    * @pre     REQUIRE(isValid(), "Participation data should be valid.");
    */
    [[nodiscard]] ParticipationType getType() const;

    /**
    * @brief Convenience: geeft true terug als de deelnemer extern is.
    * @return bool of hij/zij extern is.
    * @pre     REQUIRE(isValid(), "External data should be valid.");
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
