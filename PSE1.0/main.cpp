//
// Created by jules on 5/03/2026.
//

#include "XMLReader.h"
#include <iostream>
#include "SystemData.h"
#include "Meeting.h"


using namespace std::chrono;

int main(){

    SystemData system;
    XMLReader reader;

    if(reader.parseFile("../example.XML", system)){
        system.writeStatusReport("../statusreport.txt");
    }
    else{
        cout << "Parsing failed\n";
    }
    SystemData data;

    // Rooms
    data.addRoom(Room("Aula A", "R1", 2));
    data.addRoom(Room("Aula B", "R2", 10));

    // Datums (year_month_day)
    year_month_day d1{year{2026}, month{3}, day{2}};
    year_month_day d2{year{2026}, month{3}, day{3}};

    // Meetings

    data.addMeeting(Meeting("Math",    "M1", "R1", d1));
    data.addMeeting(Meeting("Physics", "M2", "R1", d1)); // conflict: zelfde room + zelfde date
    data.addMeeting(Meeting("CS",      "M3", "R1", d2)); // ok: andere date
    data.addMeeting(Meeting("AI",      "M4", "R2", d1));// ok: andere room

    // Participations (pas dit aan aan jouw Participation-constructor!)
    // Voorbeeld als je Participation(participantId, meetingId) hebt:Meeting* me1 = find
    data.addParticipation(Participation("P1", "M1"), Meeting("Math",   "M1", "R1", d1));
    data.addParticipation(Participation("P2", "M1"), Meeting("Math",    "M1", "R1", d1));
    data.addParticipation(Participation("P3", "M1"), Meeting("Math",    "M1", "R1", d1));
    // M1 heeft 3 deelnemers, R1 capacity = 2 => inconsistent

    cout << boolalpha << "isConsistent(): " << data.isConsistent() << "\n\n";

    cout << "Processing meetings:\n";
    data.processMeetings();

    return 0;
}
