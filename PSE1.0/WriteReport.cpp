#include "WriteReport.h"
#include <fstream>
#include <iomanip>
#include <map>
#include "Meeting.h"
#include "Room.h"
#include "HelperFunctie.h"
#include "DesignByContract.h"

using namespace std;

bool WriteReport::isValid(const string& filename)const  {
    if (!filename.empty()) return true;
    return false;
}

bool WriteReport::writeStatusReport(const string& filename,
                                    const vector<Meeting>& meetings,
                                    const vector<Room>& rooms,
                                    const vector<CO2Record>& co2Records) const {
    REQUIRE(isValid(filename), "Filename cannot be empty");

    ofstream file(filename);
    if (!file.is_open()) return false;

    file << "## SYSTEM STATUS ##\n\n";

    file << "-- Meetings --\n\n";

    for (const auto& meeting : meetings) {
        string id = meeting.getIdentifier();

        file << "[Meeting " << id << "]\n";
        file << "- Date: " << HelperFunctie::ymd_to_dmy(meeting.getDate()) << "\n";

        if (meeting.getIsOnline()) {
            file << "- Location: online\n";
        } else {
            Room* room = meeting.getRoom();
            file << "- Location: "
                 << (room ? room->getIdentifier() : "unknown") << "\n";
        }

        file << "- Participants: " << meeting.getTotalParticipants() << "\n\n";
    }

    file << "-- Rooms --\n";

    for (const auto& room : rooms) {
        file << "- " << room.getIdentifier()
             << " (cap: " << room.getCapacity() << ")\n";
    }

    file << "\n-- CO2 summary --\n";
    int totalCO2 = 0;
    for (const auto& rec : co2Records) {
        totalCO2 += rec.totalCO2;
    }
    file << "Total CO2: " << totalCO2 << "g\n";

    for (const auto& rec : co2Records) {
        file << "- " << rec.meetingId
             << ": total " << rec.totalCO2 << "g\n";
    }

    file.close();
    ENSURE(true, "Status report written successfully");
    return true;
}

bool WriteReport::writeCO2Report(const string& filename,
                                      const vector<CO2Record>& co2Records) const {
    REQUIRE(isValid(filename), "Filename cannot be empty");

    ofstream out(filename);
    if (!out) return false;

    out << "## SYSTEM STATUS ##\n\n";

    // -- CO2 summary --
    out << "-- CO2 summary --\n";
    int totalCO2 = 0;

    for (const auto& co2rec : co2Records) {
        totalCO2 += co2rec.totalCO2;
    }

    out << "Total CO2: " << totalCO2 << "g\n";

    for (const auto& co2rec : co2Records) {
        out << "- " << co2rec.meetingId << ": total " << co2rec.totalCO2 << "g";
        if (co2rec.cateringCO2 > 0) {
            out << " (meeting: " << co2rec.meetingCO2 << "g, catering: "
                << co2rec.cateringCO2 << "g)";
        }
        out << "\n";
    }

    out.close();
    ENSURE(true, "CO2 file written successfully");
    return true;
}

bool WriteReport::writeCateringReport(const string& filename,
                                           const vector<CateringRecord>& cateringRecords) const {
    REQUIRE(isValid(filename), "Filename cannot be empty");

    ofstream out(filename);
    if (!out) return false;

    // Header
    out << "## CATERING REPORT ##\n\n";

    // Group by campus
    map<string, vector<const CateringRecord*>> byCampus;
    for (const auto& r : cateringRecords) {
        byCampus[r.campusId].push_back(&r);
    }

    // Write per campus
    for (const auto& [campusId, records] : byCampus) {
        out << "-- Campus: " << campusId << " --\n";

        double totalCost = 0.0;
        int totalParticipants = 0;

        for (const auto& rec : records) {
            out << "\n[Meeting " << rec->meetingId << "]\n";
            out << "  Room: " << rec->roomId << "\n";
            out << "  Date: " << HelperFunctie::ymd_to_dmy(rec->date) << "\n";
            out << "  Participants: " << rec->participants << "\n";
            out << "  Cost: €" << fixed << setprecision(2) << rec->cost << "\n";

            totalCost += rec->cost;
            totalParticipants += rec->participants;
        }

        out << "\n  Subtotal for " << campusId << ": "
            << records.size() << " meetings, "
            << totalParticipants << " participants, "
            << "€" << fixed << setprecision(2) << totalCost << "\n";
        out << "\n";
    }

    // Grand total
    out << "-- TOTAL --\n";
    double grandTotal = 0.0;
    int totalMeetings = 0;
    for (const auto& r : cateringRecords) {
        grandTotal += r.cost;
        totalMeetings++;
    }
    out << "Meetings with catering: " << totalMeetings << "\n";
    out << "Total cost: €" << fixed << setprecision(2) << grandTotal << "\n";

    out.close();
    ENSURE(true, "Catering file written successfully");
    return true;
}