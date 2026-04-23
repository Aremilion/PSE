#include "SystemData.h"
#include <iostream>
#include <fstream>
#include <unordered_set>
#include <set>
#include "DesignByContract.h"
using namespace std;

bool SystemData::isValid()  {
    //Loop 1 initialiseren meetings
    std::set<std::pair<std::string, std::chrono::year_month_day >> alreadySeenMeeting;

    for(auto& m : meetings){

        //MEETING MOET IN EEN BESTAANDE ROOM PLAATSVINDEN
        Room* room = const_cast<SystemData*>(this)->findRoomById(m.getRoomId());
        auto resultMeeting = alreadySeenMeeting.insert({m.getRoomId(), m.getDate()});
        REQUIRE(room != nullptr , "Meeting should be taking place in an existing room.") ;
        REQUIRE(resultMeeting.second, "No 2 meetings in the same room at the same time");


        // Deel 2 initialiseren vr participations
        std::set<std::pair<std::string, std::string>> alreadySeenParticipation;

        for( auto& p : participations) {
            auto resultParticipation = alreadySeenParticipation.insert({p.getMeetingId(), p.getUserName()});

            REQUIRE(resultParticipation.second,    //.second is de bool voor of de insert lukt, lukt die niet => id zal er al in
                "A user cannot participate twice in the same meeting.");

            //ALLE PARTICIPANTS MOETEN IN DE ROOM PASSEN
            ENSURE(room->getCapacity() >= m.getParticipationCount() ,
                "All participants should be able to fit into one room. ");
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

void SystemData::addCatering(const Catering &c ,  Meeting& m ) {
    REQUIRE(isValid(),
        "SystemData should be valid before adding catering.");
    m.setCateringTrue();
    caterings.push_back(c);
}
Room* SystemData::findRoomById(const string& id){
    for(auto& r : rooms){  //iterate the rooms
        if(r.getIdentifier() == id) //correct room
            return &r;
    }
    return nullptr;  //there is no correct room in the vector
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

    auto today = std::chrono::system_clock::now();
    auto today_date = std::chrono::floor<std::chrono::days>(today);  //wss een makkelijkere manier mr ik ben blij dat het werkt

    file <<"Past meetings:";

    for(const auto& meeting : meetings){


        Room* room = findRoomById(meeting.getRoomId());

        // Convert date to comparable value
        std::chrono::year_month_day ymd = meeting.getDate();
        auto meeting_days = std::chrono::sys_days(ymd);

        if(meeting_days <= today_date){

            // Past meetings
            if(room){
                file << "\n" << "\t"<< "- " << room->getIdentifier()
                     << "\t"<<", " << ymd_to_dmy(meeting.getDate()) << "\n";
            }

            file <<"\t"  "  " << meeting.getLabel() << "\n";

            bool first = true;
            for(const auto& p : participations){
                if(p.getMeetingId() == meeting.getIdentifier()){
                    if (first) file << "\t" "  ";
                    if(!first) file << ", ";
                    file << p.getUserName();
                    first = false;
                }
            }

            file << "\n";
            file << "\t" "  " << "Meeting ID: " << meeting.getIdentifier() << "\n";
        }


    }
    file << "\n" ;


    file << "Future meetings:\n";

    for(const auto& meeting : meetings){

        std::chrono::sys_days meeting_days =
            std::chrono::sys_days(meeting.getDate());
            Room* room = findRoomById(meeting.getRoomId());

        //future meeting
        if(meeting_days > today_date){

            if(room){
                file << "\t" << "- " << room->getIdentifier()
                     << ", " << ymd_to_dmy(meeting.getDate()) << "\n";
            }

            file << "\t" "  "<<meeting.getLabel() << "\n";

            bool first = true;
            for(const auto& p : participations){
                if(p.getMeetingId() == meeting.getIdentifier()){
                    if (first)file << "\t" "  ";
                    if(!first)file << ", ";
                    file << p.getUserName();
                    first = false;
                }
            }

            file << "\n";
            file << "\t" "  " << "Meeting ID: " << meeting.getIdentifier() << "\n";
        }
        file << "\n" ;
    }

    file <<"\n"<< "Conflicts:\n";

    for(size_t i = 0; i < meetings.size(); i++){
        for(size_t j = i+1; j < meetings.size(); j++){

            const auto& m1 = meetings[i];
            const auto& m2 = meetings[j];

            if(m1.getRoomId() == m2.getRoomId() &&
               m1.getDate() == m2.getDate()){


                file << "\t" << "- " << m1.getRoomId()
                     << ", " << ymd_to_dmy(m1.getDate()) << "\n";

                file << "\t" "  " << m1.getLabel() << "\n";

                bool first = true;
                for(const auto& p : participations){
                    if(p.getMeetingId() == m1.getIdentifier()){
                        if (first) file << "\t" "  ";
                        if(!first) file << ", ";
                        file << p.getUserName();
                        first = false;
                    }
                }

                file << "\n";
                file << "\t" "  " << "Meeting ID: " << m1.getIdentifier() << "\n";
                file << "\t" "  " << "Reason: conflict with meeting "
                     << m2.getIdentifier() << "\n";
            }
        }

    }

    file << "\n" << "Rooms:\n";

    for(const auto& room : rooms){
        file << "\t" << "- " << room.getIdentifier() << "\n"
             << "\t" "  " << "Capacity: " << room.getCapacity() << " people\n";
    }

    file.close();
    return true;
}
void SystemData::processMeetings() {
    unordered_set<string> occupied;

    REQUIRE(isValid(), "SystemData should be valid before processing meetings.");

    for (auto it = meetings.begin(); it != meetings.end(); ) {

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
                     << " (" << record.occupancyRate() << "%).\n";
            } else {
                cout << "Meeting '" << dateStr
                     << "' (" << it->getIdentifier()
                     << ") took place in room '" << it->getRoomId()
                     << "' on '" << dateStr << "'.\n";
            }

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
