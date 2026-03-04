#include "SystemData.h"
#include <iostream>
#include <fstream>
#include <unordered_set>
#include <cassert>
using namespace std;


bool SystemData::isValid() const {

    //check vr room
    for(const auto& r : rooms){
        assert(r.isValid());
        assert(!r.getIdentifier().empty());
    }

    //vr meetings
    for(const auto& m : meetings){
        assert(m.isValid());
        assert(!m.getIdentifier().empty());
        assert(!m.getRoomId().empty());

                     //vr type                        //vr room te vinden
        Room* room = const_cast<SystemData*>(this)->findRoomById(m.getRoomId());
        assert(room != nullptr);

        int participants = 0;
        for(const auto& p : participations){
            if(p.getMeetingId() == m.getIdentifier())
                participants++;
        }

        assert(room->getCapacity() >= participants);
    }


    for(const auto& p : participations){
        assert(p.isValid());

        Meeting* meeting =
            const_cast<SystemData*>(this)->findMeetingById(p.getMeetingId());

        assert(meeting != nullptr);
    }

    return true;
}

void SystemData::addRoom(const Room& r){
    assert(isValid());
    assert(r.isValid());
    rooms.push_back(r);
}

void SystemData::addMeeting(const Meeting& m) {
    assert(isValid());
    assert(m.isValid());
    meetings.push_back(m);
}

void SystemData::addParticipation(const Participation& p){
    assert(isValid());
    assert(p.isValid());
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

bool SystemData::isConsistent(){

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
    assert(isValid());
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

    assert(isValid());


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
    assert(isValid());

}


