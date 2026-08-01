#include "HtmlOutputWriter.h"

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

HtmlOutputWriter::HtmlOutputWriter(const string& filename)
    : file(filename) {
    REQUIRE(!filename.empty(), "HtmlOutputWriter::HtmlOutputWriter requires a non-empty filename");
}

// ── helpers ──────────────────────────────────────────────────────────────────

string HtmlOutputWriter::levelPrefix(OutputLevel level) {
    switch (level) {
        case OutputLevel::WARNING: return "[WARNING]";
        case OutputLevel::ERROR:   return "[ERROR]";
        default:                   return "[INFO]";
    }
}

void HtmlOutputWriter::logMessage(OutputLevel level, const string& message) {
    string full = levelPrefix(level) + " " + message;
    if (level == OutputLevel::ERROR || level == OutputLevel::WARNING)
        cerr << full << "\n";
    else
        cout << full << "\n";
}

// ── rapport ──────────────────────────────────────────────────────────────────

void HtmlOutputWriter::writeStatus(const vector<Meeting*>& meetings,
                                    const vector<Room>& rooms,
                                    const vector<CO2Record>& co2Records) {
    REQUIRE(std::none_of(meetings.begin(), meetings.end(), [](const Meeting* m) { return m == nullptr; }),
            "HtmlOutputWriter::writeStatus meetings vector must not contain a null Meeting pointer");
    if (!file.is_open()) return;

    file << "<!DOCTYPE html>\n"
         << "<html lang=\"nl\">\n"
         << "<head><meta charset=\"UTF-8\"><title>System Status</title></head>\n"
         << "<body>\n"
         << "<h1>System Status</h1>\n"
         << "<h2>Meetings</h2>\n";

    for (const auto* m : meetings) {
        string loc = m->getLocationLabel();
        file << "<div class=\"meeting\">\n"
             << "<h3>Meeting " << m->getIdentifier() << "</h3>\n"
             << "<p>Date: " << HelperFunctie::ymd_to_dmy(m->getDate()) << "</p>\n"
             << "<p>Location: " << loc << "</p>\n"
             << "<p>Participants: " << m->getTotalParticipants() << "</p>\n"
             << "</div>\n";
    }

    file << "<h2>Rooms</h2>\n";
    if (!rooms.empty()) {
        file << "<ul>\n";
        for (const auto& r : rooms)
            file << "<li>" << r.getIdentifier() << " (cap: " << r.getCapacity() << ")</li>\n";
        file << "</ul>\n";
    }

    file << "<h2>CO2 Summary</h2>\n";
    int total = 0;
    for (const auto& rec : co2Records) total += rec.totalCO2;
    file << "<p>Total CO2: " << total << "g</p>\n";
    for (const auto& rec : co2Records)
        file << "<p>" << rec.meetingId << ": total " << rec.totalCO2 << "g</p>\n";
    file << "</body>\n</html>\n";
}

void HtmlOutputWriter::writeCO2(const vector<CO2Record>& co2Records) {
    if (!file.is_open()) return;

    file << "<!DOCTYPE html>\n"
         << "<html lang=\"nl\">\n"
         << "<head><meta charset=\"UTF-8\"><title>CO2 Report</title></head>\n"
         << "<body>\n"
         << "<h1>CO2 Report</h1>\n"
         << "<h2>CO2 Summary</h2>\n";
    int total = 0;
    for (const auto& rec : co2Records) total += rec.totalCO2;
    file << "<p>Total CO2: " << total << "g</p>\n";
    for (const auto& rec : co2Records) {
        file << "<p>" << rec.meetingId << ": total " << rec.totalCO2 << "g";
        if (rec.cateringCO2 > 0)
            file << " (meeting: " << rec.meetingCO2 << "g, catering: " << rec.cateringCO2 << "g)";
        file << "</p>\n";
    }
    file << "</body>\n</html>\n";
}

void HtmlOutputWriter::writeCatering(const vector<CateringRecord>& records) {
    if (!file.is_open()) return;

    file << "<!DOCTYPE html>\n"
         << "<html lang=\"nl\">\n"
         << "<head><meta charset=\"UTF-8\"><title>Catering Report</title></head>\n"
         << "<body>\n"
         << "<h1>Catering Report</h1>\n";

    map<string, vector<const CateringRecord*>> byCampus;
    for (const auto& r : records) byCampus[r.campusId].push_back(&r);

    for (const auto& [campusId, recs] : byCampus) {
        file << "<h2>Campus: " << campusId << "</h2>\n";
        double subtotal = 0.0;
        for (const auto* rec : recs) {
            file << "<div class=\"meeting\">\n"
                 << "<h3>Meeting " << rec->meetingId << "</h3>\n"
                 << "<p>Room: "         << rec->roomId       << "</p>\n"
                 << "<p>Date: "         << HelperFunctie::ymd_to_dmy(rec->date) << "</p>\n"
                 << "<p>Participants: " << rec->participants << "</p>\n"
                 << "<p>Cost: &euro;" << fixed << setprecision(2) << rec->cost << "</p>\n"
                 << "</div>\n";
            subtotal += rec->cost;
        }
        file << "<p>Subtotal " << campusId << ": "
             << recs.size() << " meetings, "
             << "&euro;" << fixed << setprecision(2) << subtotal << "</p>\n";
    }

    double grand = 0.0;
    for (const auto& r : records) grand += r.cost;
    file << "<h2>Total</h2>\n"
         << "<p>Meetings with catering: " << records.size() << "</p>\n"
         << "<p>Total cost: &euro;" << fixed << setprecision(2) << grand << "</p>\n"
         << "</body>\n</html>\n";
}

// ── logging ──────────────────────────────────────────────────────────────────
// No REQUIRE/ENSURE below: these just format and print primitive values (strings/ints),
// there's no domain invariant to violate, so contracts here would be presentation-layer noise.

void HtmlOutputWriter::print(OutputLevel level, const string& message) {
    logMessage(level, message);
}

void HtmlOutputWriter::printOnlineMeetingProcessed(const string& meetingId, int totalCO2) {
    logMessage(OutputLevel::INFO,
               "Meeting '" + meetingId +
               "' is online — no physical room involvement. CO2: " +
               to_string(totalCO2) + "g");
}

void HtmlOutputWriter::printMeetingCannotBeScheduled(const string& meetingId,
                                                      const string& roomId) {
    logMessage(OutputLevel::WARNING,
               "Meeting '" + meetingId +
               "' cannot be scheduled — room '" + roomId + "' is already occupied.");
}

void HtmlOutputWriter::printPhysicalMeetingScheduled(const string& meetingId,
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
