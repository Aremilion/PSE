#include "SystemData.h"
#include <iostream>
#include <fstream>
#include <map>
#include <unordered_set>
#include <set>
#include "DesignByContract.h"
#include "HelperFunctie.h"
#include "OutputManager.h"
#include "WriteReport.h"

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

    // Voor fysieke meetings: dezelfde (room, date) combinatie mag maar 1x
    // voorkomen. Online meetings hebben geen room, dus geen check nodig.
    if (!m.getIsOnline() && m.getRoom() != nullptr) {
        const string roomId = m.getRoom()->getIdentifier();
        for (const auto& existing : meetings) {
            if (!existing.getIsOnline()
                && existing.getRoom() != nullptr
                && existing.getRoom()->getIdentifier() == roomId
                && existing.getDate() == m.getDate()) {
                REQUIRE(false, "Room is al geboekt op deze datum");
            }
        }
    }

    meetings.push_back(m);
}

void SystemData::addParticipation(const Participation& p, Meeting& m) {
    REQUIRE(p.isValid(), "Participation must be valid");

    // Capacity-check: alleen voor meetings met een room (fysiek).
    Room* room = m.getRoom();
    if (room != nullptr) {
        REQUIRE(m.getTotalParticipants() + 1 <= room->getCapacity(),
                "Room capacity exceeded");
    }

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
const vector<CateringRecord>& SystemData::getCateringRecords() const {
    return cateringRecords;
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
double SystemData::getOccupancyRate(Meeting m) const {
    int amountOfPeople = m.getParticipationCount() ;
    Room* r = m.getRoom() ;
    int capacity = r->getCapacity()  ;
    return amountOfPeople * 100.0 / capacity;
}

void SystemData::addCateringRecord(const CateringRecord& rec) {
    cateringRecords.push_back(rec);
}

bool SystemData::writeStatusReport(const string& filename, OutputFormat format) {
    REQUIRE(!filename.empty(), "Filename cannot be empty");
    return writeReport.writeStatusReport(filename, meetings, rooms, co2Records, format);
}

bool SystemData::writeCateringFile(const string& filename, OutputFormat format) {
    REQUIRE(!filename.empty(), "Filename cannot be empty");
    return writeReport.writeCateringReport(filename, cateringRecords, format);
}

bool SystemData::writeCO2File(const string& filename, OutputFormat format) {
    REQUIRE(!filename.empty(), "Filename cannot be empty");
    return writeReport.writeCO2Report(filename, co2Records, format);
}
