#pragma once

#include "OutputWriter.h"
#include "CategorizedMessageLogger.h"
#include "ConsoleOutputDestination.h"

/**
 * @class CategorizedOutputWriter
 * @brief OutputWriter die proceslogging (print*) wegschrijft naar per-niveau bestanden,
 *        en optioneel ook naar de console.
 *
 * Gebruikt als vervanging van ConsoleOutputWriter voor het loggen van meeting-verwerking
 * (SystemData::processMeetings en Meeting::process): de berichten komen terecht in de
 * "latest-messages" map onder het component "meetings", opgesplitst per niveau
 * (info/warning/error). Met alsoConsole=true (release) verschijnen ze bovendien nog
 * steeds op de console, zoals voorheen; met alsoConsole=false (debug/tests) niet.
 *
 * De rapport-methodes (writeStatus/writeCO2/writeCatering) zijn no-ops, net als bij
 * ConsoleOutputWriter: rapporten worden elders geschreven via Txt/Html/JsonOutputWriter.
 */
class CategorizedOutputWriter : public OutputWriter {
    CategorizedMessageLogger logger;
    ConsoleOutputDestination console_;
    bool alsoConsole;

    static std::string levelPrefix(OutputLevel level);

public:
    /**
     * @brief Maakt een OutputWriter aan die proceslogging naar per-niveau bestanden schrijft.
     * @param dir Map waarin de bestanden terechtkomen.
     * @param component Naam van het onderdeel (bestandsprefix), bv. "meetings".
     * @param alsoConsole Indien true wordt elk bericht ook naar de console geschreven.
     * @pre REQUIRE(!dir.empty(), "CategorizedOutputWriter requires a non-empty directory")
     * @pre REQUIRE(!component.empty(), "CategorizedOutputWriter requires a non-empty component name")
     */
    CategorizedOutputWriter(const std::string& dir, const std::string& component, bool alsoConsole);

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
