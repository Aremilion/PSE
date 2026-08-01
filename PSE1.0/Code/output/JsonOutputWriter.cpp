#include "JsonOutputWriter.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>

#include "Meeting.h"
#include "Room.h"
#include "DesignByContract.h"

using namespace std;

JsonOutputWriter::JsonOutputWriter(const string& filename)
    : file(filename) {
    REQUIRE(!filename.empty(), "JsonOutputWriter::JsonOutputWriter requires a non-empty filename");
}

// ── helpers ──────────────────────────────────────────────────────────────────

string JsonOutputWriter::levelPrefix(OutputLevel level) {
    switch (level) {
        case OutputLevel::WARNING: return "[WARNING]";
        case OutputLevel::ERROR:   return "[ERROR]";
        default:                   return "[INFO]";
    }
}

void JsonOutputWriter::logMessage(OutputLevel level, const string& message) {
    string full = levelPrefix(level) + " " + message;
    if (level == OutputLevel::ERROR || level == OutputLevel::WARNING)
        cerr << full << "\n";
    else
        cout << full << "\n";
}

string JsonOutputWriter::jsonEscape(const string& s) {
    string out;
    for (char c : s) {
        if      (c == '"')  out += "\\\"";
        else if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else if (c == '\t') out += "\\t";
        else                out += c;
    }
    return out;
}

string JsonOutputWriter::isoDate(chrono::year_month_day ymd) {
    ostringstream ss;
    ss << setfill('0')
       << setw(4) << static_cast<int>(ymd.year())       << "-"
       << setw(2) << static_cast<unsigned>(ymd.month()) << "-"
       << setw(2) << static_cast<unsigned>(ymd.day());
    return ss.str();
}

// ── rapport ──────────────────────────────────────────────────────────────────

void JsonOutputWriter::writeStatus(const vector<Meeting*>& meetings,
                                    const vector<Room>& rooms,
                                    const vector<CO2Record>& co2Records) {
    REQUIRE(std::none_of(meetings.begin(), meetings.end(), [](const Meeting* m) { return m == nullptr; }),
            "JsonOutputWriter::writeStatus meetings vector must not contain a null Meeting pointer");
    if (!file.is_open()) return;

    int total = 0;
    for (const auto& rec : co2Records) total += rec.totalCO2;

    file << "{\n";

    file << "  \"meetings\": [";
    if (meetings.empty()) {
        file << "],\n";
    } else {
        file << "\n";
        for (size_t i = 0; i < meetings.size(); ++i) {
            const auto* m = meetings[i];
            string loc = m->getLocationLabel();
            file << "    {\n"
                 << "      \"id\": \""        << jsonEscape(m->getIdentifier())  << "\",\n"
                 << "      \"date\": \""       << isoDate(m->getDate())          << "\",\n"
                 << "      \"location\": \""   << jsonEscape(loc)               << "\",\n"
                 << "      \"participants\": " << m->getTotalParticipants()      << "\n"
                 << "    }";
            file << (i + 1 < meetings.size() ? "," : "") << "\n";
        }
        file << "  ],\n";
    }

    file << "  \"rooms\": [";
    if (rooms.empty()) {
        file << "],\n";
    } else {
        file << "\n";
        for (size_t i = 0; i < rooms.size(); ++i) {
            file << "    {\n"
                 << "      \"id\": \""     << jsonEscape(rooms[i].getIdentifier()) << "\",\n"
                 << "      \"capacity\": " << rooms[i].getCapacity()               << "\n"
                 << "    }";
            file << (i + 1 < rooms.size() ? "," : "") << "\n";
        }
        file << "  ],\n";
    }

    file << "  \"co2Summary\": {\n"
         << "    \"totalCO2\": " << total << ",\n"
         << "    \"records\": [";
    if (co2Records.empty()) {
        file << "]\n";
    } else {
        file << "\n";
        for (size_t i = 0; i < co2Records.size(); ++i) {
            const auto& rec = co2Records[i];
            file << "      {\n"
                 << "        \"meetingId\": \"" << jsonEscape(rec.meetingId) << "\",\n"
                 << "        \"totalCO2\": "    << rec.totalCO2             << "\n"
                 << "      }";
            file << (i + 1 < co2Records.size() ? "," : "") << "\n";
        }
        file << "    ]\n";
    }
    file << "  }\n"
         << "}\n";
}

void JsonOutputWriter::writeCO2(const vector<CO2Record>& co2Records) {
    if (!file.is_open()) return;

    int total = 0;
    for (const auto& rec : co2Records) total += rec.totalCO2;

    file << "{\n"
         << "  \"totalCO2\": " << total << ",\n"
         << "  \"records\": [";
    if (co2Records.empty()) {
        file << "]\n";
    } else {
        file << "\n";
        for (size_t i = 0; i < co2Records.size(); ++i) {
            const auto& rec = co2Records[i];
            file << "    {\n"
                 << "      \"meetingId\": \""  << jsonEscape(rec.meetingId)            << "\",\n"
                 << "      \"isOnline\": "      << (rec.isOnline ? "true" : "false")   << ",\n"
                 << "      \"participants\": "  << rec.participants                    << ",\n"
                 << "      \"meetingCO2\": "    << rec.meetingCO2                      << ",\n"
                 << "      \"cateringCO2\": "   << rec.cateringCO2                     << ",\n"
                 << "      \"totalCO2\": "      << rec.totalCO2                        << ",\n"
                 << "      \"date\": \""        << isoDate(rec.date)                   << "\"\n"
                 << "    }";
            file << (i + 1 < co2Records.size() ? "," : "") << "\n";
        }
        file << "  ]\n";
    }
    file << "}\n";
}

void JsonOutputWriter::writeCatering(const vector<CateringRecord>& records) {
    if (!file.is_open()) return;

    map<string, vector<const CateringRecord*>> byCampus;
    for (const auto& r : records) byCampus[r.campusId].push_back(&r);

    file << "{\n"
         << "  \"campuses\": [";
    if (byCampus.empty()) {
        file << "],\n";
    } else {
        file << "\n";
        size_t ci = 0;
        for (const auto& [campusId, recs] : byCampus) {
            double subtotal = 0.0;
            for (const auto* r : recs) subtotal += r->cost;
            file << "    {\n"
                 << "      \"campusId\": \"" << jsonEscape(campusId) << "\",\n"
                 << "      \"meetings\": [\n";
            for (size_t i = 0; i < recs.size(); ++i) {
                const auto* rec = recs[i];
                file << "        {\n"
                     << "          \"meetingId\": \""  << jsonEscape(rec->meetingId) << "\",\n"
                     << "          \"roomId\": \""      << jsonEscape(rec->roomId)   << "\",\n"
                     << "          \"date\": \""        << isoDate(rec->date)        << "\",\n"
                     << "          \"participants\": "  << rec->participants         << ",\n"
                     << "          \"cost\": "          << fixed << setprecision(2)
                                                        << rec->cost                << "\n"
                     << "        }";
                file << (i + 1 < recs.size() ? "," : "") << "\n";
            }
            file << "      ],\n"
                 << "      \"subtotalCost\": " << fixed << setprecision(2) << subtotal << "\n"
                 << "    }";
            file << (++ci < byCampus.size() ? "," : "") << "\n";
        }
        file << "  ],\n";
    }

    double grand = 0.0;
    for (const auto& r : records) grand += r.cost;
    file << "  \"total\": {\n"
         << "    \"meetingsWithCatering\": " << records.size()                    << ",\n"
         << "    \"totalCost\": "            << fixed << setprecision(2) << grand << "\n"
         << "  }\n"
         << "}\n";
}

// ── logging ──────────────────────────────────────────────────────────────────
// No REQUIRE/ENSURE below: these just format and print primitive values (strings/ints),
// there's no domain invariant to violate, so contracts here would be presentation-layer noise.

void JsonOutputWriter::print(OutputLevel level, const string& message) {
    logMessage(level, message);
}

void JsonOutputWriter::printOnlineMeetingProcessed(const string& meetingId, int totalCO2) {
    logMessage(OutputLevel::INFO,
               "Meeting '" + meetingId +
               "' is online — no physical room involvement. CO2: " +
               to_string(totalCO2) + "g");
}

void JsonOutputWriter::printMeetingCannotBeScheduled(const string& meetingId,
                                                      const string& roomId) {
    logMessage(OutputLevel::WARNING,
               "Meeting '" + meetingId +
               "' cannot be scheduled — room '" + roomId + "' is already occupied.");
}

void JsonOutputWriter::printPhysicalMeetingScheduled(const string& meetingId,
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
