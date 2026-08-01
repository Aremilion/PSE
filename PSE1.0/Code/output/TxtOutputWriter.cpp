#include "TxtOutputWriter.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>

#include "Meeting.h"
#include "Room.h"
#include "HelperFunctie.h"
#include "DesignByContract.h"

using namespace std;

TxtOutputWriter::TxtOutputWriter(const string& filename)
    : file(filename) {
    REQUIRE(!filename.empty(), "TxtOutputWriter::TxtOutputWriter requires a non-empty filename");
}

// ── helpers ──────────────────────────────────────────────────────────────────

string TxtOutputWriter::levelPrefix(OutputLevel level) {
    switch (level) {
        case OutputLevel::WARNING: return "[WARNING]";
        case OutputLevel::ERROR:   return "[ERROR]";
        default:                   return "[INFO]";
    }
}

void TxtOutputWriter::logMessage(OutputLevel level, const string& message) {
    string full = levelPrefix(level) + " " + message;
    if (level == OutputLevel::ERROR || level == OutputLevel::WARNING)
        cerr << full << "\n";
    else
        cout << full << "\n";
}

// ── rapport ──────────────────────────────────────────────────────────────────

void TxtOutputWriter::writeStatus(const vector<Meeting*>& meetings,
                                   const vector<Room>& rooms,
                                   const vector<CO2Record>& co2Records) {
    REQUIRE(std::none_of(meetings.begin(), meetings.end(), [](const Meeting* m) { return m == nullptr; }),
            "TxtOutputWriter::writeStatus meetings vector must not contain a null Meeting pointer");
    if (!file.is_open()) return;

    file << "## SYSTEM STATUS ##\n\n";
    file << "-- Meetings --\n\n";
    for (const auto* m : meetings) {
        file << "[Meeting " << m->getIdentifier() << "]\n";
        file << "- Date: " << HelperFunctie::ymd_to_dmy(m->getDate()) << "\n";
        file << "- Location: " << m->getLocationLabel() << "\n";
        file << "- Participants: " << m->getTotalParticipants() << "\n\n";
    }
    file << "-- Rooms --\n";
    for (const auto& r : rooms)
        file << "- " << r.getIdentifier() << " (cap: " << r.getCapacity() << ")\n";

    file << "\n-- CO2 summary --\n";
    int total = 0;
    for (const auto& rec : co2Records) total += rec.totalCO2;
    file << "Total CO2: " << total << "g\n";
    for (const auto& rec : co2Records)
        file << "- " << rec.meetingId << ": total " << rec.totalCO2 << "g\n";
}

void TxtOutputWriter::writeCO2(const vector<CO2Record>& co2Records) {
    if (!file.is_open()) return;

    file << "## SYSTEM STATUS ##\n\n";
    file << "-- CO2 summary --\n";
    int total = 0;
    for (const auto& rec : co2Records) total += rec.totalCO2;
    file << "Total CO2: " << total << "g\n";
    for (const auto& rec : co2Records) {
        file << "- " << rec.meetingId << ": total " << rec.totalCO2 << "g";
        if (rec.cateringCO2 > 0)
            file << " (meeting: " << rec.meetingCO2 << "g, catering: " << rec.cateringCO2 << "g)";
        file << "\n";
    }
}

void TxtOutputWriter::writeCatering(const vector<CateringRecord>& records) {
    if (!file.is_open()) return;

    file << "## CATERING REPORT ##\n\n";
    map<string, vector<const CateringRecord*>> byCampus;
    for (const auto& r : records) byCampus[r.campusId].push_back(&r);

    for (const auto& [campusId, recs] : byCampus) {
        file << "-- Campus: " << campusId << " --\n";
        double subtotal = 0.0;
        int subtotalP = 0;
        for (const auto* rec : recs) {
            file << "\n[Meeting " << rec->meetingId << "]\n";
            file << "  Room: "         << rec->roomId       << "\n";
            file << "  Date: "         << HelperFunctie::ymd_to_dmy(rec->date) << "\n";
            file << "  Participants: " << rec->participants << "\n";
            file << "  Cost: €"        << fixed << setprecision(2) << rec->cost << "\n";
            subtotal  += rec->cost;
            subtotalP += rec->participants;
        }
        file << "\n  Subtotal for " << campusId << ": "
             << recs.size() << " meetings, "
             << subtotalP   << " participants, "
             << "€" << fixed << setprecision(2) << subtotal << "\n\n";
    }
    file << "-- TOTAL --\n";
    double grand = 0.0;
    for (const auto& r : records) grand += r.cost;
    file << "Meetings with catering: " << records.size() << "\n";
    file << "Total cost: €" << fixed << setprecision(2) << grand << "\n";
}

// ── logging ──────────────────────────────────────────────────────────────────
// No REQUIRE/ENSURE below: these just format and print primitive values (strings/ints),
// there's no domain invariant to violate, so contracts here would be presentation-layer noise.

void TxtOutputWriter::print(OutputLevel level, const string& message) {
    logMessage(level, message);
}

void TxtOutputWriter::printOnlineMeetingProcessed(const string& meetingId, int totalCO2) {
    logMessage(OutputLevel::INFO,
               "Meeting '" + meetingId +
               "' is online — no physical room involvement. CO2: " +
               to_string(totalCO2) + "g");
}

void TxtOutputWriter::printMeetingCannotBeScheduled(const string& meetingId,
                                                     const string& roomId) {
    logMessage(OutputLevel::WARNING,
               "Meeting '" + meetingId +
               "' cannot be scheduled — room '" + roomId + "' is already occupied.");
}

void TxtOutputWriter::printPhysicalMeetingScheduled(const string& meetingId,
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
    logMessage(OutputLevel::INFO, oss.str());
}
