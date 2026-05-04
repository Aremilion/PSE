#include "SystemData.h"
#include <iostream>
#include <fstream>
#include <unordered_set>
#include <set>
#include "DesignByContract.h"
using namespace std;

/*
 *
 *CATERING COSTS ARE MAGIC NUMBERS AND SO ARE CO2
 *INTERNAL : 10.59
 *EXTERNAL : 20.79
 *CO2 ONLINE : 30G
 *CO2 INTERNAl : 120g
 *CO2 EXTERNAL : 1200g
*/
double internalCost = 10.59;
double externalCost = 20.79;
static constexpr int CO2_ONLINE   = 30;
static constexpr int CO2_INTERNAL = 120;
static constexpr int CO2_EXTERNAL = 1200;


bool SystemData::isValid()  {
    //Loop 1 initialiseren meetings
    std::set<std::pair<std::string, std::chrono::year_month_day >> alreadySeenMeeting;

    for(auto& m : meetings){

        // Fysieke meetings: room moet bestaan, en geen dubbele bezetting.
        // Online meetings: geen room, dus deze checks overslaan.
        Room* room = nullptr;
        if (!m.get_isOnline()) {
            room = const_cast<SystemData*>(this)->findRoomById(m.getRoomId());
            auto resultMeeting = alreadySeenMeeting.insert({m.getRoomId(), m.getDate()});
            REQUIRE(room != nullptr , "Meeting should be taking place in an existing room.") ;
            REQUIRE(resultMeeting.second, "No 2 meetings in the same room at the same time");
        }

        // Deel 2 initialiseren vr participations
        std::set<std::pair<std::string, std::string>> alreadySeenParticipation;

        for( auto& p : participations) {
            auto resultParticipation = alreadySeenParticipation.insert({p.getMeetingId(), p.getUserName()});

            REQUIRE(resultParticipation.second,    //.second is de bool voor of de insert lukt, lukt die niet => id zal er al in
                "A user cannot participate twice in the same meeting.");

            // Capacity-check geldt enkel voor fysieke meetings (online heeft geen room).
            if (room != nullptr) {
                ENSURE(room->getCapacity() >= m.getParticipationCount() ,
                    "All participants should be able to fit into one room. ");
            }
        }
    }
    return true;
};

void SystemData::addCampus(const Campus& c) {
    REQUIRE(isValid(), "SystemData should be valid before adding a campus.");
    campuses.push_back(c);
    ENSURE(isValid(), "SystemData must be valid after adding a campus.");
}

void SystemData::addBuilding(const Building& b) {
    REQUIRE(isValid(), "SystemData should be valid before adding a building.");
    buildings.push_back(b);
    ENSURE(isValid(), "SystemData must be valid after adding a building.");
}

Campus* SystemData::findCampusById(const string& id) {
    for (auto& c : campuses) {
        if (c.getIdentifier() == id)
            return &c;
    }
    return nullptr;
}

Campus* SystemData::findCampusByName(const string& name) {
    for (auto& c : campuses) {
        if (c.getName() == name)
            return &c;
    }
    return nullptr;
}

Building* SystemData::findBuildingById(const string& id) {
    for (auto& b : buildings) {
        if (b.getIdentifier() == id)
            return &b;
    }
    return nullptr;
}


void SystemData::addRoom(const Room& r) {
    REQUIRE(isValid(),
        "SystemData should be valid before adding a room. ");
    //all room elements are valid (checked in room.cpp)
    rooms.push_back(r);

    ENSURE(isValid(),
        "SystemData must be valid after adding a room.");
}

void SystemData::addMeeting(const Meeting& m) {
    REQUIRE(isValid(),
        "SystemData should be valid before planning a meeting. ");
    //all meeting elements are valid (checked in meeting.cpp)
    meetings.push_back(m);

    ENSURE(isValid(),
        "SystemData must be valid after planning a meeting.");
}

void SystemData::addParticipation(const Participation& p, Meeting& m){
    REQUIRE(isValid(),
        "SystemData should be valid before adding participants. ");
    //all participations are valid (checked in participation.cpp)
    participations.push_back(p);
    m.setParticipationCount(m.getParticipationCount()+1) ;


    ENSURE(isValid(),
        "SystemData must be valid after adding participants. ");
    //DE MEETING MOET MINSTENS 1 PARTICIPANT HEBBEN
    ENSURE(size(participations)>= 1,
        "Every meeting should have at least 1 participant ");

}

void SystemData::addCatering(const Catering &c ,  Campus* campus ) {
    REQUIRE(isValid(),
        "SystemData should be valid before adding catering.");
    REQUIRE(campus != nullptr, "Campus pointer should not be null when adding catering.");
    campus->setCampusHasCatering(true);
    caterings.push_back(c);
}
Room* SystemData::findRoomById(const string& id){
    for(auto& r : rooms){  //iterate the rooms
        if(r.getIdentifier() == id) //correct room
            return &r;
    }
    return nullptr;  //there is no correct room in the vector
}

Catering *SystemData::findCateringByCampus(const Campus &c) {
    for (auto& l : caterings) {
        if (l.getCampusId() == c.getIdentifier()) {
            return &l ;
        }

    }
    return nullptr;
}

Meeting* SystemData::findMeetingById(const string& id){
    for(auto& m : meetings){
        if(m.getIdentifier() == id)
            return &m;
    }
    return nullptr;
}

int SystemData::countParticipants(const string& meetingId)const{
    int count = 0;

    for(auto& p : participations){
        if(p.getMeetingId() == meetingId)
            count++;
    }

    return count;
}

string SystemData::ymd_to_dmy(std::chrono::year_month_day date) {
    int y = static_cast<int>(date.year());
    unsigned int m = static_cast<unsigned int>(date.month());
    unsigned int d = static_cast<unsigned int>(date.day());

    return format("{:02d}/{:02d}/{:04d}", d, m, y);
}

bool SystemData::writeStatusReport(const std::string& filename)  {
    std::ofstream file(filename); //outputfilestream

    if(!file.is_open()){
        return false;
    }

    file << "## ==== [SYSTEM STATUS] ==== ##\n\n";
    file << "--== Meetings ==--\n\n";

    for(const auto& meeting : meetings){
        std::string displayId = meeting.getIdentifier();
        if (displayId.rfind("Meeting_", 0) == 0) {
            displayId = displayId.substr(8);
        }

        file << "[Meeting " << displayId << "]\n";
        file << "- Time: "     << ymd_to_dmy(meeting.getDate())   << "\n";
        if (meeting.get_isOnline()) {
            file << "- Location: online\n";
        } else {
            file << "- Location: " << meeting.getRoomId() << "\n";
        }
        if(meeting.getAllowsExternals()){
            file << "- Externals allowed\n";
        }

        // Catering status: een online meeting heeft geen fysieke campus, dus nooit catering.
        // Anders: Present als de campus van de room van deze meeting catering heeft.
        std::string cateringStatus = "Not Present";
        if (!meeting.get_isOnline()) {
            Room* room = findRoomById(meeting.getRoomId());
            if (room != nullptr) {
                Campus* campus = room->getCampus();
                if (campus != nullptr && campus->getCampusHasCatering()) {
                    cateringStatus = "Present";
                }
            }
        }
        file << "- Catering: " << cateringStatus << "\n";

        // CO2 voor deze specifieke meeting opzoeken in co2Records
        int meetingTotalCO2 = 0;
        for (const auto& rec : co2Records) {
            if (rec.meetingId == meeting.getIdentifier()) {
                meetingTotalCO2 = rec.totalCO2;
                break;
            }
        }
        file << "- CO2 emitted: " << meetingTotalCO2 << "g\n";
        file << "\n";
    }   // <-- einde van de meetings-loop

    file << "\n" << "--== Rooms ==--\n";
    for (const auto& room : rooms) {
        file << "- " << room.getIdentifier() << "\n"
             << "  " << "Capacity: " << room.getCapacity() << " people\n";
    }

    file << "\n--== CO2 summary ==--\n";
    file << "Total CO2 emitted by all processed meetings: "
         << totalCO2Emissions << "g\n";
    for (const auto& rec : co2Records) {
        std::string displayId = rec.meetingId;
        if (displayId.rfind("Meeting_", 0) == 0) {
            displayId = displayId.substr(8);
        }

        file << "- [Meeting " << displayId << "]"
             << ": meeting = "  << rec.meetingCO2  << "g"
             << ", catering = " << rec.cateringCO2 << "g"
             << ", total = "    << rec.totalCO2    << "g\n";
    }

    file.close();
    return true;
}


void SystemData::processMeetings() {
    unordered_set<string> occupied;

    REQUIRE(isValid(), "SystemData should be valid before processing meetings.");

    for (auto it = meetings.begin(); it != meetings.end(); ) {
    meetng.process();
        //tellen hoeveel internal en hoeveel external participants
        int internalCount = 0;
        int externalCount = 0;
        meeting.getpart()
        for (const auto& p : participations) {
            if (p.getMeetingId() == it->getIdentifier()) {
                if (p.getIsExternal()) externalCount++;
                else internalCount++;
            }
        }
        int totalParticipants = internalCount + externalCount;

        //---------- MEETING IS ONLINE ----------
        if (it->get_isOnline()) {
            int meetingCO2 = totalParticipants * CO2_ONLINE;

            CO2Record co2rec;
            co2rec.meetingId   = it->getIdentifier();
            co2rec.roomId      = "";
            co2rec.isOnline    = true;
            co2rec.participants = totalParticipants;
            co2rec.meetingCO2  = meetingCO2;
            co2rec.cateringCO2 = 0; //want online
            co2rec.totalCO2    = meetingCO2;
            co2rec.date        = it->getDate();
            addCO2Record(co2rec);

            cout << "Meeting '" << it->getIdentifier()
                 << "' is online — no physical room involvement. "
                 << "CO2: " << meetingCO2 << "g\n";
            ++it;
            continue;
        }

        //---------- MEETING IS IN PERSON ----------
        int meetingCO2 = internalCount * CO2_INTERNAL + externalCount * CO2_EXTERNAL;
        int cateringCO2 = 0;

        if (it->get_hasCatering()) {
            Room* room = findRoomById(it->getRoomId());
            if (room) {
                Campus* campus = room->getCampus();
                if (campus) {
                    double totalCost = internalCount * internalCost + externalCount * externalCost;

                    CateringRecord rec;
                    rec.meetingId = it->getIdentifier();
                    rec.roomId = it->getRoomId();
                    rec.campusId = campus->getIdentifier();
                    rec.date = it->getDate();
                    rec.participants = internalCount + externalCount;
                    rec.cost = totalCost;

                    addCateringRecord(rec);

                    Catering* cat = findCateringByCampus(*campus);
                    if (cat != nullptr) {
                        cateringCO2 = cat->getCO2() * totalParticipants;
                    }
                }
            }
        }


        auto d = it->getDate();

        string dateStr =
            to_string(static_cast<unsigned int>(d.day())) + "/" +
            to_string(static_cast<unsigned int>(d.month())) + "/" +
            to_string(static_cast<int>(d.year()));

        string key = it->getRoomId() + "@" + dateStr;
        if (isUnderRenovation(it->getRoomId(), d)) {
            cerr << "ERROR: Room '" << it->getRoomId()
                 << "' is under renovation on '" << dateStr
                 << "'. Meeting '" << it->getIdentifier()
                 << "' cancelled.\n";
            it = meetings.erase(it);
        }
        else if (occupied.contains(key)) {
            cerr << "ERROR: Room '" << it->getRoomId()
                 << "' already occupied on '" << dateStr
                 << "'. Meeting in room '" << it->getRoomId()
                 << "' cancelled.\n";
            it = meetings.erase(it);
        }
        else {
            occupied.insert(key);

            Room* room = findRoomById(it->getRoomId());
            if (room != nullptr) {
                OccupancyRecord record;
                record.meetingId    = it->getIdentifier();
                record.roomId       = it->getRoomId();
                record.participants = it->getParticipationCount();
                record.capacity     = room->getCapacity();
                record.date         = d;
                occupancyRecords.push_back(record);

                cout << "Meeting '" << dateStr
                     << "' (" << it->getIdentifier()
                     << ") took place in room '" << it->getRoomId()
                     << "' on '" << dateStr
                     << "'. Occupancy: " << record.participants
                     << "/" << record.capacity
                     << " (" << record.occupancyRate() << "%). "
                     << "CO2: meeting = " << meetingCO2
                     << "g, catering = " << cateringCO2 << "g.\n";
            } else {
                cout << "Meeting '" << dateStr
                     << "' (" << it->getIdentifier()
                     << ") took place in room '" << it->getRoomId()
                     << "' on '" << dateStr << "'.\n";
            }

            CO2Record co2rec;
            co2rec.meetingId    = it->getIdentifier();
            co2rec.roomId       = it->getRoomId();
            co2rec.isOnline     = false;
            co2rec.participants = totalParticipants;
            co2rec.meetingCO2   = meetingCO2;
            co2rec.cateringCO2  = cateringCO2;
            co2rec.totalCO2     = meetingCO2 + cateringCO2;
            co2rec.date         = d;
            addCO2Record(co2rec);

            ++it;
        }
    }



    ENSURE(isValid(), "SystemData should still be valid after processing meetings.");
}

void SystemData::addRenovation(const Renovation& r) {
    REQUIRE(isValid(), "SystemData should be valid before adding a renovation.");
    // Room must exist
    REQUIRE(findRoomById(r.getRoomId()) != nullptr,
            "Renovation must reference an existing room.");
    renovations.push_back(r);
    ENSURE(isValid(), "SystemData must be valid after adding a renovation.");
}

bool SystemData::isUnderRenovation(const string& roomId,
                                    chrono::year_month_day date) const {
    for (const auto& r : renovations) {
        if (r.getRoomId() == roomId &&
            r.getStartDate() <= date &&
            date <= r.getEndDate()) {
            return true;
            }
    }
    return false;
}

const vector<OccupancyRecord>& SystemData::getOccupancyRecords() const {
    return occupancyRecords;
}

void SystemData::addCateringRecord(const CateringRecord& rec) {
    cateringRecords.push_back(rec);
}

bool SystemData::writeCateringFile(const std::string& filename) {
    std::ofstream out(filename);
    if (!out) return false;

    for (const auto& r : cateringRecords) {
        out << r.meetingId << ";"
            << r.roomId << ";"
            << r.campusId << ";"
            << ymd_to_dmy(r.date) << ";"
            << r.participants << ";"
            << r.cost << "\n";
    }
    return true;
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
