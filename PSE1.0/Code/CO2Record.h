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
    std::string meetingId;  ///< Identifier van de bijbehorende meeting.
    std::string roomId;     ///< Identifier van de zaal (leeg bij online meetings).

    bool isOnline = false;  ///< true als de meeting online plaatsvond.

    int participants = 0;   ///< Totaal aantal deelnemers aan de meeting.

    int meetingCO2  = 0;    ///< CO2-uitstoot (g) door de deelnemers zelf.
    int cateringCO2 = 0;    ///< CO2-uitstoot (g) door catering (0 indien geen catering).
    int totalCO2    = 0;    ///< Totale CO2-uitstoot (g): meetingCO2 + cateringCO2.

    std::chrono::year_month_day date{}; ///< Datum van de meeting.
};


#endif //PSE1_0_CO2RECORD_H
