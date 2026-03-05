#include "SystemData.h"
#include <iostream>
#include <fstream>
#include <unordered_set>
#include <cassert>

#include "DesignByContract.h"
#include "gtest/internal/gtest-port.h"
using namespace std;


bool SystemData::isValid() const {  //chechs relationships rather than objects

    for(const auto& r : rooms){
        if(!r.isValid()) return false;  //all room objects should be valid(but are already..?)
    }
    for(const auto& m : meetings){
        if(!m.isValid()) return false;  //all meeting objects should be valid(but are already..?)

        Room* room = const_cast<SystemData*>(this)->findRoomById(m.getRoomId());
        if(room == nullptr) return false;  //room should exist

        int participants = 0;
        for(const auto& p : participations){
            if(p.getMeetingId() == m.getIdentifier())
                participants++;
        }
        if(participants > room->getCapacity())
            return false;  //room cant carry more people than capacity
    }
    for(const auto& p : participations){
        if(!p.isValid()) return false;  //all participation objects should be valid(but are already..?)
        Meeting* meeting =
            const_cast<SystemData*>(this)->findMeetingById(p.getMeetingId());

        if(meeting == nullptr) return false;  //meeting should exist
    }
    return true;
}

void SystemData::addRoom(const Room& r){
    REQUIRE(isValid(),"Systemdata object should be valid.");
    REQUIRE(r.isValid(),"Object added to systemdata(room) should be valid.");
    rooms.push_back(r);
}

void SystemData::addMeeting(const Meeting& m) {
    REQUIRE(isValid(),"Systemdata object should be valid.");
    REQUIRE(m.isValid(),"Object added to systemdata(meeting) should be valid.");
    meetings.push_back(m);
}

void SystemData::addParticipation(const Participation& p){
    REQUIRE(isValid(),"Systemdata object should be valid.");
    REQUIRE(p.isValid(),"Object added to systemdata(participation) should be valid.");
    participations.push_back(p);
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

int SystemData::countParticipants(const string& meetingId){
    int count = 0;

    for(auto& p : participations){
        if(p.getMeetingId() == meetingId)
            count++;
    }

    return count;
}

bool SystemData::isConsistent()  {

    for(auto& m : meetings){
        Room* room = findRoomById(m.getRoomId());

        if(room == nullptr){
            cerr << "ERROR: Meeting references non-existing room\n";
            return false;
        }

        int participants = countParticipants(m.getIdentifier());

        if(participants > room->getCapacity()){
            cerr << "ERROR: Too many participants\n";
            return false;
        }
    }

    return true;
}


bool SystemData::writeStatusReport(const std::string& filename)  {
    REQUIRE(isValid(),"All data should be valid");
    std::ofstream file(filename);

    if(!file.is_open()){
        std::cout << "Error: cannot create output file.\n";
        return false;
    }

    file << "Past meetings:\n";
    isConsistent();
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
    ENSURE(isValid(),"All data should still be valid.");
    return true;
}

void SystemData::processMeetings() {
    unordered_set<string> occupied;

    REQUIRE(isValid(),"All data should be valid.");  //this one feels extra arbitrary
    for (auto it = meetings.begin(); it != meetings.end(); ){
        isConsistent();
        auto d = it->getDate();

        string dateStr =
            to_string(int(d.year())) + "-" +
            to_string(unsigned(d.month())) + "-" +
            to_string(unsigned(d.day()));
        string key = it->getRoomId() + "@" + dateStr;  //we built this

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
    assert(isValid());

}


