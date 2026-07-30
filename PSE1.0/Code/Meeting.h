#pragma once

#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include <unordered_set>

#include "Participation.h"
#include "Catering.h"
#include "OutputWriter.h"

class Room;
class SystemData;

/**
 * @class Meeting
 * @brief Abstracte basisklasse die een meeting binnen het systeem modelleert
 *        inclusief deelnemers, locatie en CO2-berekeningen.
 *
 * Concrete meetingtypes (OnlineMeeting, PhysicalMeeting, PhysicalMeetingWithExternals)
 * bepalen via overrides of de meeting online is, externen toelaat en hoe de
 * CO2-uitstoot en verwerking precies verlopen.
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

    bool hasCatering;

    std::vector<Participation> internalParticipants;

    const Meeting* initCheck = nullptr;

protected:

    /**
     * @brief Constructor voor een Meeting.
     * @param label De naam van de meeting.
     * @param id De unieke identifier van de meeting.
     * @param room Pointer naar de bijhorende zaal (nullptr bij online meetings).
     * @param date Datum van de meeting.
     * @details Roept ENSURE(isValid()) NIET aan: virtuele dispatch vanuit een
     *          base-constructorbody zou altijd Meeting::isValid() aanspreken,
     *          nooit de override van een afgeleide klasse. Elke concrete leaf-klasse
     *          moet zelf ENSURE(isValid(), ...) als laatste statement van haar
     *          eigen constructor aanroepen.
     */
    Meeting(const std::string& label,
            const std::string& id,
            Room* room,
            std::chrono::year_month_day date);

    /**
     * @brief Voegt een interne participant toe zonder contractcontroles.
     * @param p De participatie die toegevoegd wordt.
     * @details De publieke addParticipant-methodes zijn verantwoordelijk voor
     *          de REQUIRE/ENSURE-controles; deze helper doet enkel de push_back.
     */
    void addInternalParticipant(const Participation& p);

    /**
     * @brief Geeft de raw room-pointer terug zonder contractcontroles.
     * @details isValid()-overrides van subklassen moeten dit gebruiken in plaats van
     *          de publieke getRoom(), die zelf REQUIRE(isValid()) aanroept — anders
     *          ontstaat oneindige recursie (isValid() -> getRoom() -> REQUIRE(isValid()) -> ...).
     */
    [[nodiscard]] Room* getRoomRaw() const;

    /**
     * @brief Geeft de raw hasCatering-vlag terug zonder contractcontroles.
     * @details Zelfde motivatie als getRoomRaw(): een isValid()-override mag nooit
     *          een publieke, gecontroleerde getter aanroepen die zelf van isValid() afhangt.
     */
    [[nodiscard]] bool getHasCateringRaw() const;

public:

    virtual ~Meeting() = default;

    Meeting(const Meeting&) = delete;
    Meeting& operator=(const Meeting&) = delete;

    /**
     * @brief Fabrieksmethode die het juiste concrete meetingtype aanmaakt.
     * @param label De naam van de meeting.
     * @param id De unieke identifier van de meeting.
     * @param room Pointer naar de bijhorende zaal (nullptr bij online meetings).
     * @param date Datum van de meeting.
     * @param isOnline true indien de meeting online moet zijn.
     * @param allowsExternals true indien de meeting (fysiek) externen moet toelaten.
     * @return unique_ptr naar het aangemaakte concrete Meeting-object.
     */
    static std::unique_ptr<Meeting> create(const std::string& label,
                                            const std::string& id,
                                            Room* room,
                                            std::chrono::year_month_day date,
                                            bool isOnline,
                                            bool allowsExternals);

    /**
     * @brief Controleert of het object geldig is volgens de businessregels.
     * @return true indien geldig, anders false.
     */
    [[nodiscard]] virtual bool isValid() const;

    /**
     * @brief Controleert of de constructor van dit object volledig is doorlopen.
     * @return true indien het object properly constructed is (dus geen
     *         onvolledig- of net-verplaatst restje), anders false.
     * @details Niet virtueel: dit is een pure identiteitscheck (adresvergelijking),
     *          geen businessregel, dus er is geen polymorf gedrag nodig. Wordt
     *          precies één keer gezet, in Meeting's basisconstructor, en ongewijzigd
     *          overgeërfd door elke concrete leaf-klasse.
     */
    [[nodiscard]] bool properlyConstructed() const;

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
     * @brief Controleert of de meeting online is.
     * @return true indien online (base default: false).
     */
    [[nodiscard]] virtual bool getIsOnline() const { return false; }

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
     * @return true indien externen mogen deelnemen (base default: false).
     */
    [[nodiscard]] virtual bool getAllowsExternals() const { return false; }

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
     * @return aantal externe participanten (base default: 0).
     */
    [[nodiscard]] virtual int getExternalCount() const { return 0; }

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
     * @return vector met externe participaties (base default: lege vector).
     */
    [[nodiscard]] virtual const std::vector<Participation>& getExternalParticipants() const;

    /**
     * @brief Totaal aantal participaties.
     * @return totaal aantal deelnemers.
     */
    [[nodiscard]] int getParticipationCount() const;

    /**
     * @brief Controleert of deze meeting al een deelnemer met deze gebruikersnaam heeft.
     * @param userName De gebruikersnaam om op te zoeken.
     * @return true als er al een interne of externe deelnemer met deze naam bestaat.
     * @pre Meeting is properly constructed and valid.
     */
    [[nodiscard]] bool hasParticipantNamed(const std::string& userName) const;

    /**
     * @brief Activeert catering voor deze meeting.
     * @pre REQUIRE(!getIsOnline(), "Online meetings cannot have catering")
     * @post ENSURE(isValid(), "Meeting must remain valid")
     */
    void setCateringTrue();

    /**
     * @brief Voegt een participant toe aan de meeting.
     * @param p De participatie die toegevoegd wordt.
     * @pre REQUIRE(isValid(), "Meeting must be valid")
     * @pre REQUIRE(!p.getIsExternal(), "External participants not allowed for this meeting type")
     * @post ENSURE(isValid(), "Meeting must remain valid")
     */
    virtual void addParticipant(const Participation& p);

    /**
     * @brief Berekent CO2-uitstoot van de meeting zelf.
     * @return CO2 in gram.
     */
    [[nodiscard]] virtual int calculateMeetingCO2() const = 0;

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
     * @param occupied   Set van reeds bezette ruimtes; wordt per referentie doorgegeven en
     *                    gemuteerd, en blijft gedeeld over alle meetings binnen dezelfde
     *                    SystemData::processMeetings()-run (zie PhysicalMeeting::process()
     *                    en SystemData::processMeetings() voor de concrete gevolgen daarvan).
     * @param out        OutputWriter voor proceslogging.
     * @return ProcessResult met info of meeting verwijderd moet worden.
     */
    virtual ProcessResult process(SystemData* systemData,
                                  std::unordered_set<std::string>& occupied,
                                  OutputWriter* out) = 0;
};
