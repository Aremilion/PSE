    //
// Created by jules on 5/03/2026.
//

#include "XMLReader.h"
#include <iostream>
#include "SystemData.h"
#include "Meeting.h"
#include "Building.h"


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

    Campus GB ("GroenenBorger", "GB");
    Building Z ("Z-Blok", "Z", &GB);

    // Rooms
    data.addRoom(Room("Aula A", "R1", 2 , &Z, &GB));
    data.addRoom(Room("Aula B", "R2", 10, &Z,  &GB));

    // Datums (year_month_day)
    year_month_day d1{year{2026}, month{3}, day{2}};
    year_month_day d2{year{2026}, month{3}, day{3}};

    // Meetings

    data.addMeeting(Meeting("Math",    "M1", "R1", d1 , 3, false , false));
    data.addMeeting(Meeting("Physics", "M2", "R2", d2 , 3, false , false)); // conflict: zelfde room + zelfde date
    data.addMeeting(Meeting("CS",      "M3", "R1", d2 , 2, false , false)); // ok: andere date
    data.addMeeting(Meeting("AI",      "M4", "R2", d1 , 50, false , false));// ok: andere room


    //cout << boolalpha << "isValid(): " << data.isValid() << "\n\n";

    cout << "Processing meetings:\n";
    data.processMeetings();
    data.writeCateringFile("Cateringcosts") ;

    return 0;
}
