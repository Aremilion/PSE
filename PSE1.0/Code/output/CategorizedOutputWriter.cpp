#include "CategorizedOutputWriter.h"
#include "DesignByContract.h"

#include <iomanip>
#include <sstream>

using namespace std;

CategorizedOutputWriter::CategorizedOutputWriter(const string& dir, const string& component, bool alsoConsole)
    : logger(dir, component), alsoConsole(alsoConsole) {
    REQUIRE(!dir.empty(), "CategorizedOutputWriter requires a non-empty directory");
    REQUIRE(!component.empty(), "CategorizedOutputWriter requires a non-empty component name");
}

string CategorizedOutputWriter::levelPrefix(OutputLevel level) {
    switch (level) {
        case OutputLevel::WARNING: return "[WARNING]";
        case OutputLevel::ERROR:   return "[ERROR]";
        default:                   return "[INFO]";
    }
}

// ── rapport (proceslogging-only: no-ops) ────────────────────────────────────

void CategorizedOutputWriter::writeStatus(const vector<Meeting*>&,
                                           const vector<Room>&,
                                           const vector<CO2Record>&) {}

void CategorizedOutputWriter::writeCO2(const vector<CO2Record>&) {}

void CategorizedOutputWriter::writeCatering(const vector<CateringRecord>&) {}

// No REQUIRE/ENSURE below: these just format and print primitive values (strings/ints),
// there's no domain invariant to violate, so contracts here would be presentation-layer noise.

void CategorizedOutputWriter::print(OutputLevel level, const string& message) {
    string full = levelPrefix(level) + " " + message;
    logger.log(level, full);
    if (alsoConsole) {
        console_.write(level, full);
    }
}

void CategorizedOutputWriter::printOnlineMeetingProcessed(const string& meetingId, int totalCO2) {
    print(OutputLevel::INFO,
          "Meeting '" + meetingId +
          "' is online — no physical room involvement. CO2: " +
          to_string(totalCO2) + "g");
}

void CategorizedOutputWriter::printMeetingCannotBeScheduled(const string& meetingId,
                                                             const string& roomId) {
    print(OutputLevel::WARNING,
          "Meeting '" + meetingId +
          "' cannot be scheduled — room '" + roomId + "' is already occupied.");
}

void CategorizedOutputWriter::printPhysicalMeetingScheduled(const string& meetingId,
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
