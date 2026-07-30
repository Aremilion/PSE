#pragma once

#include "OutputWriter.h"

/**
 * @class ConsoleOutputWriter
 * @brief OutputWriter die alles naar de console schrijft.
 *
 * Gebruik deze writer wanneer je enkel proceslogging wilt zonder een rapportbestand
 * (bijv. als argument voor processMeetings wanneer de rapporten apart worden aangemaakt).
 */
class ConsoleOutputWriter : public OutputWriter {
    static std::string levelPrefix(OutputLevel level);

public:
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
