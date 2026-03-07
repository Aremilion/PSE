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

    void addRoom(const Room& r);
    void addMeeting(const Meeting& m);
    void addParticipation(const Participation& p , Meeting& m);
    void processMeetings();


    Room* findRoomById(const string& id);
    Meeting* findMeetingById(const string& id);

    int countParticipants(const string& meetingId)const;

    bool isConsistent();
    bool writeStatusReport(const std::string& filename) ;
    bool isValid();
    static string ymd_to_dmy(std::chrono::year_month_day date);

};

#endif