#include "SystemData.h"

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

        int participants = countParticipants(m.getIdentifier());

        if(participants > room->getCapacity())
            return false;  //the amount of participants should not be bigger than the capacity
    }

    return true;
}