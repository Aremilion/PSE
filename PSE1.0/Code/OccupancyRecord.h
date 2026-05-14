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
    std::string meetingId;
    std::string roomId;

    std::chrono::year_month_day date{};

    int participants = 0;
};

#endif //PSE1_0_OCCUPANCYRECORD_H
