#ifndef SYSTEMDATA_H
#define SYSTEMDATA_H

#include <vector>
#include <string>
#include "Room.h"
#include "Meeting.h"
#include "Participation.h"

using namespace std;

class Meeting;
class Room;
class Participation;

class SystemData {

private:
    vector<Room> rooms;
    vector<Meeting> meetings;
    vector<Participation> participations;


public:

    void addRoom(Room r);
    void addMeeting(Meeting m);
    void addParticipation(Participation p);
    void processMeetings();


    Room* findRoomById(string id);
    Meeting* findMeetingById(string id);

    int countParticipants(string meetingId);

    bool isConsistent();
    bool writeStatusReport(const std::string& filename) ;

};

#endif