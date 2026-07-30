#pragma once

#include "Meeting.h"

/**
 * @class PhysicalMeeting
 * @brief Meeting die fysiek plaatsvindt in een zaal, zonder externe deelnemers.
 */
class PhysicalMeeting : public Meeting {
public:

    /**
     * @brief Constructor voor een PhysicalMeeting.
     * @param label De naam van de meeting.
     * @param id De unieke identifier van de meeting.
     * @param room Pointer naar de bijhorende zaal.
     * @param date Datum van de meeting.
     * @post ENSURE(isValid(), "Meeting must be valid after construction.")
     */
    PhysicalMeeting(const std::string& label,
                    const std::string& id,
                    Room* room,
                    std::chrono::year_month_day date);

    /**
     * @brief Controleert of het object geldig is volgens de businessregels.
     * @return true indien geldig (Meeting::isValid() en een geldige room), anders false.
     */
    [[nodiscard]] bool isValid() const override;

    /**
     * @brief Berekent CO2-uitstoot van de meeting zelf.
     * @return CO2 in gram.
     */
    [[nodiscard]] int calculateMeetingCO2() const override;

    /**
     * @brief Verwerkt de meeting in het systeem.
     * @param systemData Pointer naar het systeem.
     * @param occupied   Set van reeds bezette ruimtes.
     * @param out        OutputWriter voor proceslogging.
     * @return ProcessResult met info of meeting verwijderd moet worden.
     */
    ProcessResult process(SystemData* systemData,
                          std::unordered_set<std::string>& occupied,
                          OutputWriter* out) override;
};
