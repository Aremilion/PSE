#include "XMLReader.h"
#include "Campus.h"
#include "Building.h"
#include "Renovation.h"
#include "Room.h"
#include "Catering.h"
#include "OutputManager.h"
#include <sstream>
#include <chrono>

using namespace std;

static string safeGetText(TiXmlElement* elem) {
    const char* text = elem ? elem->GetText() : nullptr;
    return text ? text : "";
}

std::chrono::year_month_day XMLReader::parseDate(const string& DateString) {
    int year, month, day;
    char dash;
    stringstream ss(DateString);
    ss >> year >> dash >> month >> dash >> day;
    return std::chrono::year{year} / month / day;
}

bool XMLReader::parseFile(const string& filename, SystemData& system) {
    auto& out = OutputManager::getInstance();

    out.print(OutputLevel::INFO, "Parsing file: " + filename);

    TiXmlDocument doc(filename.c_str());
    if (!doc.LoadFile()) {
        out.print(OutputLevel::ERROR, "Failed to load file.");
        return false;
    }

    TiXmlElement* root = doc.FirstChildElement("SYSTEM");
    if (!root) {
        out.print(OutputLevel::ERROR, "Missing SYSTEM root element.");
        return false;
    }

    parseCampuses(root, system);
    parseBuildings(root, system);
    parseRooms(root, system);
    parseRenovations(root, system);
    parseCatering(root, system);
    parseMeetingsAndParticipations(root, system);

    if (!system.isValid()) {
        out.print(OutputLevel::ERROR, "System consistency check failed.");
        return false;
    }

    return true;
}

void XMLReader::parseCampuses(TiXmlElement* root, SystemData& system) {
    auto& out = OutputManager::getInstance();

    for (auto* elem = root->FirstChildElement("CAMPUS"); elem; elem = elem->NextSiblingElement("CAMPUS")) {
        if (!elem->FirstChildElement("NAME") || !elem->FirstChildElement("IDENTIFIER")) {
            out.print(OutputLevel::ERROR, "CAMPUS missing NAME or IDENTIFIER — skipping.");
            continue;
        }

        string name = safeGetText(elem->FirstChildElement("NAME"));
        string id   = safeGetText(elem->FirstChildElement("IDENTIFIER"));

        Campus c(name, id);
        if (c.isValid()) system.addCampus(c);
        else out.print(OutputLevel::ERROR, "Invalid campus '" + id + "'.");
    }
}

void XMLReader::parseBuildings(TiXmlElement* root, SystemData& system) {
    auto& out = OutputManager::getInstance();

    for (auto* elem = root->FirstChildElement("BUILDING"); elem; elem = elem->NextSiblingElement("BUILDING")) {
        if (!elem->FirstChildElement("NAME") ||
            !elem->FirstChildElement("IDENTIFIER") ||
            !elem->FirstChildElement("CAMPUS")) {
            out.print(OutputLevel::ERROR, "BUILDING missing fields — skipping.");
            continue;
        }

        string name = safeGetText(elem->FirstChildElement("NAME"));
        string id   = safeGetText(elem->FirstChildElement("IDENTIFIER"));
        string cid  = safeGetText(elem->FirstChildElement("CAMPUS"));

        Campus* campus = system.findCampusById(cid);
        if (!campus) {
            out.print(OutputLevel::ERROR, "Unknown campus '" + cid + "'.");
            continue;
        }

        Building b(name, id, campus);
        if (b.isValid()) system.addBuilding(b);
        else out.print(OutputLevel::ERROR, "Invalid building '" + id + "'.");
    }
}

void XMLReader::parseRooms(TiXmlElement* root, SystemData& system) {
    auto& out = OutputManager::getInstance();

    for (auto* elem = root->FirstChildElement("ROOM"); elem; elem = elem->NextSiblingElement("ROOM")) {
        if (!elem->FirstChildElement("NAME") ||
            !elem->FirstChildElement("IDENTIFIER") ||
            !elem->FirstChildElement("CAPACITY") ||
            !elem->FirstChildElement("CAMPUS") ||
            !elem->FirstChildElement("BUILDING")) {
            out.print(OutputLevel::ERROR, "ROOM missing fields — skipping.");
            continue;
        }

        string name = safeGetText(elem->FirstChildElement("NAME"));
        string id   = safeGetText(elem->FirstChildElement("IDENTIFIER"));
        int cap     = atoi(safeGetText(elem->FirstChildElement("CAPACITY")).c_str());
        string cid  = safeGetText(elem->FirstChildElement("CAMPUS"));
        string bid  = safeGetText(elem->FirstChildElement("BUILDING"));

        Campus* campus = system.findCampusById(cid);
        Building* building = system.findBuildingById(bid);

        if (!campus || !building) {
            out.print(OutputLevel::ERROR, "Room references unknown campus/building.");
            continue;
        }

        Room r(name, id, cap, building, campus);
        if (r.isValid()) system.addRoom(r);
        else out.print(OutputLevel::ERROR, "Invalid room '" + id + "'.");
    }
}

void XMLReader::parseRenovations(TiXmlElement* root, SystemData& system) {
    auto& out = OutputManager::getInstance();

    for (auto* elem = root->FirstChildElement("RENOVATION"); elem; elem = elem->NextSiblingElement("RENOVATION")) {
        if (!elem->FirstChildElement("ROOM") ||
            !elem->FirstChildElement("START") ||
            !elem->FirstChildElement("END")) {
            out.print(OutputLevel::ERROR, "RENOVATION missing fields — skipping.");
            continue;
        }

        string roomId = safeGetText(elem->FirstChildElement("ROOM"));
        auto start = parseDate(safeGetText(elem->FirstChildElement("START")));
        auto end   = parseDate(safeGetText(elem->FirstChildElement("END")));

        if (end < start) {
            out.print(OutputLevel::ERROR, "Invalid renovation dates.");
            continue;
        }

        if (!system.findRoomById(roomId)) {
            out.print(OutputLevel::ERROR, "Unknown room in renovation.");
            continue;
        }

        system.addRenovation(Renovation(roomId, start, end));
    }
}

void XMLReader::parseMeetingsAndParticipations(TiXmlElement* root, SystemData& system) {
    auto& out = OutputManager::getInstance();

    for (auto* elem = root->FirstChildElement("MEETING"); elem; elem = elem->NextSiblingElement("MEETING")) {
        if (!elem->FirstChildElement("LABEL") ||
            !elem->FirstChildElement("IDENTIFIER") ||
            !elem->FirstChildElement("DATE")) continue;

        string label = safeGetText(elem->FirstChildElement("LABEL"));
        string id    = safeGetText(elem->FirstChildElement("IDENTIFIER"));
        string date  = safeGetText(elem->FirstChildElement("DATE"));

        bool isOnline = (safeGetText(elem->FirstChildElement("ONLINE")) == "true" ||
                         safeGetText(elem->FirstChildElement("ONLINE")) == "1");

        bool externals = (safeGetText(elem->FirstChildElement("EXTERNALS")) == "true" ||
                          safeGetText(elem->FirstChildElement("EXTERNALS")) == "1");

        string roomId = safeGetText(elem->FirstChildElement("ROOM"));

        Room* roomPtr = nullptr;

        if (!isOnline) {
            roomPtr = system.findRoomById(roomId);
            if (!roomPtr) {
                out.print(OutputLevel::ERROR, "Unknown room '" + roomId + "' for meeting " + id);
                continue;
            }
        }

        MeetingType type = isOnline ? MeetingType::Online :
                           externals ? MeetingType::PhysicalWithExternals :
                                       MeetingType::Physical;

        Meeting m(label, id, roomPtr, parseDate(date), type);

        if (m.isValid()) {
            system.addMeeting(m);
        } else {
            out.print(OutputLevel::ERROR, "Invalid meeting '" + id + "'.");
        }
    }

    for (auto* elem = root->FirstChildElement("PARTICIPATION"); elem; elem = elem->NextSiblingElement("PARTICIPATION")) {
        if (!elem->FirstChildElement("MEETING") || !elem->FirstChildElement("USER")) continue;

        string mid  = safeGetText(elem->FirstChildElement("MEETING"));
        string user = safeGetText(elem->FirstChildElement("USER"));

        bool extFlag = (safeGetText(elem->FirstChildElement("EXTERNAL")) == "true" ||
                        safeGetText(elem->FirstChildElement("EXTERNAL")) == "1");
        ParticipationType pType = extFlag ? ParticipationType::External : ParticipationType::Internal;

        Meeting* meeting = system.findMeetingById(mid);
        if (!meeting) continue;

        if (extFlag && !meeting->getAllowsExternals()) {
            out.print(OutputLevel::ERROR, "External not allowed for meeting '" + mid + "'.");
            continue;
        }

        Participation p(mid, user, pType);
        if (p.isValid()) system.addParticipation(p, *meeting);
    }
}

void XMLReader::parseCatering(TiXmlElement* root, SystemData& system) {
    auto& out = OutputManager::getInstance();

    for (auto* elem = root->FirstChildElement("CATERING"); elem; elem = elem->NextSiblingElement("CATERING")) {
        string campusId = safeGetText(elem->FirstChildElement("CAMPUS"));
        string co2Text  = safeGetText(elem->FirstChildElement("CO2"));

        if (campusId.empty() || co2Text.empty()) {
            out.print(OutputLevel::ERROR, "CATERING missing data.");
            continue;
        }

        int co2 = 0;
        try { co2 = stoi(co2Text); }
        catch (...) {
            out.print(OutputLevel::ERROR, "Invalid CO2 value.");
            continue;
        }

        Campus* campus = system.findCampusById(campusId);
        if (!campus) campus = system.findCampusByName(campusId);

        if (!campus) {
            out.print(OutputLevel::ERROR, "Unknown campus for catering.");
            continue;
        }

        Catering c(campus->getIdentifier(), co2);
        if (c.isValid()) system.addCatering(c, campus);
    }
}