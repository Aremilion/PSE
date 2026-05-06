//
// Created by jules on 5/05/2026.
//

#ifndef PSE1_0_CO2RECORD_H
#define PSE1_0_CO2RECORD_H

#include<chrono>
/**
 * @struct CO2Record
 * @brief Houdt CO2-uitstootgegevens bij van een meeting.
 */
struct CO2Record {
    std::string meetingId;
    std::string roomId;

    bool isOnline = false;

    int participants = 0;

    int meetingCO2 = 0;
    int cateringCO2 = 0;
    int totalCO2 = 0;

    std::chrono::year_month_day date{};


};


#endif //PSE1_0_CO2RECORD_H
