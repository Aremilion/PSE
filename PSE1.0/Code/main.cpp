#include "XMLReader.h"
#include "SystemData.h"
#include "Meeting.h"
#include "PhysicalMeeting.h"
#include "PhysicalMeetingWithExternals.h"
#include <iostream>
#include <memory>

#include "HelperFunctie.h"
#include "CategorizedOutputWriter.h"
#include "TxtOutputWriter.h"
#include "HtmlOutputWriter.h"
#include "JsonOutputWriter.h"
#include "OutputPaths.h"
#include "OutputManager.h"
#include "CategorizedBothOutputDestination.h"
#include "CategorizedMessageLogger.h"

/*
 * TODO :
 *      in main ;
 *          systemdata must be passed through own constructor before runXMLMode
 *      in tests:
 *          files need be made during tests as well as during release
 *              - so you can have different files for test as for release
 *          inputifle error messages need to be further differentiated, not just skiped and deemed invalid
 *          old tests, where functions are tested rather than output, when output should be tested need to be deleted.
 *          check for 2 functions, filecompare(Helperfunctie) and other function(inside test class) seem to be doing the same, one is also not called upon
 *     everywhere:
 *          Isvalid needs to be called again in EVERY function, make error message as specific as possible(since deeming them invalid might be a struggle when debugging)
 *          systemdata might need some commentary, especially in the process/processmeetings functions bcs of deeply rooted logic
 *          Check pre and post condition, some functions are lacking, IsValid doesnt have precondtions, since they are checked inside of IsValid
 *          
 */






using namespace std;

void runXMLMode() {
    SystemData system;
    XMLReader reader;

    if (reader.parseFile("../example.XML", system)) {
        CategorizedOutputWriter consoleOut(OutputPaths::LATEST_MESSAGES_DIR, "meetings", true);
        system.processMeetings(&consoleOut);

        {
            TxtOutputWriter  w(OutputPaths::RELEASE_OUTPUT_DIR + "statusreport.txt");
            system.writeStatusReport(&w);
        }
        {
            HtmlOutputWriter w(OutputPaths::RELEASE_OUTPUT_DIR + "statusreport.html");
            system.writeStatusReport(&w);
        }
        {
            JsonOutputWriter w(OutputPaths::RELEASE_OUTPUT_DIR + "statusreport.json");
            system.writeStatusReport(&w);
        }
        {
            TxtOutputWriter  w(OutputPaths::RELEASE_OUTPUT_DIR + "Cateringcosts.txt");
            system.writeCateringFile(&w);
        }
        {
            HtmlOutputWriter w(OutputPaths::RELEASE_OUTPUT_DIR + "Cateringcosts.html");
            system.writeCateringFile(&w);
        }
        {
            JsonOutputWriter w(OutputPaths::RELEASE_OUTPUT_DIR + "Cateringcosts.json");
            system.writeCateringFile(&w);
        }
        {
            TxtOutputWriter  w(OutputPaths::RELEASE_OUTPUT_DIR + "CO2rapport.txt");
            system.writeCO2File(&w);
        }
        {
            HtmlOutputWriter w(OutputPaths::RELEASE_OUTPUT_DIR + "CO2rapport.html");
            system.writeCO2File(&w);
        }
        {
            JsonOutputWriter w(OutputPaths::RELEASE_OUTPUT_DIR + "CO2rapport.json");
            system.writeCO2File(&w);
        }

        consoleOut.print(OutputLevel::INFO, "Test completed");
    } else {
        cout << "Parsing failed\n";
    }
}

void runTestMode() {
    SystemData data;

    Campus GB("GroenenBorger", "GB");
    Building Z("Z-Blok", "Z", &GB);

    data.addRoom(Room("Aula A", "R1", 5, &Z, &GB));
    data.addRoom(Room("Aula B", "R2", 10, &Z, &GB));

    Room* r1 = data.findRoomById("R1");
    Room* r2 = data.findRoomById("R2");

    cout << "R1 campus: " << (r1->getCampus() ? r1->getCampus()->getIdentifier() : "NULL") << "\n";

    data.addCatering(Catering("GB", 250), &GB);

    CategorizedOutputWriter consoleOut(OutputPaths::LATEST_MESSAGES_DIR, "meetings", true);
    Catering* testCat = data.findCateringByCampus(GB);
    consoleOut.print(OutputLevel::INFO, testCat ? "Catering found" : "Catering NOT found");

    using namespace std::chrono;
    year_month_day d1{year{2026}, month{3}, day{2}};
    year_month_day d2{year{2026}, month{3}, day{3}};

    data.addMeeting(std::make_unique<PhysicalMeetingWithExternals>("Math",    "M1", r1, d1));
    data.addMeeting(std::make_unique<PhysicalMeeting>("Physics", "M2", r2, d2));
    data.addMeeting(std::make_unique<PhysicalMeeting>("CS",      "M3", r1, d2));
    data.addMeeting(std::make_unique<PhysicalMeeting>("AI",      "M4", r2, d1));

    Meeting* m1 = data.findMeetingById("M1");
    Meeting* m2 = data.findMeetingById("M2");
    Meeting* m3 = data.findMeetingById("M3");
    Meeting* m4 = data.findMeetingById("M4");

    m1->setCateringTrue();
    m2->setCateringTrue();

    data.addParticipation(Participation("M1", "Alice", ParticipationType::Internal), *m1);
    data.addParticipation(Participation("M1", "Bob",   ParticipationType::Internal), *m1);
    data.addParticipation(Participation("M1", "Carol", ParticipationType::External), *m1);

    data.addParticipation(Participation("M2", "Dave", ParticipationType::Internal), *m2);
    data.addParticipation(Participation("M2", "Eve",  ParticipationType::Internal), *m2);

    data.addParticipation(Participation("M3", "Gina", ParticipationType::Internal), *m3);
    data.addParticipation(Participation("M4", "Ivo",  ParticipationType::Internal), *m4);

    data.processMeetings(&consoleOut);

    {
        TxtOutputWriter w(OutputPaths::RELEASE_OUTPUT_DIR + "Cateringcosts.txt");
        data.writeCateringFile(&w);
    }
    {
        TxtOutputWriter w(OutputPaths::RELEASE_OUTPUT_DIR + "CO2rapport.txt");
        data.writeCO2File(&w);
    }

    consoleOut.print(OutputLevel::INFO, "Test completed");
}

int main() {
    // Eén keer per run leegmaken: enkel de berichten van deze (laatste) run blijven over.
    CategorizedMessageLogger::resetFiles(OutputPaths::LATEST_MESSAGES_DIR, "xmlreader");
    CategorizedMessageLogger::resetFiles(OutputPaths::LATEST_MESSAGES_DIR, "meetings");

    // XMLReader-meldingen (via OutputManager) blijven ook gewoon op de console
    // verschijnen, maar komen daarnaast ook terecht in latest-messages/xmlreader_*.txt.
    OutputManager::getInstance().setDestination(
        std::make_unique<CategorizedBothOutputDestination>(OutputPaths::LATEST_MESSAGES_DIR, "xmlreader"));

    std::cout << "MAIN START\n";
    int mode;
    cout << "Choose mode (1 = XML, 2 = test): ";
    cin >> mode;

    if (mode == 1) runXMLMode();
    else runTestMode();

    return 0;
}
