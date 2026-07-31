#pragma once

#include <fstream>
#include <string>
#include "OutputWriter.h"

/**
 * @class JsonOutputWriter
 * @brief Schrijft rapporten in JSON-formaat naar een bestand; logt naar console.
 */
class JsonOutputWriter : public OutputWriter {
    std::ofstream file;

    static std::string levelPrefix(OutputLevel level);
    void logMessage(OutputLevel level, const std::string& message);
    static std::string jsonEscape(const std::string& s);
    static std::string isoDate(std::chrono::year_month_day ymd);

public:
    /**
     * @brief Maakt een JsonOutputWriter aan die naar het opgegeven bestand schrijft.
     * @param filename Pad naar het doelbestand.
     * @pre REQUIRE(!filename.empty(), "JsonOutputWriter::JsonOutputWriter requires a non-empty filename")
     */
    explicit JsonOutputWriter(const std::string& filename);

    /**
     * @brief Schrijft het statusrapport (meetings, rooms, CO2) naar het bestand.
     * @param meetings  Alle meetings.
     * @param rooms     Alle rooms.
     * @param co2Records Alle CO2-records.
     * @pre REQUIRE(std::none_of(meetings.begin(), meetings.end(), [](const Meeting* m) { return m == nullptr; }), "JsonOutputWriter::writeStatus meetings vector must not contain a null Meeting pointer")
     */
    void writeStatus(const std::vector<Meeting*>& meetings,
                     const std::vector<Room>& rooms,
                     const std::vector<CO2Record>& co2Records) override;

    void writeCO2(const std::vector<CO2Record>& co2Records) override;

    void writeCatering(const std::vector<CateringRecord>& cateringRecords) override;

    void print(OutputLevel level, const std::string& message) override;
    void printOnlineMeetingProcessed(const std::string& meetingId, int totalCO2) override;
    void printMeetingCannotBeScheduled(const std::string& meetingId,
                                       const std::string& roomId) override;
    void printPhysicalMeetingScheduled(const std::string& meetingId,
                                       const std::string& roomId,
                                       int totalParticipants,
                                       int internalCount,
                                       int externalCount,
                                       int meetingCO2,
                                       double cateringCost,
                                       int totalCO2) override;
};
