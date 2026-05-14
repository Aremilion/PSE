//
// Created by jules on 5/05/2026.
//

#ifndef PSE1_0_OCCUPANCYRECORD_H
#define PSE1_0_OCCUPANCYRECORD_H


/**
 * @struct OccupancyRecord
 * @brief Registreert het gebruik van een ruimte door een meeting.
 */
struct OccupancyRecord {
    std::string meetingId;  ///< Identifier van de meeting die de zaal bezette.
    std::string roomId;     ///< Identifier van de bezette zaal.

    std::chrono::year_month_day date{}; ///< Datum waarop de zaal bezet was.

    int participants = 0;   ///< Aantal aanwezige deelnemers.
};

#endif //PSE1_0_OCCUPANCYRECORD_H
