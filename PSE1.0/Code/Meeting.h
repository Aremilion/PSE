#pragma once

#include <string>
#include <vector>
#include <chrono>
#include <unordered_set>

#include "Participation.h"
#include "Catering.h"
#include "OutputWriter.h"

class Room;
class SystemData;

/**
 * @enum MeetingType
 * @brief Bepaalt het type meeting (online of fysiek, met of zonder externen).
 */
enum class MeetingType {
    Online,
    Physical,
    PhysicalWithExternals
};

/**
 * @class Meeting
 * @brief Modelleert een meeting binnen het systeem inclusief deelnemers, locatie en CO2-berekeningen.
 */
class Meeting {
public:

    /**
     * @struct ProcessResult
     * @brief Resultaat van het verwerken van een meeting.
     */
    struct ProcessResult {
        bool shouldRemove = false;
    };

private:
    std::string label;
    std::string identifier;

    Room* room;
    std::string roomIdBackup;

    std::chrono::year_month_day date;
    MeetingType type;

    bool hasCatering;

    std::vector<Participation> internalParticipants;
    std::vector<Participation> externalParticipants;



public:

    /**
     * @brief Constructor voor een Meeting.
     * @param label De naam van de meeting.
     * @param id De unieke identifier van de meeting.
     * @param room Pointer naar de bijhorende zaal (nullptr bij online meetings).
     * @param date Datum van de meeting.
     * @param type Type meeting (Online / Physical / PhysicalWithExternals).
     * @param hasCatering allows a meeting to gain acces to the campus catering
     * @post ENSURE(isValid(), "Meeting must be valid after construction.")
     */
    Meeting(const std::string& label,
            const std::string& id,
            Room* room,
            std::chrono::year_month_day date,
            MeetingType type);

    /**
     * @brief Controleert of het object geldig is volgens de businessregels.
     * @return true indien geldig, anders false.
     */
    [[nodiscard]] bool isValid() const;

    /**
     * @brief Geeft de titel van de meeting terug.
     * @return label van de meeting.
     */
    [[nodiscard]] std::string getLabel() const;

    /**
     * @brief Geeft de unieke identifier van de meeting terug.
     * @return identifier string.
     */
    [[nodiscard]] std::string getIdentifier() const;

    /**
     * @brief Geeft pointer naar de room terug.
     * @return Room pointer (nullptr indien online).
     */
    [[nodiscard]] Room* getRoom() const;

    /**
     * @brief Geeft de room-ID terug (fallback voor logging/XML).
     * @return room identifier string.
     */
    [[nodiscard]] std::string getRoomId() const;

    /**
     * @brief Geeft de datum van de meeting terug.
     * @return year_month_day datum.
     */
    [[nodiscard]] std::chrono::year_month_day getDate() const;

    /**
     * @brief Geeft het type meeting terug.
     * @return MeetingType enum.
     */
    [[nodiscard]] MeetingType getType() const;

    /**
     * @brief Controleert of de meeting online is.
     * @return true indien online.
     */
    [[nodiscard]] bool getIsOnline() const;

    /**
     * @brief Geeft een label voor de locatie van de meeting.
     * @return "online" voor online meetings, anders de room identifier (of "unknown").
     */
    [[nodiscard]] std::string getLocationLabel() const;

    /**
     * @brief Controleert of deze meeting een zaalconflict heeft met een andere meeting.
     * @param other De meeting om mee te vergelijken.
     * @return true als beide fysiek zijn, dezelfde zaal gebruiken en op dezelfde datum plaatsvinden.
     */
    [[nodiscard]] bool conflictsWith(const Meeting& other) const;

    /**
     * @brief Controleert of externen toegelaten zijn.
     * @return true indien externen mogen deelnemen.
     */
    [[nodiscard]] bool getAllowsExternals() const;

    /**
     * @brief Geeft terug of catering aanwezig is.
     * @return true indien catering actief is.
     */
    [[nodiscard]] bool getHasCatering() const;

    /**
     * @brief Aantal interne deelnemers.
     * @return aantal interne participanten.
     */
    [[nodiscard]] int getInternalCount() const;

    /**
     * @brief Aantal externe deelnemers.
     * @return aantal externe participanten.
     */
    [[nodiscard]] int getExternalCount() const;

    /**
     * @brief Totaal aantal deelnemers.
     * @return som van interne en externe deelnemers.
     */
    [[nodiscard]] int getTotalParticipants() const;

    /**
     * @brief Geeft alle interne participanten terug.
     * @return vector met interne participaties.
     */
    [[nodiscard]] const std::vector<Participation>& getInternalParticipants() const;

    /**
     * @brief Geeft alle externe participanten terug.
     * @return vector met externe participaties.
     */
    [[nodiscard]] const std::vector<Participation>& getExternalParticipants() const;

    /**
     * @brief Totaal aantal participaties.
     * @return totaal aantal deelnemers.
     */
    [[nodiscard]] int getParticipationCount() const;

    /**
     * @brief Activeert catering voor deze meeting.
     * @pre REQUIRE(type != MeetingType::Online, "Online meetings cannot have catering")
     * @post ENSURE(isValid(), "Meeting must remain valid")
     */
    void setCateringTrue();

    /**
     * @brief Voegt een participant toe aan de meeting.
     * @param p De participatie die toegevoegd wordt.
     * @pre REQUIRE(isValid(), "Meeting must be valid")
     * @pre REQUIRE(type == MeetingType::PhysicalWithExternals, "External participants not allowed") — alleen afgedwongen bij externe deelnemers
     * @post ENSURE(isValid(), "Meeting must remain valid")
     */
    void addParticipant(const Participation& p);

    /**
     * @brief Berekent CO2-uitstoot van de meeting zelf.
     * @return CO2 in gram.
     */
    [[nodiscard]] int calculateMeetingCO2() const;

    /**
     * @brief Berekent CO2 van catering.
     * @param catering Pointer naar cateringobject.
     * @return CO2 in gram.
     */
    int calculateCateringCO2(const Catering* catering) const;

    /**
     * @brief Berekent kost van catering.
     * @return kost in euro.
     */
    [[nodiscard]] double calculateCateringCost() const;

    /**
     * @brief Maakt een CO2 record aan voor rapportage.
     * @param catering Pointer naar catering.
     * @return CO2Record struct.
     */
    struct CO2Record createCO2Record(const Catering* catering) const;

    /**
     * @brief Verwerkt de meeting in het systeem.
     * @param systemData Pointer naar het systeem.
     * @param occupied   Set van reeds bezette ruimtes.
     * @param out        OutputWriter voor proceslogging.
     * @return ProcessResult met info of meeting verwijderd moet worden.
     */
    ProcessResult process(SystemData* systemData,
                          std::unordered_set<std::string>& occupied,
                          OutputWriter* out);
};