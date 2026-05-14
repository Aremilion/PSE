#include "XMLReader.h"
#include "SystemData.h"
#include "Meeting.h"
#include <iostream>

#include "HelperFunctie.h"
#include "OutputManager.h"
#include "WriteReport.h"

using namespace std;

void runXMLMode() {
    SystemData system;
    XMLReader reader;

    if (reader.parseFile("../example.XML", system)) {
        system.processMeetings();
        system.writeStatusReport("../releaseOutput/statusreport.txt");
        system.writeStatusReport("../releaseOutput/statusreport.html", OutputFormat::HTML);
        system.writeStatusReport("../releaseOutput/statusreport.json", OutputFormat::JSON);
        system.writeCateringFile("../releaseOutput/Cateringcosts.txt");
        system.writeCateringFile("../releaseOutput/Cateringcosts.html", OutputFormat::HTML);
        system.writeCateringFile("../releaseOutput/Cateringcosts.json", OutputFormat::JSON);
        system.writeCO2File("../releaseOutput/CO2rapport.txt");
        system.writeCO2File("../releaseOutput/CO2rapport.html", OutputFormat::HTML);
        system.writeCO2File("../releaseOutput/CO2rapport.json", OutputFormat::JSON);
        OutputManager::getInstance().print(OutputLevel::INFO, "Test completed");
    } else {
        cout << "Parsing failed\n";
    }
}

void runTestMode() {
    SystemData data;

    Campus GB("GroenenBorger", "GB");
    Building Z("Z-Blok", "Z", &GB);

    // Rooms
    data.addRoom(Room("Aula A", "R1", 5, &Z, &GB));  // ← capacity 5 (niet 2!)
    data.addRoom(Room("Aula B", "R2", 10, &Z, &GB));

    Room* r1 = data.findRoomById("R1");
    Room* r2 = data.findRoomById("R2");

    // DEBUG: Check room/campus
    cout << "R1 campus: " << (r1->getCampus() ? r1->getCampus()->getIdentifier() : "NULL") << "\n";

    // Catering per campus
    // Correct: Catering(campusId, co2)
    data.addCatering(Catering("GB", 250) , &GB);  // ← campusId is "GB", co2 is 250

    // DEBUG: Check if catering exists
    Catering* testCat = data.findCateringByCampus(GB);
    OutputManager::getInstance().print(OutputLevel::INFO,
        testCat ? "Catering found" : "Catering NOT found");

    using namespace std::chrono;
    year_month_day d1{year{2026}, month{3}, day{2}};
    year_month_day d2{year{2026}, month{3}, day{3}};

    // Rest van je testdata...
    data.addMeeting(Meeting("Math", "M1", r1, d1, MeetingType::PhysicalWithExternals));
    data.addMeeting(Meeting("Physics", "M2", r2, d2, MeetingType::Physical));
    data.addMeeting(Meeting("CS", "M3", r1, d2, MeetingType::Physical));
    data.addMeeting(Meeting("AI", "M4", r2, d1, MeetingType::Physical));

    Meeting* m1 = data.findMeetingById("M1");
    Meeting* m2 = data.findMeetingById("M2");
    Meeting* m3 = data.findMeetingById("M3");
    Meeting* m4 = data.findMeetingById("M4");

    m1->setCateringTrue();
    m2->setCateringTrue();

    data.addParticipation(Participation("M1", "Alice", ParticipationType::Internal), *m1);
    data.addParticipation(Participation("M1", "Bob", ParticipationType::Internal), *m1);
    data.addParticipation(Participation("M1", "Carol", ParticipationType::External), *m1);

    data.addParticipation(Participation("M2", "Dave", ParticipationType::Internal), *m2);
    data.addParticipation(Participation("M2", "Eve", ParticipationType::Internal), *m2);

    data.addParticipation(Participation("M3", "Gina", ParticipationType::Internal), *m3);
    data.addParticipation(Participation("M4", "Ivo", ParticipationType::Internal), *m4);

    OutputManager::getInstance().setDestination(OutputDestination::BOTH, "output.log");

    data.processMeetings();

    data.writeCateringFile("../releaseOutput/Cateringcosts.txt");
    data.writeCO2File("../releaseOutput/CO2rapport.txt");
    OutputManager::getInstance().print(OutputLevel::INFO, "Test completed");
}
int main() {

    std::cout << "MAIN START\n";
    int mode;
    cout << "Choose mode (1 = XML, 2 = test): ";
    cin >> mode;

    if (mode == 1) runXMLMode();
    else runTestMode();

    return 0;
}