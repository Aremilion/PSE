#include "XMLReader.h"
#include "Campus.h"
#include "Building.h"
#include "Renovation.h"
#include "Room.h"
#include "Catering.h"
#include <iostream>
#include <sstream>
#include <chrono>
#include <map>
#include "Helperfunctie.h"
using namespace std;

static string safeGetText(TiXmlElement* elem) {
    const char* text = elem->GetText();
    return text ? text : "";
}

void XMLReader::parseRenovations(TiXmlElement* root, SystemData& system) {
    for (TiXmlElement* renElem = root->FirstChildElement("RENOVATION");
         renElem;
         renElem = renElem->NextSiblingElement("RENOVATION"))
    {
        if (!renElem->FirstChildElement("ROOM")  ||
            !renElem->FirstChildElement("START") ||
            !renElem->FirstChildElement("END"))
        {
            err.reportmissing(roomid);
            cout << "Error: RENOVATION element is missing ROOM, START, or END — skipping.\n";
            continue;
        }

        string roomId = safeGetText(renElem->FirstChildElement("ROOM"));
        string start  = safeGetText(renElem->FirstChildElement("START"));
        string end    = safeGetText(renElem->FirstChildElement("END"));

        Room* room = system.findRoomById(roomId);
        if (!room) {
            cout << "Error: renovation references unknown room '"
                 << roomId << "' — skipping.\n";
            continue;
        }

        auto startDate = parseDate(start);
        auto endDate   = parseDate(end);

        // Validate BEFORE constructing — constructor will die if end < start
        if (endDate < startDate) {
            cout << "Error: renovation for room '" << roomId
                 << "' has end date before start date — skipping.\n";
            continue;
        }

        Renovation r(roomId, startDate, endDate);
        system.addRenovation(r);
    }
}

std::chrono::year_month_day XMLReader::parseDate(const string& DateString) {
    int year, month, day;
    char dash;
    std::stringstream ss(DateString);
    ss >> year >> dash >> month >> dash >> day;

    return std::chrono::year{year} / month / day;
}

bool XMLReader::parseFile(const string& filename, SystemData& system) {
    std::cout << filename << std::endl;
    TiXmlDocument doc(filename.c_str());
    if (!doc.LoadFile()) {
        return false;
    }

    TiXmlElement* root = doc.FirstChildElement("SYSTEM");
    if (!root) {
        return false;
    }

    // Extension: parse campuses and buildings BEFORE rooms (as per use-case extension)
    parseCampuses(root, system);
    parseBuildings(root, system);
    parseRooms(root, system);
    parseRenovations(root ,system ) ;
    parseCatering(root, system);
    parseMeetingsAndParticipations(root, system);

    if (!system.isValid()) {
        cout << "Error: system consistency check failed.\n";
        return false;
    }

    return true;
}


// C. FOR EACH CAMPUS element
void XMLReader::parseCampuses(TiXmlElement* root, SystemData& system) {
    for (TiXmlElement* campusElem = root->FirstChildElement("CAMPUS");
         campusElem;
         campusElem = campusElem->NextSiblingElement("CAMPUS"))
    {
        // Step 1: Read information about the campus
        if (!campusElem->FirstChildElement("NAME") || !campusElem->FirstChildElement("IDENTIFIER")) {
            cout << "Error: CAMPUS element is missing NAME or IDENTIFIER — skipping.\n";
            continue;
        }

        string name = safeGetText(campusElem->FirstChildElement("NAME"));
        string id   = safeGetText(campusElem->FirstChildElement("IDENTIFIER"));

        Campus campus(name, id);

        // Step 2 & 3: Check validity; add or print error
        if (campus.isValid()) {
            system.addCampus(campus);
        } else {
            cout << "Error: invalid campus data (name='" << name
                 << "', id='" << id << "') — skipping.\n";
        }
    }
}

void XMLReader::parseBuildings(TiXmlElement* root, SystemData& system) {
    for (TiXmlElement* buildingElem = root->FirstChildElement("BUILDING");
         buildingElem;
         buildingElem = buildingElem->NextSiblingElement("BUILDING"))
    {
        if (!buildingElem->FirstChildElement("NAME")       ||
            !buildingElem->FirstChildElement("IDENTIFIER") ||
            !buildingElem->FirstChildElement("CAMPUS"))
        {
            cout << "Error: BUILDING element is missing NAME, IDENTIFIER, or CAMPUS — skipping.\n";
            continue;
        }

        string name     = safeGetText(buildingElem->FirstChildElement("NAME"));
        string id       = safeGetText(buildingElem->FirstChildElement("IDENTIFIER"));
        string campusId = safeGetText(buildingElem->FirstChildElement("CAMPUS"));

        // Look up the Campus object by its identifier
        Campus* campus = system.findCampusById(campusId);
        if (!campus) {
            cout << "Error: building '" << name << "' references unknown campus '"
                 << campusId << "' — skipping.\n";
            continue;
        }

        Building building(name, id, campus);

        if (building.isValid()) {
            system.addBuilding(building);
        } else {
            cout << "Error: invalid building data (name='" << name
                 << "', id='" << id << "') — skipping.\n";
        }
    }
}

void XMLReader::parseRooms(TiXmlElement* root, SystemData& system) {
    for (TiXmlElement* roomElem = root->FirstChildElement("ROOM");
         roomElem;
         roomElem = roomElem->NextSiblingElement("ROOM"))
    {
        if (!roomElem->FirstChildElement("NAME")       ||
            !roomElem->FirstChildElement("IDENTIFIER") ||
            !roomElem->FirstChildElement("CAPACITY")   ||
            !roomElem->FirstChildElement("CAMPUS")     ||
            !roomElem->FirstChildElement("BUILDING"))
        {
            cout << "Error: ROOM element is missing required fields — skipping.\n";
            continue;
        }

        string name       = safeGetText(roomElem->FirstChildElement("NAME"));
        string id         = safeGetText(roomElem->FirstChildElement("IDENTIFIER"));
        int    cap        = atoi(safeGetText(roomElem->FirstChildElement("CAPACITY")).c_str());
        string campusId   = safeGetText(roomElem->FirstChildElement("CAMPUS"));
        string buildingId = safeGetText(roomElem->FirstChildElement("BUILDING"));

        Campus* campus = system.findCampusById(campusId);
        if (!campus) {
            cout << "Error: room '" << name << "' references unknown campus '"
                 << campusId << "' — skipping.\n";
            continue;
        }

        Building* building = system.findBuildingById(buildingId);
        if (!building) {
            cout << "Error: room '" << name << "' references unknown building '"
                 << buildingId << "' — skipping.\n";
            continue;
        }

        Room r(name, id, cap, building, campus);

        if (r.isValid()) {
            system.addRoom(r);
        } else {
            cout << "Error: invalid room data (name='" << name
                 << "', id='" << id << "') — skipping.\n";
        }
    }
}

void XMLReader::parseMeetingsAndParticipations(TiXmlElement* root, SystemData& system) {
    std::map<std::string, std::size_t> meetingMap;

    for (TiXmlElement* mElem = root->FirstChildElement("MEETING");
         mElem;
         mElem = mElem->NextSiblingElement("MEETING"))
    {
        if (!mElem->FirstChildElement("LABEL")      ||
            !mElem->FirstChildElement("IDENTIFIER") ||
            !mElem->FirstChildElement("DATE"))
            continue;

        // Online bepalen vooraleer we ROOM afdwingen: enkel fysieke meetings hebben een room.
        TiXmlElement* onlineElem = mElem->FirstChildElement("ONLINE");
        string online = onlineElem ? safeGetText(onlineElem) : "";
        bool isOnline = (online == "true" || online == "1");

        TiXmlElement* roomElem = mElem->FirstChildElement("ROOM");
        if (!isOnline && !roomElem) {
            cout << "Error: non-online MEETING is missing ROOM — skipping.\n";
            continue;
        }

        string label = safeGetText(mElem->FirstChildElement("LABEL"));
        string id    = safeGetText(mElem->FirstChildElement("IDENTIFIER"));
        string room  = roomElem ? safeGetText(roomElem) : "";
        string date  = safeGetText(mElem->FirstChildElement("DATE"));



        bool externalsAllowed = false;
        TiXmlElement* extElem = mElem->FirstChildElement("EXTERNALS");
        if (extElem) {
            string val = safeGetText(extElem);
            externalsAllowed = (val == "true" || val == "1");
        }

        auto parsedDate = parseDate(date);
        Meeting mt(label, id, room, parsedDate, 0, externalsAllowed , isOnline);

        if (mt.isValid()) {
            system.addMeeting(mt);
            meetingMap[id] = system.getMeetings().size() - 1;
        }
    }

    for (TiXmlElement* pElem = root->FirstChildElement("PARTICIPATION");
         pElem;
         pElem = pElem->NextSiblingElement("PARTICIPATION"))
    {
        if (!pElem->FirstChildElement("MEETING") || !pElem->FirstChildElement("USER"))
            continue;

        string meetingId = safeGetText(pElem->FirstChildElement("MEETING"));
        string user      = safeGetText(pElem->FirstChildElement("USER"));

        bool isExternal = false;
        TiXmlElement* extElem = pElem->FirstChildElement("EXTERNAL");
        if (extElem) {
            string val = safeGetText(extElem);
            isExternal = (val == "true" || val == "1");
        }

        auto it = meetingMap.find(meetingId);
        if (it == meetingMap.end()) continue;                 // meeting niet gevonden → overslaan

        Meeting& meeting = system.getMeetings()[it->second];  // veilig: index blijft geldig

        // UC 3.7: externe user weigeren als meeting het niet toelaat
        if (isExternal && !meeting.getAllowsExternals()) {
            cout << "Error: external user '" << user
                 << "' cannot join meeting '" << meetingId
                 << "' — externals not allowed.\n";
            continue;
        }

        Participation p(meetingId, user, isExternal);
        if (p.isValid()) {
            system.addParticipation(p, meeting);
        }
    }
}

void XMLReader::parseCatering(TiXmlElement* root, SystemData& system) {

    for (TiXmlElement* cElem = root->FirstChildElement("CATERING");
         cElem;
         cElem = cElem->NextSiblingElement("CATERING"))
    {
        // Required fields
        TiXmlElement* campusElem = cElem->FirstChildElement("CAMPUS");
        TiXmlElement* co2Elem    = cElem->FirstChildElement("CO2");

        if (!campusElem || !co2Elem) {
            std::cout << "Error: CATERING element is missing CAMPUS or CO2 — skipping.\n";
            continue;
        }

        std::string campusId = safeGetText(campusElem);
        std::string co2Text  = safeGetText(co2Elem);

        // Convert CO2 to integer (default 0 if invalid)
        int co2Value = 0;
        try {
            co2Value = std::stoi(co2Text);
        } catch (...) {
            std::cout << "Error: invalid CO2 value '" << co2Text
                      << "' for catering entry.\n";
            continue;
        }

        // Check if campus exists — probeer eerst op identifier (vb. "GB"),
        // daarna als fallback op naam (vb. "GroenenBorger").
        Campus* campusPtr = system.findCampusById(campusId);
        if (!campusPtr) {
            campusPtr = system.findCampusByName(campusId);
        }
        if (!campusPtr) {
            std::cout << "Error: catering refers to unknown campus '"
                      << campusId << "'.\n";
            continue;
        }

        Catering cat(campusPtr->getIdentifier(), co2Value);

        if (cat.isValid()) {
            system.addCatering(cat, campusPtr);
        } else {
            std::cout << "Error: invalid catering data (campus='" << campusId
                      << "', co2=" << co2Value << ") — skipping.\n";
        }
    }
}


