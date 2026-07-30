#ifndef PSE1_0_REPORTGENERATOR_H
#define PSE1_0_REPORTGENERATOR_H

#include <vector>
#include "CO2Record.h"
#include "CateringRecord.h"
#include "OutputWriter.h"

class Meeting;
class Room;

/**
 * @class WriteReport
 * @brief Delegeert rapportschrijven naar een OutputWriter die de caller aanlevert.
 *
 * De caller maakt zelf een concrete OutputWriter aan (TxtOutputWriter,
 * HtmlOutputWriter, JsonOutputWriter, ...) en geeft die mee. Zo bepaalt de caller
 * het formaat en de bestemming van de output.
 */
class WriteReport {
public:

    /**
     * @brief Schrijft een statusrapport via de meegegeven writer.
     * @param meetings  Alle meetings.
     * @param rooms     Alle rooms.
     * @param co2Records Alle CO2-records.
     * @param output    Niet-null pointer naar de gewenste OutputWriter.
     * @return true als output niet null is.
     * @pre REQUIRE(output != nullptr, "OutputWriter cannot be null")
     */
    bool writeStatusReport(const std::vector<Meeting*>& meetings,
                           const std::vector<Room>& rooms,
                           const std::vector<CO2Record>& co2Records,
                           OutputWriter* output) const;

    /**
     * @brief Schrijft een CO2-rapport via de meegegeven writer.
     * @param co2Records Alle CO2-records.
     * @param output    Niet-null pointer naar de gewenste OutputWriter.
     * @return true als output niet null is.
     * @pre REQUIRE(output != nullptr, "OutputWriter cannot be null")
     */
    bool writeCO2Report(const std::vector<CO2Record>& co2Records,
                        OutputWriter* output) const;

    /**
     * @brief Schrijft een cateringrapport via de meegegeven writer.
     * @param cateringRecords Alle catering-records.
     * @param output    Niet-null pointer naar de gewenste OutputWriter.
     * @return true als output niet null is.
     * @pre REQUIRE(output != nullptr, "OutputWriter cannot be null")
     */
    bool writeCateringReport(const std::vector<CateringRecord>& cateringRecords,
                             OutputWriter* output) const;
};

#endif //PSE1_0_REPORTGENERATOR_H
