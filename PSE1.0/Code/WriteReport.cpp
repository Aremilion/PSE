#include "WriteReport.h"
#include <iomanip>
#include <map>
#include <sstream>
#include "Meeting.h"
#include "Room.h"
#include "HelperFunctie.h"
#include "DesignByContract.h"

using namespace std;

// ─── helpers ────────────────────────────────────────────────────────────────

bool WriteReport::isValid(const string& filename) const {
    return !filename.empty();
}

string WriteReport::jsonEscape(const string& s) {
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

string WriteReport::isoDate(chrono::year_month_day ymd) {
    ostringstream ss;
    ss << setfill('0')
       << setw(4) << static_cast<int>(ymd.year())      << "-"
       << setw(2) << static_cast<unsigned>(ymd.month()) << "-"
       << setw(2) << static_cast<unsigned>(ymd.day());
    return ss.str();
}

// ─── public dispatch ────────────────────────────────────────────────────────

bool WriteReport::writeStatusReport(const string& filename,
                                    const vector<Meeting>& meetings,
                                    const vector<Room>& rooms,
                                    const vector<CO2Record>& co2Records,
                                    OutputFormat format) const {
    REQUIRE(isValid(filename), "Filename cannot be empty");
    ofstream file(filename);
    if (!file.is_open()) return false;
    switch (format) {
        case OutputFormat::HTML: writeStatusHTML(file, meetings, rooms, co2Records); break;
        case OutputFormat::JSON: writeStatusJSON(file, meetings, rooms, co2Records); break;
        default:                 writeStatusTXT (file, meetings, rooms, co2Records); break;
    }
    return true;
}

bool WriteReport::writeCO2Report(const string& filename,
                                 const vector<CO2Record>& co2Records,
                                 OutputFormat format) const {
    REQUIRE(isValid(filename), "Filename cannot be empty");
    ofstream file(filename);
    if (!file.is_open()) return false;
    switch (format) {
        case OutputFormat::HTML: writeCO2HTML(file, co2Records); break;
        case OutputFormat::JSON: writeCO2JSON(file, co2Records); break;
        default:                 writeCO2TXT (file, co2Records); break;
    }
    return true;
}

bool WriteReport::writeCateringReport(const string& filename,
                                      const vector<CateringRecord>& cateringRecords,
                                      OutputFormat format) const {
    REQUIRE(isValid(filename), "Filename cannot be empty");
    ofstream file(filename);
    if (!file.is_open()) return false;
    switch (format) {
        case OutputFormat::HTML: writeCateringHTML(file, cateringRecords); break;
        case OutputFormat::JSON: writeCateringJSON(file, cateringRecords); break;
        default:                 writeCateringTXT (file, cateringRecords); break;
    }
    return true;
}

// ─── TXT ────────────────────────────────────────────────────────────────────

void WriteReport::writeStatusTXT(ofstream& out,
                                 const vector<Meeting>& meetings,
                                 const vector<Room>& rooms,
                                 const vector<CO2Record>& co2Records) const {
    out << "## SYSTEM STATUS ##\n\n";
    out << "-- Meetings --\n\n";
    for (const auto& m : meetings) {
        out << "[Meeting " << m.getIdentifier() << "]\n";
        out << "- Date: " << HelperFunctie::ymd_to_dmy(m.getDate()) << "\n";
        if (m.getIsOnline()) {
            out << "- Location: online\n";
        } else {
            Room* r = m.getRoom();
            out << "- Location: " << (r ? r->getIdentifier() : "unknown") << "\n";
        }
        out << "- Participants: " << m.getTotalParticipants() << "\n\n";
    }
    out << "-- Rooms --\n";
    for (const auto& r : rooms) {
        out << "- " << r.getIdentifier() << " (cap: " << r.getCapacity() << ")\n";
    }
    out << "\n-- CO2 summary --\n";
    int total = 0;
    for (const auto& rec : co2Records) total += rec.totalCO2;
    out << "Total CO2: " << total << "g\n";
    for (const auto& rec : co2Records) {
        out << "- " << rec.meetingId << ": total " << rec.totalCO2 << "g\n";
    }
}

void WriteReport::writeCO2TXT(ofstream& out,
                              const vector<CO2Record>& co2Records) const {
    out << "## SYSTEM STATUS ##\n\n";
    out << "-- CO2 summary --\n";
    int total = 0;
    for (const auto& rec : co2Records) total += rec.totalCO2;
    out << "Total CO2: " << total << "g\n";
    for (const auto& rec : co2Records) {
        out << "- " << rec.meetingId << ": total " << rec.totalCO2 << "g";
        if (rec.cateringCO2 > 0)
            out << " (meeting: " << rec.meetingCO2 << "g, catering: " << rec.cateringCO2 << "g)";
        out << "\n";
    }
}

void WriteReport::writeCateringTXT(ofstream& out,
                                   const vector<CateringRecord>& records) const {
    out << "## CATERING REPORT ##\n\n";
    map<string, vector<const CateringRecord*>> byCampus;
    for (const auto& r : records) byCampus[r.campusId].push_back(&r);
    for (const auto& [campusId, recs] : byCampus) {
        out << "-- Campus: " << campusId << " --\n";
        double subtotal = 0.0;
        int subtotalP = 0;
        for (const auto* rec : recs) {
            out << "\n[Meeting " << rec->meetingId << "]\n";
            out << "  Room: "         << rec->roomId       << "\n";
            out << "  Date: "         << HelperFunctie::ymd_to_dmy(rec->date) << "\n";
            out << "  Participants: " << rec->participants << "\n";
            out << "  Cost: €"        << fixed << setprecision(2) << rec->cost << "\n";
            subtotal  += rec->cost;
            subtotalP += rec->participants;
        }
        out << "\n  Subtotal for " << campusId << ": "
            << recs.size() << " meetings, "
            << subtotalP   << " participants, "
            << "€" << fixed << setprecision(2) << subtotal << "\n\n";
    }
    out << "-- TOTAL --\n";
    double grand = 0.0;
    for (const auto& r : records) grand += r.cost;
    out << "Meetings with catering: " << records.size() << "\n";
    out << "Total cost: €" << fixed << setprecision(2) << grand << "\n";
}

// ─── HTML ───────────────────────────────────────────────────────────────────

void WriteReport::writeStatusHTML(ofstream& out,
                                  const vector<Meeting>& meetings,
                                  const vector<Room>& rooms,
                                  const vector<CO2Record>& co2Records) const {
    out << "<!DOCTYPE html>\n"
        << "<html lang=\"nl\">\n"
        << "<head><meta charset=\"UTF-8\"><title>System Status</title></head>\n"
        << "<body>\n"
        << "<h1>System Status</h1>\n"
        << "<h2>Meetings</h2>\n";
    for (const auto& m : meetings) {
        string loc = m.getIsOnline() ? "online"
                     : (m.getRoom() ? m.getRoom()->getIdentifier() : "unknown");
        out << "<div class=\"meeting\">\n"
            << "<h3>Meeting " << m.getIdentifier() << "</h3>\n"
            << "<p>Date: " << HelperFunctie::ymd_to_dmy(m.getDate()) << "</p>\n"
            << "<p>Location: " << loc << "</p>\n"
            << "<p>Participants: " << m.getTotalParticipants() << "</p>\n"
            << "</div>\n";
    }
    out << "<h2>Rooms</h2>\n";
    if (!rooms.empty()) {
        out << "<ul>\n";
        for (const auto& r : rooms)
            out << "<li>" << r.getIdentifier() << " (cap: " << r.getCapacity() << ")</li>\n";
        out << "</ul>\n";
    }
    out << "<h2>CO2 Summary</h2>\n";
    int total = 0;
    for (const auto& rec : co2Records) total += rec.totalCO2;
    out << "<p>Total CO2: " << total << "g</p>\n";
    for (const auto& rec : co2Records)
        out << "<p>" << rec.meetingId << ": total " << rec.totalCO2 << "g</p>\n";
    out << "</body>\n</html>\n";
}

void WriteReport::writeCO2HTML(ofstream& out,
                               const vector<CO2Record>& co2Records) const {
    out << "<!DOCTYPE html>\n"
        << "<html lang=\"nl\">\n"
        << "<head><meta charset=\"UTF-8\"><title>CO2 Report</title></head>\n"
        << "<body>\n"
        << "<h1>CO2 Report</h1>\n"
        << "<h2>CO2 Summary</h2>\n";
    int total = 0;
    for (const auto& rec : co2Records) total += rec.totalCO2;
    out << "<p>Total CO2: " << total << "g</p>\n";
    for (const auto& rec : co2Records) {
        out << "<p>" << rec.meetingId << ": total " << rec.totalCO2 << "g";
        if (rec.cateringCO2 > 0)
            out << " (meeting: " << rec.meetingCO2 << "g, catering: " << rec.cateringCO2 << "g)";
        out << "</p>\n";
    }
    out << "</body>\n</html>\n";
}

void WriteReport::writeCateringHTML(ofstream& out,
                                    const vector<CateringRecord>& records) const {
    out << "<!DOCTYPE html>\n"
        << "<html lang=\"nl\">\n"
        << "<head><meta charset=\"UTF-8\"><title>Catering Report</title></head>\n"
        << "<body>\n"
        << "<h1>Catering Report</h1>\n";
    map<string, vector<const CateringRecord*>> byCampus;
    for (const auto& r : records) byCampus[r.campusId].push_back(&r);
    for (const auto& [campusId, recs] : byCampus) {
        out << "<h2>Campus: " << campusId << "</h2>\n";
        double subtotal = 0.0;
        for (const auto* rec : recs) {
            out << "<div class=\"meeting\">\n"
                << "<h3>Meeting " << rec->meetingId << "</h3>\n"
                << "<p>Room: "         << rec->roomId       << "</p>\n"
                << "<p>Date: "         << HelperFunctie::ymd_to_dmy(rec->date) << "</p>\n"
                << "<p>Participants: " << rec->participants << "</p>\n"
                << "<p>Cost: &euro;" << fixed << setprecision(2) << rec->cost << "</p>\n"
                << "</div>\n";
            subtotal += rec->cost;
        }
        out << "<p>Subtotal " << campusId << ": "
            << recs.size() << " meetings, "
            << "&euro;" << fixed << setprecision(2) << subtotal << "</p>\n";
    }
    out << "<h2>Total</h2>\n";
    double grand = 0.0;
    for (const auto& r : records) grand += r.cost;
    out << "<p>Meetings with catering: " << records.size() << "</p>\n"
        << "<p>Total cost: &euro;" << fixed << setprecision(2) << grand << "</p>\n"
        << "</body>\n</html>\n";
}

// ─── JSON ───────────────────────────────────────────────────────────────────

void WriteReport::writeStatusJSON(ofstream& out,
                                  const vector<Meeting>& meetings,
                                  const vector<Room>& rooms,
                                  const vector<CO2Record>& co2Records) const {
    int total = 0;
    for (const auto& rec : co2Records) total += rec.totalCO2;

    out << "{\n";

    out << "  \"meetings\": [";
    if (meetings.empty()) {
        out << "],\n";
    } else {
        out << "\n";
        for (size_t i = 0; i < meetings.size(); ++i) {
            const auto& m = meetings[i];
            string loc = m.getIsOnline() ? "online"
                         : (m.getRoom() ? m.getRoom()->getIdentifier() : "unknown");
            out << "    {\n"
                << "      \"id\": \""           << jsonEscape(m.getIdentifier())           << "\",\n"
                << "      \"date\": \""          << isoDate(m.getDate())                   << "\",\n"
                << "      \"location\": \""      << jsonEscape(loc)                        << "\",\n"
                << "      \"participants\": "    << m.getTotalParticipants()               << "\n"
                << "    }";
            out << (i + 1 < meetings.size() ? "," : "") << "\n";
        }
        out << "  ],\n";
    }

    out << "  \"rooms\": [";
    if (rooms.empty()) {
        out << "],\n";
    } else {
        out << "\n";
        for (size_t i = 0; i < rooms.size(); ++i) {
            out << "    {\n"
                << "      \"id\": \""       << jsonEscape(rooms[i].getIdentifier()) << "\",\n"
                << "      \"capacity\": "   << rooms[i].getCapacity()              << "\n"
                << "    }";
            out << (i + 1 < rooms.size() ? "," : "") << "\n";
        }
        out << "  ],\n";
    }

    out << "  \"co2Summary\": {\n"
        << "    \"totalCO2\": " << total << ",\n"
        << "    \"records\": [";
    if (co2Records.empty()) {
        out << "]\n";
    } else {
        out << "\n";
        for (size_t i = 0; i < co2Records.size(); ++i) {
            const auto& rec = co2Records[i];
            out << "      {\n"
                << "        \"meetingId\": \"" << jsonEscape(rec.meetingId) << "\",\n"
                << "        \"totalCO2\": "    << rec.totalCO2             << "\n"
                << "      }";
            out << (i + 1 < co2Records.size() ? "," : "") << "\n";
        }
        out << "    ]\n";
    }
    out << "  }\n"
        << "}\n";
}

void WriteReport::writeCO2JSON(ofstream& out,
                               const vector<CO2Record>& co2Records) const {
    int total = 0;
    for (const auto& rec : co2Records) total += rec.totalCO2;

    out << "{\n"
        << "  \"totalCO2\": " << total << ",\n"
        << "  \"records\": [";
    if (co2Records.empty()) {
        out << "]\n";
    } else {
        out << "\n";
        for (size_t i = 0; i < co2Records.size(); ++i) {
            const auto& rec = co2Records[i];
            out << "    {\n"
                << "      \"meetingId\": \""   << jsonEscape(rec.meetingId) << "\",\n"
                << "      \"isOnline\": "       << (rec.isOnline ? "true" : "false") << ",\n"
                << "      \"participants\": "   << rec.participants          << ",\n"
                << "      \"meetingCO2\": "     << rec.meetingCO2            << ",\n"
                << "      \"cateringCO2\": "    << rec.cateringCO2           << ",\n"
                << "      \"totalCO2\": "       << rec.totalCO2              << ",\n"
                << "      \"date\": \""         << isoDate(rec.date)         << "\"\n"
                << "    }";
            out << (i + 1 < co2Records.size() ? "," : "") << "\n";
        }
        out << "  ]\n";
    }
    out << "}\n";
}

void WriteReport::writeCateringJSON(ofstream& out,
                                    const vector<CateringRecord>& records) const {
    map<string, vector<const CateringRecord*>> byCampus;
    for (const auto& r : records) byCampus[r.campusId].push_back(&r);

    out << "{\n"
        << "  \"campuses\": [";
    if (byCampus.empty()) {
        out << "],\n";
    } else {
        out << "\n";
        size_t ci = 0;
        for (const auto& [campusId, recs] : byCampus) {
            double subtotal = 0.0;
            for (const auto* r : recs) subtotal += r->cost;
            out << "    {\n"
                << "      \"campusId\": \"" << jsonEscape(campusId) << "\",\n"
                << "      \"meetings\": [\n";
            for (size_t i = 0; i < recs.size(); ++i) {
                const auto* rec = recs[i];
                out << "        {\n"
                    << "          \"meetingId\": \""   << jsonEscape(rec->meetingId)           << "\",\n"
                    << "          \"roomId\": \""       << jsonEscape(rec->roomId)              << "\",\n"
                    << "          \"date\": \""         << isoDate(rec->date)                   << "\",\n"
                    << "          \"participants\": "   << rec->participants                    << ",\n"
                    << "          \"cost\": "           << fixed << setprecision(2) << rec->cost << "\n"
                    << "        }";
                out << (i + 1 < recs.size() ? "," : "") << "\n";
            }
            out << "      ],\n"
                << "      \"subtotalCost\": " << fixed << setprecision(2) << subtotal << "\n"
                << "    }";
            out << (++ci < byCampus.size() ? "," : "") << "\n";
        }
        out << "  ],\n";
    }

    double grand = 0.0;
    for (const auto& r : records) grand += r.cost;
    out << "  \"total\": {\n"
        << "    \"meetingsWithCatering\": " << records.size()                         << ",\n"
        << "    \"totalCost\": "            << fixed << setprecision(2) << grand      << "\n"
        << "  }\n"
        << "}\n";
}
