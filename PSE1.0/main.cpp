    //
// Created by jules on 5/03/2026.
//

#include "XMLReader.h"
#include <iostream>
#include "SystemData.h"
#include "Meeting.h"
#include "Building.h"
#include "Participation.h"


using namespace std::chrono;

int main(){

    SystemData system;
    XMLReader reader;

    if(reader.parseFile("../example.XML", system)){
        system.processMeetings();
        system.writeStatusReport("../statusreport.txt");
    }
    else{
        cout << "Parsing failed\n";
    }
    SystemData data;

    Campus GB ("GroenenBorger", "GB");
    Building Z ("Z-Blok", "Z", &GB);

    // Rooms
    data.addRoom(Room("Aula A", "R1", 2 , &Z, &GB));
    data.addRoom(Room("Aula B", "R2", 10, &Z,  &GB));

    // Datums (year_month_day)
    year_month_day d1{year{2026}, month{3}, day{2}};
    year_month_day d2{year{2026}, month{3}, day{3}};

    // Meetings

    // Meetings: ParticipationCount = 0, want addParticipation telt zelf op
    data.addMeeting(Meeting("Math",    "M1", "R1", d1 , 0, false , true ));  // externals=true zodat Carol mag deelnemen
    data.addMeeting(Meeting("Physics", "M2", "R2", d2 , 0, false , false));
    data.addMeeting(Meeting("CS",      "M3", "R1", d2 , 0, false , false));
    data.addMeeting(Meeting("AI",      "M4", "R2", d1 , 0, false , false));

    // Pointers ophalen NA addMeeting
    Meeting* m1Ptr = data.findMeetingById("M1");
    Meeting* m2Ptr = data.findMeetingById("M2");
    Meeting* m3Ptr = data.findMeetingById("M3");
    Meeting* m4Ptr = data.findMeetingById("M4");

    // Participations toevoegen
    data.addParticipation(Participation("M1", "Alice", false), *m1Ptr); // intern
    data.addParticipation(Participation("M1", "Bob",   false), *m1Ptr); // intern
    data.addParticipation(Participation("M1", "Carol", true ), *m1Ptr); // extern

    data.addParticipation(Participation("M2", "Dave",  false), *m2Ptr);
    data.addParticipation(Participation("M2", "Eve",   false), *m2Ptr);
    data.addParticipation(Participation("M2", "Frank", false), *m2Ptr);

    data.addParticipation(Participation("M3", "Gina",  false), *m3Ptr);
    data.addParticipation(Participation("M3", "Henk",  false), *m3Ptr);

    data.addParticipation(Participation("M4", "Ivo",   false), *m4Ptr);

    //cout << boolalpha << "isValid(): " << data.isValid() << "\n\n";

    cout << "Processing meetings:\n";
    data.processMeetings();
    data.writeCateringFile("Cateringcosts") ;

    return 0;
}
