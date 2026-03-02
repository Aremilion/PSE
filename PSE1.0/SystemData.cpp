#include "SystemData.h"
#include <iostream>
#include <fstream>
#include <unordered_set>
using namespace std;

void SystemData::addRoom(Room r){
    rooms.push_back(r);
}

void SystemData::addMeeting(Meeting m){
    meetings.push_back(m);
}

void SystemData::addParticipation(Participation p){
    participations.push_back(p);
}

Room* SystemData::findRoomById(string id){
    for(auto& r : rooms){  //iterate the rooms
        if(r.getIdentifier() == id) //correct room
            return &r;
    }
    return nullptr;  //there is no correct room in the vector
}

Meeting* SystemData::findMeetingById(string id){
    for(auto& m : meetings){
        if(m.getIdentifier() == id)
            return &m;
    }
    return nullptr;
}

int SystemData::countParticipants(string meetingId){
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
                 << "'. Meeting '" << it->getIdentifier()
                 << "' cancelled.\n";

            it = meetings.erase(it);
        }
        else {
            occupied.insert(key);

            cout << "Meeting '" << dateStr
                 << "' (" << it->getIdentifier()
                 << ") took place in room '" << dateStr
                 << "' on '" << dateStr
                 << "'.\n";

            ++it;
        }
    }
}


