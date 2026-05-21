#pragma once

#include <string>
#include <vector>
#include "CO2Record.h"
#include "CateringRecord.h"

class Meeting;
class Room;

enum class OutputLevel { INFO, WARNING, ERROR };

/**
 * @class OutputWriter
 * @brief Abstracte interface voor alle output: proceslogging én rapportschrijven.
 *
 * De caller maakt een concrete instantie aan (TxtOutputWriter, HtmlOutputWriter, ...)
 * en injecteert die als parameter. Zo beslist de caller welk formaat en welk doel
 * de output krijgt, zonder dat de businesslogica dat hoeft te kennen.
 */
class OutputWriter {
public:
    virtual ~OutputWriter() = default;

    // ── Rapportschrijven ──────────────────────────────────────────────────────

    virtual void writeStatus(const std::vector<Meeting>& meetings,
                             const std::vector<Room>& rooms,
                             const std::vector<CO2Record>& co2Records) = 0;

    virtual void writeCO2(const std::vector<CO2Record>& co2Records) = 0;

    virtual void writeCatering(const std::vector<CateringRecord>& cateringRecords) = 0;

    // ── Proceslogging (vervangt OutputManager) ───────────────────────────────

    virtual void print(OutputLevel level, const std::string& message) = 0;

    virtual void printOnlineMeetingProcessed(const std::string& meetingId,
                                             int totalCO2) = 0;

    virtual void printMeetingCannotBeScheduled(const std::string& meetingId,
                                               const std::string& roomId) = 0;

    virtual void printPhysicalMeetingScheduled(const std::string& meetingId,
                                               const std::string& roomId,
                                               int totalParticipants,
                                               int internalCount,
                                               int externalCount,
                                               int meetingCO2,
                                               double cateringCost,
                                               int totalCO2) = 0;
};
