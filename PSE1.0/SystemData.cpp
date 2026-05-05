#include "SystemData.h"
#include <iostream>
#include <fstream>
#include <map>
#include <unordered_set>
#include <set>
#include "DesignByContract.h"
#include "Helperfunctie.h"
#include "OutputManager.h"

using namespace std;

bool SystemData::isValid() const {
    set<pair<string, chrono::year_month_day>> seenRoomDate;

    for (const auto& m : meetings) {

        if (!m.isValid()) {
            return false;
        }

        if (!m.getIsOnline()) {
            Room* room = m.getRoom();
            if (room == nullptr) {
                return false;
            }

            auto key = make_pair(room->getIdentifier(), m.getDate());
            if (!seenRoomDate.insert(key).second) {
                return false;
            }

            if (room->getCapacity() < m.getTotalParticipants()) {
                return false;
            }
        }

        set<string> seenUsers;

        for (const auto& p : m.getInternalParticipants()) {
            if (!seenUsers.insert(p.getUserName()).second) {
                return false;
            }
        }

        for (const auto& p : m.getExternalParticipants()) {
            if (!seenUsers.insert(p.getUserName()).second) {
                return false;
            }
        }
    }

    return true;
}

void SystemData::addCampus(const Campus& c) {
    campuses.push_back(c);
}

void SystemData::addBuilding(const Building& b) {
    buildings.push_back(b);
}

Campus* SystemData::findCampusById(const string& id) const {
    for (const auto& c : campuses) {
        if (c.getIdentifier() == id)
            return const_cast<Campus*>(&c);
    }
    return nullptr;
}

Campus* SystemData::findCampusByName(const string& name) const {
    for (const auto& c : campuses) {
        if (c.getName() == name)
            return const_cast<Campus*>(&c);
    }
    return nullptr;
}

Building* SystemData::findBuildingById(const string& id) const {
    for (const auto& b : buildings) {
        if (b.getIdentifier() == id)
            return const_cast<Building*>(&b);
    }
    return nullptr;
}

void SystemData::addRoom(const Room& r) {
    rooms.push_back(r);
}

void SystemData::addMeeting(const Meeting& m) {
    REQUIRE(m.isValid(), "Meeting must be valid");
    meetings.push_back(m);
}

void SystemData::addParticipation(const Participation& p, Meeting& m) {
    REQUIRE(p.isValid(), "Participation must be valid");
    m.addParticipant(p);
    participations.push_back(p);
}

void SystemData::addCatering(const Catering& c, Campus* campus) {
    REQUIRE(campus != nullptr, "Campus cannot be null");

    campus->setCampusHasCatering(true);
    caterings.push_back(c);
}

Room* SystemData::findRoomById(const string& id) const {
    for (const auto& r : rooms) {
        if (r.getIdentifier() == id)
            return const_cast<Room*>(&r);
    }
    return nullptr;
}

Catering* SystemData::findCateringByCampus(const Campus& c) const {
    for (const auto& cat : caterings) {
        if (cat.getCampusId() == c.getIdentifier())
            return const_cast<Catering*>(&cat);
    }
    return nullptr;
}

Meeting* SystemData::findMeetingById(const string& id) const {
    for (const auto& m : meetings) {
        if (m.getIdentifier() == id)
            return const_cast<Meeting*>(&m);
    }
    return nullptr;
}

Catering* SystemData::findCateringByRoom(const string& roomId) const {
    Room* room = findRoomById(roomId);
    if (!room) return nullptr;

    Campus* campus = room->getCampus();
    if (!campus) return nullptr;

    return findCateringByCampus(*campus);
}

void SystemData::addRenovation(const Renovation& r) {
    Room* room = findRoomById(r.getRoomId());
    REQUIRE(room != nullptr, "Room must exist");

    room->addRenovation(r);
}

void SystemData::processMeetings() {
    REQUIRE(isValid() , "Vectordata should be valid before processing.") ;

    OutputManager::getInstance().print(OutputLevel::INFO,
                                       "Starting meeting processing...");

    std::unordered_set<std::string> occupiedRooms;

    for (auto it = meetings.begin(); it != meetings.end(); ) {
        Meeting::ProcessResult result = it->process(this, occupiedRooms);

        if (result.shouldRemove) {
            it = meetings.erase(it);
        } else {
            ++it;
        }
    }

    OutputManager::getInstance().print(OutputLevel::INFO,
                                       "Meeting processing completed.");
}

void SystemData::addCO2Record(const CO2Record& rec) {
    co2Records.push_back(rec);
    totalCO2Emissions += rec.totalCO2;
}

const vector<CO2Record>& SystemData::getCO2Records() const {
    return co2Records;
}

int SystemData::getTotalCO2Emissions() const {
    return totalCO2Emissions;
}

void SystemData::addOccupancyRecord(const OccupancyRecord& rec) {
    occupancyRecords.push_back(rec);
}

const vector<OccupancyRecord>& SystemData::getOccupancyRecords() const {
    return occupancyRecords;
}

void SystemData::addCateringRecord(const CateringRecord& rec) {
    cateringRecords.push_back(rec);
}

bool SystemData::writeStatusReport(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) return false;

    file << "## SYSTEM STATUS ##\n\n";

    file << "-- Meetings --\n\n";

    for (const auto& meeting : meetings) {

        string id = meeting.getIdentifier();

        file << "[Meeting " << id << "]\n";
        file << "- Date: " << ymd_to_dmy(meeting.getDate()) << "\n";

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
    file << "Total CO2: " << totalCO2Emissions << "g\n";

    for (const auto& rec : co2Records) {
        file << "- " << rec.meetingId
             << ": total " << rec.totalCO2 << "g\n";
    }

    return true;
}

bool SystemData::writeCateringFile(const string& filename) {
    REQUIRE(!filename.empty(), "Filename cannot be empty");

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
            out << "  Date: " << ymd_to_dmy(rec->date) << "\n";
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


bool SystemData::writeCO2File(const string& filename) {
    REQUIRE(!filename.empty(), "Filename cannot be empty");

    ofstream out(filename);
    if (!out) return false;

    out << "## SYSTEM STATUS ##\n\n";

    // -- Meetings --
    out << "-- Meetings --\n\n";
    for (const auto& m : meetings) {
        out << "[Meeting " << m.getIdentifier() << "]\n";
        out << "- Date: " << ymd_to_dmy(m.getDate()) << "\n";

        if (m.getIsOnline()) {
            out << "- Location: online\n";
        } else {
            out << "- Location: " << m.getRoomId() << "\n";
        }

        out << "- Participants: " << m.getTotalParticipants();
        if (m.getExternalCount() > 0) {
            out << " (" << m.getInternalCount() << " internal, "
                << m.getExternalCount() << " external)";
        }
        out << "\n\n";
    }

    // -- Rooms --
    out << "-- Rooms --\n";
    for (const auto& room : rooms) {
        out << "- " << room.getIdentifier()
            << " (cap: " << room.getCapacity() << ")\n";
    }
    out << "\n";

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