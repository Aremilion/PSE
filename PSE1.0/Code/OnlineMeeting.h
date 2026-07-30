#pragma once

#include "Meeting.h"

/**
 * @class OnlineMeeting
 * @brief Meeting die volledig online plaatsvindt (geen zaal, geen catering).
 */
class OnlineMeeting : public Meeting {
public:

    /**
     * @brief Constructor voor een OnlineMeeting.
     * @param label De naam van de meeting.
     * @param id De unieke identifier van de meeting.
     * @param date Datum van de meeting.
     * @post ENSURE(isValid(), "Meeting must be valid after construction.")
     */
    OnlineMeeting(const std::string& label,
                  const std::string& id,
                  std::chrono::year_month_day date);

    /**
     * @brief Controleert of het object geldig is volgens de businessregels.
     * @return true indien geldig (Meeting::isValid() en geen catering), anders false.
     */
    [[nodiscard]] bool isValid() const override;

    /**
     * @brief Controleert of de meeting online is.
     * @return true.
     */
    [[nodiscard]] bool getIsOnline() const override { return true; }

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
