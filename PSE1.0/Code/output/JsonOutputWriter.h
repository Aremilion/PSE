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
    explicit JsonOutputWriter(const std::string& filename);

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
