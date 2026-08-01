#include "ConsoleOutputWriter.h"

#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

string ConsoleOutputWriter::levelPrefix(OutputLevel level) {
    switch (level) {
        case OutputLevel::WARNING: return "[WARNING]";
        case OutputLevel::ERROR:   return "[ERROR]";
        default:                   return "[INFO]";
    }
}

// ── rapport (console-only: no-ops) ───────────────────────────────────────────

void ConsoleOutputWriter::writeStatus(const vector<Meeting*>&,
                                       const vector<Room>&,
                                       const vector<CO2Record>&) {}

void ConsoleOutputWriter::writeCO2(const vector<CO2Record>&) {}

void ConsoleOutputWriter::writeCatering(const vector<CateringRecord>&) {}

// No REQUIRE/ENSURE below: these just format and print primitive values (strings/ints),
// there's no domain invariant to violate, so contracts here would be presentation-layer noise.

void ConsoleOutputWriter::print(OutputLevel level, const string& message) {
    string full = levelPrefix(level) + " " + message;
    if (level == OutputLevel::ERROR || level == OutputLevel::WARNING)
        cerr << full << "\n";
    else
        cout << full << "\n";
}

void ConsoleOutputWriter::printOnlineMeetingProcessed(const string& meetingId, int totalCO2) {
    print(OutputLevel::INFO,
          "Meeting '" + meetingId +
          "' is online — no physical room involvement. CO2: " +
          to_string(totalCO2) + "g");
}

void ConsoleOutputWriter::printMeetingCannotBeScheduled(const string& meetingId,
                                                         const string& roomId) {
    print(OutputLevel::WARNING,
          "Meeting '" + meetingId +
          "' cannot be scheduled — room '" + roomId + "' is already occupied.");
}

void ConsoleOutputWriter::printPhysicalMeetingScheduled(const string& meetingId,
                                                         const string& roomId,
                                                         int totalParticipants,
                                                         int internalCount,
                                                         int externalCount,
                                                         int meetingCO2,
                                                         double cateringCost,
                                                         int totalCO2) {
    ostringstream oss;
    oss << "Meeting '" << meetingId << "' scheduled in room '" << roomId
        << "'. Participants: " << totalParticipants
        << " (Internal: " << internalCount << ", External: " << externalCount << ")"
        << ". CO2: meeting = " << meetingCO2 << "g, catering = "
        << (totalCO2 - meetingCO2) << "g, total = " << totalCO2 << "g";
    if (cateringCost > 0.0)
        oss << ". Catering cost: €" << fixed << setprecision(2) << cateringCost;
    print(OutputLevel::INFO, oss.str());
}
