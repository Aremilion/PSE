//
// Created by jules on 5/05/2026.
//

#ifndef PSE1_0_CATERINGRECORD_H
#define PSE1_0_CATERINGRECORD_H

#include <chrono>
/**
 * @struct CateringRecord
 * @brief Houdt informatie bij over catering per meeting/room/campus.
 */
struct CateringRecord {
    std::string meetingId;
    std::string roomId;
    std::string campusId;

    std::chrono::year_month_day date{};

    int participants = 0;

    double cost = 0.0;
    int co2 = 0;
};
#endif //PSE1_0_CATERINGRECORD_H
