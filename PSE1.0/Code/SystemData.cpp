#include "SystemData.h"
#include <iostream>
#include <fstream>
#include <map>
#include <unordered_set>
#include <set>
#include "DesignByContract.h"
#include "HelperFunctie.h"
#include "WriteReport.h"

using namespace std;

SystemData::SystemData() {
    initCheck = this;

    ENSURE(properlyConstructed(), "SystemData::SystemData must leave the object properly constructed");
    ENSURE(isValid(), "A newly constructed SystemData should be empty and internally consistent.");
}

SystemData::SystemData(SystemData&& other) noexcept
    : campuses(std::move(other.campuses)),
      buildings(std::move(other.buildings)),
      rooms(std::move(other.rooms)),
      meetings(std::move(other.meetings)),
      participations(std::move(other.participations)),
      caterings(std::move(other.caterings)),
      co2Records(std::move(other.co2Records)),
      occupancyRecords(std::move(other.occupancyRecords)),
      cateringRecords(std::move(other.cateringRecords)),
      totalCO2Emissions(other.totalCO2Emissions),
      writeReport(std::move(other.writeReport))
{
    REQUIRE(other.properlyConstructed(), "SystemData move constructor requires a properly constructed source object");

    initCheck = this;
    other.initCheck = nullptr;
    other.totalCO2Emissions = 0;

    ENSURE(properlyConstructed(), "SystemData::SystemData(SystemData&&) must leave the object properly constructed");
}

SystemData& SystemData::operator=(SystemData&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    REQUIRE(other.properlyConstructed(), "SystemData move assignment requires a properly constructed source object");

    campuses = std::move(other.campuses);
    buildings = std::move(other.buildings);
    rooms = std::move(other.rooms);
    meetings = std::move(other.meetings);
    participations = std::move(other.participations);
    caterings = std::move(other.caterings);
    co2Records = std::move(other.co2Records);
    occupancyRecords = std::move(other.occupancyRecords);
    cateringRecords = std::move(other.cateringRecords);
    totalCO2Emissions = other.totalCO2Emissions;
    writeReport = std::move(other.writeReport);

    initCheck = this;
    other.initCheck = nullptr;
    other.totalCO2Emissions = 0;

    ENSURE(properlyConstructed(), "SystemData::operator=(SystemData&&) must leave the object properly constructed");

    return *this;
}

bool SystemData::properlyConstructed() const {
    return initCheck == this;
}

bool SystemData::isValid() const {
    set<pair<string, chrono::year_month_day>> seenRoomDate;

    for (const auto& mPtr : meetings) {
        const Meeting& m = *mPtr;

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
    REQUIRE(properlyConstructed(), "SystemData::addCampus requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to add a campus");

    campuses.push_back(c);

    ENSURE(properlyConstructed(), "SystemData::addCampus must leave the SystemData object properly constructed");
    ENSURE(isValid(), "SystemData must remain valid after adding a campus");
    ENSURE(findCampusById(c.getIdentifier()) != nullptr, "SystemData::addCampus must result in the campus being findable by its identifier");
}

void SystemData::addBuilding(const Building& b) {
    REQUIRE(properlyConstructed(), "SystemData::addBuilding requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to add a building");

    buildings.push_back(b);

    ENSURE(properlyConstructed(), "SystemData::addBuilding must leave the SystemData object properly constructed");
    ENSURE(isValid(), "SystemData must remain valid after adding a building");
    ENSURE(findBuildingById(b.getIdentifier()) != nullptr, "SystemData::addBuilding must result in the building being findable by its identifier");
}

Campus* SystemData::findCampusById(const string& id) const {
    REQUIRE(properlyConstructed(), "SystemData::findCampusById requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to find a campus by ID");

    for (const auto& c : campuses) {
        if (c.getIdentifier() == id)
            return const_cast<Campus*>(&c);
    }
    return nullptr;
}

Campus* SystemData::findCampusByName(const string& name) const {
    REQUIRE(properlyConstructed(), "SystemData::findCampusByName requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to find a campus by name");

    for (const auto& c : campuses) {
        if (c.getName() == name)
            return const_cast<Campus*>(&c);
    }
    return nullptr;
}

Building* SystemData::findBuildingById(const string& id) const {
    REQUIRE(properlyConstructed(), "SystemData::findBuildingById requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to find a building by ID");

    for (const auto& b : buildings) {
        if (b.getIdentifier() == id)
            return const_cast<Building*>(&b);
    }
    return nullptr;
}

void SystemData::addRoom(const Room& r) {
    REQUIRE(properlyConstructed(), "SystemData::addRoom requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to add a room");

    rooms.push_back(r);

    ENSURE(properlyConstructed(), "SystemData::addRoom must leave the SystemData object properly constructed");
    ENSURE(isValid(), "SystemData must remain valid after adding a room");
    ENSURE(findRoomById(r.getIdentifier()) != nullptr, "SystemData::addRoom must result in the room being findable by its identifier");
}

void SystemData::addMeeting(std::unique_ptr<Meeting> m) {
    REQUIRE(properlyConstructed(), "SystemData::addMeeting requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to add a meeting");
    REQUIRE(m != nullptr, "Meeting pointer cannot be null");
    REQUIRE(m->isValid(), "Meeting must be valid");

    for (const auto& existing : meetings) {
        REQUIRE(!m->conflictsWith(*existing), "Room is already booked on this date");
    }

    string meetingId = m->getIdentifier();
    meetings.push_back(std::move(m));

    ENSURE(properlyConstructed(), "SystemData::addMeeting must leave the SystemData object properly constructed");
    ENSURE(isValid(), "SystemData must remain valid after adding a meeting");
    ENSURE(findMeetingById(meetingId) != nullptr, "SystemData::addMeeting must result in the meeting being findable by its identifier");
}

void SystemData::addParticipation(const Participation& p, Meeting& m) {
    REQUIRE(properlyConstructed(), "SystemData::addParticipation requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to add a participation");
    REQUIRE(p.isValid(), "Participation must be valid");

    // Capacity-check: alleen voor meetings met een room (fysiek).
    Room* room = m.getRoom();
    if (room != nullptr) {
        REQUIRE(m.getTotalParticipants() + 1 <= room->getCapacity(),
                "Room capacity exceeded");
    }

    m.addParticipant(p);
    size_t sizeBefore = participations.size();
    participations.push_back(p);

    ENSURE(properlyConstructed(), "SystemData::addParticipation must leave the SystemData object properly constructed");
    ENSURE(isValid(), "SystemData must remain valid after adding a participation");
    ENSURE(participations.size() == sizeBefore + 1, "SystemData::addParticipation must increase the participations list size by exactly one");
}

void SystemData::addCatering(const Catering& c, Campus* campus) {
    REQUIRE(properlyConstructed(), "SystemData::addCatering requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to add catering");
    REQUIRE(campus != nullptr, "Campus cannot be null");

    campus->setCampusHasCatering(true);
    caterings.push_back(c);

    ENSURE(properlyConstructed(), "SystemData::addCatering must leave the SystemData object properly constructed");
    ENSURE(isValid(), "SystemData must remain valid after adding catering");
    ENSURE(findCateringByCampus(*campus) != nullptr, "SystemData::addCatering must result in the catering being findable by its campus");
}

Room* SystemData::findRoomById(const string& id) const {
    REQUIRE(properlyConstructed(), "SystemData::findRoomById requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to find a room by ID");

    for (const auto& r : rooms) {
        if (r.getIdentifier() == id)
            return const_cast<Room*>(&r);
    }
    return nullptr;
}

Catering* SystemData::findCateringByCampus(const Campus& c) const {
    REQUIRE(properlyConstructed(), "SystemData::findCateringByCampus requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to find catering by campus");

    for (const auto& cat : caterings) {
        if (cat.getCampusId() == c.getIdentifier())
            return const_cast<Catering*>(&cat);
    }
    return nullptr;
}

Meeting* SystemData::findMeetingById(const string& id) const {
    REQUIRE(properlyConstructed(), "SystemData::findMeetingById requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to find a meeting by ID");

    for (const auto& m : meetings) {
        if (m->getIdentifier() == id)
            return m.get();
    }
    return nullptr;
}

bool SystemData::hasConflictingMeeting(const Meeting& m) const {
    REQUIRE(properlyConstructed(), "SystemData::hasConflictingMeeting requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to check for a conflicting meeting");
    REQUIRE(m.properlyConstructed(), "SystemData::hasConflictingMeeting requires a properly constructed candidate Meeting");
    REQUIRE(m.isValid(), "SystemData::hasConflictingMeeting requires a valid candidate Meeting");

    for (const auto& existing : meetings) {
        if (m.conflictsWith(*existing)) return true;
    }
    return false;
}

Catering* SystemData::findCateringByRoom(const string& roomId) const {
    REQUIRE(properlyConstructed(), "SystemData::findCateringByRoom requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to find catering by room");

    Room* room = findRoomById(roomId);
    if (!room) return nullptr;

    Campus* campus = room->getCampus();
    if (!campus) return nullptr;

    return findCateringByCampus(*campus);
}

void SystemData::addRenovation(const Renovation& r) {
    REQUIRE(properlyConstructed(), "SystemData::addRenovation requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to add a renovation");

    Room* room = findRoomById(r.getRoomId());
    REQUIRE(room != nullptr, "Room must exist");

    room->addRenovation(r);

    ENSURE(properlyConstructed(), "SystemData::addRenovation must leave the SystemData object properly constructed");
    ENSURE(isValid(), "SystemData must remain valid after adding a renovation");
    ENSURE(room->isUnderRenovation(r.getStartDate()), "SystemData::addRenovation must result in the room being under renovation on the renovation's start date");
}

void SystemData::processMeetings(OutputWriter* out) {
    REQUIRE(properlyConstructed(), "SystemData::processMeetings requires a properly constructed SystemData object");
    REQUIRE(isValid(), "Vectordata should be valid before processing.");
    REQUIRE(out != nullptr, "OutputWriter cannot be null");

    out->print(OutputLevel::INFO, "Starting meeting processing...");

    std::unordered_set<std::string> occupiedRooms;

    for (auto it = meetings.begin(); it != meetings.end(); ) {
        Meeting::ProcessResult result = (*it)->process(this, occupiedRooms, out);

        if (result.shouldRemove) {
            it = meetings.erase(it);
        } else {
            ++it;
        }
    }

    out->print(OutputLevel::INFO, "Meeting processing completed.");

    ENSURE(properlyConstructed(), "SystemData::processMeetings must leave the SystemData object properly constructed");
    ENSURE(isValid(), "SystemData must remain valid after processing all meetings");
}

void SystemData::addCO2Record(const CO2Record& rec) {
    REQUIRE(properlyConstructed(), "SystemData::addCO2Record requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to add a CO2 record");

    co2Records.push_back(rec);
    int totalBefore = totalCO2Emissions;
    totalCO2Emissions += rec.totalCO2;

    ENSURE(properlyConstructed(), "SystemData::addCO2Record must leave the SystemData object properly constructed");
    ENSURE(isValid(), "SystemData must remain valid after adding a CO2 record");
    ENSURE(totalCO2Emissions == totalBefore + rec.totalCO2, "SystemData::addCO2Record must increase totalCO2Emissions by exactly the record's totalCO2 value");
}

const vector<CO2Record>& SystemData::getCO2Records() const {
    REQUIRE(properlyConstructed(), "SystemData::getCO2Records requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to get its CO2 records");
    return co2Records;
}
const vector<CateringRecord>& SystemData::getCateringRecords() const {
    REQUIRE(properlyConstructed(), "SystemData::getCateringRecords requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to get its catering records");
    return cateringRecords;
}

int SystemData::getTotalCO2Emissions() const {
    REQUIRE(properlyConstructed(), "SystemData::getTotalCO2Emissions requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to get its total CO2 emissions");
    return totalCO2Emissions;
}

void SystemData::addOccupancyRecord(const OccupancyRecord& rec) {
    REQUIRE(properlyConstructed(), "SystemData::addOccupancyRecord requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to add an occupancy record");

    size_t sizeBefore = occupancyRecords.size();
    occupancyRecords.push_back(rec);

    ENSURE(properlyConstructed(), "SystemData::addOccupancyRecord must leave the SystemData object properly constructed");
    ENSURE(isValid(), "SystemData must remain valid after adding an occupancy record");
    ENSURE(occupancyRecords.size() == sizeBefore + 1, "SystemData::addOccupancyRecord must increase occupancyRecords size by exactly one");
}

const vector<OccupancyRecord>& SystemData::getOccupancyRecords() const {
    REQUIRE(properlyConstructed(), "SystemData::getOccupancyRecords requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to get its occupancy records");
    return occupancyRecords;
}
double SystemData::getOccupancyRate(const Meeting& m) const {
    REQUIRE(properlyConstructed(), "SystemData::getOccupancyRate requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to compute an occupancy rate");
    REQUIRE(m.getRoom() != nullptr, "SystemData::getOccupancyRate requires a meeting with a non-null room; online meetings have no occupancy rate");

    int amountOfPeople = m.getParticipationCount() ;
    Room* r = m.getRoom() ;
    int capacity = r->getCapacity()  ;
    return amountOfPeople * 100.0 / capacity;
}

void SystemData::addCateringRecord(const CateringRecord& rec) {
    REQUIRE(properlyConstructed(), "SystemData::addCateringRecord requires a properly constructed SystemData object");
    REQUIRE(isValid(), "SystemData must be valid to add a catering record");

    size_t sizeBefore = cateringRecords.size();
    cateringRecords.push_back(rec);

    ENSURE(properlyConstructed(), "SystemData::addCateringRecord must leave the SystemData object properly constructed");
    ENSURE(isValid(), "SystemData must remain valid after adding a catering record");
    ENSURE(cateringRecords.size() == sizeBefore + 1, "SystemData::addCateringRecord must increase cateringRecords size by exactly one");
}

bool SystemData::writeStatusReport(OutputWriter* output) {
    REQUIRE(output != nullptr, "OutputWriter cannot be null");

    std::vector<Meeting*> meetingPtrs;
    meetingPtrs.reserve(meetings.size());
    for (const auto& m : meetings) {
        meetingPtrs.push_back(m.get());
    }

    return writeReport.writeStatusReport(meetingPtrs, rooms, co2Records, output);
}

bool SystemData::writeCateringFile(OutputWriter* output) {
    REQUIRE(output != nullptr, "OutputWriter cannot be null");
    return writeReport.writeCateringReport(cateringRecords, output);
}

bool SystemData::writeCO2File(OutputWriter* output) {
    REQUIRE(output != nullptr, "OutputWriter cannot be null");
    return writeReport.writeCO2Report(co2Records, output);
}
