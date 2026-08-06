#pragma once

#include "PhysicalMeeting.h"

/**
 * @class PhysicalMeetingWithExternals
 * @brief Fysieke meeting die daarnaast ook externe deelnemers toelaat.
 * @note Overschrijft bewust process() en calculateMeetingCO2() NIET: beide methodes van
 *       PhysicalMeeting lezen alle aantallen al via de virtuele getExternalCount()/
 *       getInternalCount()-hooks, en leveren dus automatisch correcte, externen-inclusieve
 *       resultaten op zonder eigen kopie van die logica.
 */
class PhysicalMeetingWithExternals : public PhysicalMeeting {
private:
    std::vector<Participation> externalParticipants;

public:

    /**
     * @brief Constructor voor een PhysicalMeetingWithExternals.
     * @param label De naam van de meeting.
     * @param id De unieke identifier van de meeting.
     * @param room Pointer naar de bijhorende zaal.
     * @param date Datum van de meeting.
     * @post ENSURE(properlyConstructed(), "PhysicalMeetingWithExternals::PhysicalMeetingWithExternals must leave the object properly constructed");
     * @post ENSURE(isValid(), "Meeting must be valid after construction");
     */
    PhysicalMeetingWithExternals(const std::string& label,
                                 const std::string& id,
                                 Room* room,
                                 std::chrono::year_month_day date);

    /**
     * @brief Controleert of externen toegelaten zijn.
     * @return true.
     */
    [[nodiscard]] bool getAllowsExternals() const override { return true; }

    /**
     * @brief Aantal externe deelnemers.
     * @return aantal externe participanten.
     * @pre REQUIRE(properlyConstructed(), "PhysicalMeetingWithExternals::getExternalCount requires a properly constructed object");
     * @pre REQUIRE(isValid(), "PhysicalMeetingWithExternals must be valid to get its external count");
     */
    [[nodiscard]] int getExternalCount() const override;

    /**
     * @brief Geeft alle externe participanten terug.
     * @return vector met externe participaties.
     * @pre REQUIRE(properlyConstructed(), "PhysicalMeetingWithExternals::getExternalParticipants requires a properly constructed object");
     * @pre REQUIRE(isValid(), "PhysicalMeetingWithExternals must be valid to get its external participants");
     */
    [[nodiscard]] const std::vector<Participation>& getExternalParticipants() const override;

    /**
     * @brief Voegt een participant toe aan de meeting.
     * @param p De participatie die toegevoegd wordt (intern of extern).
     * @pre REQUIRE(properlyConstructed(), "PhysicalMeetingWithExternals::addParticipant requires a properly constructed object");
     * @pre REQUIRE(isValid(), "Meeting must be valid");
     * @post ENSURE(properlyConstructed(), "PhysicalMeetingWithExternals::addParticipant must leave the object properly constructed");
     * @post ENSURE(isValid(), "Meeting must remain valid");
     * @post ENSURE(hasParticipantNamed(p.getUserName()), "PhysicalMeetingWithExternals::addParticipant must result in the participant being findable via hasParticipantNamed");
     */
    void addParticipant(const Participation& p) override;
};
