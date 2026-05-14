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
    std::string meetingId;  ///< Identifier van de bijbehorende meeting.
    std::string roomId;     ///< Identifier van de zaal waar de meeting plaatsvond.
    std::string campusId;   ///< Identifier van de campus (bepaalt welke catering van toepassing is).

    std::chrono::year_month_day date{}; ///< Datum van de meeting.

    int participants = 0;   ///< Totaal aantal deelnemers (intern + extern).

    double cost = 0.0;      ///< Totale cateringkost (€) voor deze meeting.
    int co2 = 0;            ///< CO2-uitstoot (g) door catering.
};
#endif //PSE1_0_CATERINGRECORD_H
