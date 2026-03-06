#include "SystemData.h"
#include <iostream>
#include <fstream>
#include <unordered_set>
#include <cassert>
#include "DesignByContract.h"
using namespace std;


bool SystemData::isValid() const {
    //vr meetings
    for(const auto& m : meetings){

        //MEETING MOET IN EEN BESTAANDE ROOM PLAATSVINDEN
        Room* room = const_cast<SystemData*>(this)->findRoomById(m.getRoomId());
        REQUIRE(room != nullptr,
            "Meeting should be taking place in an existing room. ");

        int participants = 0;
        for(const auto& p : participations){
            if(p.getMeetingId() == m.getIdentifier())
                participants++;
        }

        //ALLE PARTICIPANTS MOETEN IN DE ROOM PASSEN
        ENSURE(room->getCapacity() >= participants,
            "All participants should be able to fit into one room. ");

        //DE MEETING MOET MINSTENS 1 PARTICIPANT HEBBEN
        ENSURE(participants >= 1,
            "Every meeting should have at least 1 participant ");
    }

    //1 PARTICIPANT MEERDERE KEREN IN 1 MEETING
    for (auto it:participations) {
        for (auto it2: participations) {
            REQUIRE(!(it.getMeetingId() == it2.getMeetingId() &&
                      it.getUserName() == it2.getUserName()),
                    "A user cannot participate twice in the same meeting. ");
        }
    }

    //MEERDERE MEETINGS OP HETZELFDE MOMENT IN DEZELFDE ROOM
    for (auto it = meetings.begin(); it != meetings.end(); ++it) {
        for (auto it2 = it + 1; it2 != meetings.end(); ++it2) {
            REQUIRE(!(it->getRoomId() == it2->getRoomId() &&
                      it->getDate() == it2->getDate()),
                    "Two meetings cannot take place in the same room on the same date. ");
        }
    }
    return true;
}

void SystemData::addRoom(const Room& r){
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

void SystemData::addParticipation(const Participation& p){
    REQUIRE(isValid(),
        "SystemData should be valid before adding participants. ");
    //all participations are valid (checked in participation.cpp)
    participations.push_back(p);

    ENSURE(isValid(),
        "SystemData must be valid after adding participants. ");
}

Room* SystemData::findRoomById(const string& id){
    REQUIRE(isValid(),
        "SystemData should be valid in findRoomById. ");
    for(auto& r : rooms){  //iterate the rooms
        if(r.getIdentifier() == id) //correct room
            return &r;
    }
    return nullptr;  //there is no correct room in the vector
}

Meeting* SystemData::findMeetingById(const string& id){
    REQUIRE(isValid(),
        "SystemData should be valid in findMeetingById. ");
    for(auto& m : meetings){
        if(m.getIdentifier() == id)
            return &m;
    }
    return nullptr;
}

int SystemData::countParticipants(const string& meetingId){
    REQUIRE(isValid(),
        "SystemData should be valid in countParticipants. ");
    int count = 0;

    for(auto& p : participations){
        if(p.getMeetingId() == meetingId)
            count++;
    }

    return count;
}

bool SystemData::isConsistent(){
    REQUIRE(isValid(),
        "SystemData should be valid in isConsistent. ");
    for(auto& m : meetings){  //iterate meetings

        Room* room = findRoomById(m.getRoomId());  //pointer to room
        if(room == nullptr)
            return false;  //nullptr would mean the room isnt in the vector

        if (!m.isValid()) { //validity check
            cerr << "ERROR: Invalid meeting '" << m.getIdentifier() << "'. Cancelled.\n";
            return false;
        }

        int participants = countParticipants(m.getIdentifier());

        if(participants > room->getCapacity())
            return false;  //the amount of participants should not be bigger than the capacity
    }

    return true;
}

#include <fstream>
#include <iostream>

bool SystemData::writeStatusReport(const std::string& filename)  {
    REQUIRE(isValid(),
        <<<<<<<"SystemData should be valid before writing a Status Report. ");
    std::ofstream file(filename);

    if(!file.is_open()){
        std::cout << "Error: cannot create output file.\n";
        return false;
    }

    file << "Past meetings:\n";

    for(const auto& meeting : meetings){

        Room* room = findRoomById(meeting.getRoomId());

        if(room){
            file << "- " << room->getIdentifier()
                << ", " << meeting.getDate() << "\n";
        }
        file << meeting.getLabel() << "\n";

        // Participants
        bool first = true;

        for(const auto& p : participations){
            if(p.getMeetingId() == meeting.getIdentifier()){
                if(!first) file << ", ";
                file << p.getUserName();
                first = false;
            }
        }

        file << "\n";
        file << "Meeting ID: " << meeting.getIdentifier() << "\n\n";
    }

    file << "Rooms:\n";

    for(const auto& room : rooms){
        file << "- " << room.getIdentifier()
            << " (" << room.getName()
            << ", capacity: " << room.getCapacity()
            << ")\n";
    }

    file.close();
    return true;
}

void SystemData::processMeetings() {
    unordered_set<string> occupied;

    REQUIRE(isValid(),
        "SystemData should be valid before processing meetings. ");
    for (auto it = meetings.begin(); it != meetings.end(); ){

        auto d = it->getDate();

        string dateStr =
            to_string(int(d.year())) + "-" +
            to_string(unsigned(d.month())) + "-" +
            to_string(unsigned(d.day()));
        string key = it->getRoomId() + "@" + dateStr;

        if (occupied.find(key) != occupied.end()) {
            cerr << "ERROR: Room '" << it->getRoomId()
                 << "' already occupied on '" << dateStr
                 << "'. Meeting in room '" << it->getRoomId()
                 << "' cancelled.\n";

            it = meetings.erase(it);
        }
        else {
            occupied.insert(key);

            cout << "Meeting '" << dateStr
                 << "' (" << it->getIdentifier()
                 << ") took place in room '" << it->getRoomId()
                 << "' on '" << dateStr
                 << "'.\n";

            ++it;
        }
    }
    ENSURE(isValid(),
        "SystemData should still be valid after processing meetings. ");

}


