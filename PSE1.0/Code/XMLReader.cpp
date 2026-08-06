#include "XMLReader.h"
#include "Campus.h"
#include "Building.h"
#include "Renovation.h"
#include "Room.h"
#include "Catering.h"
#include "OutputManager.h"
#include "HelperFunctie.h"
#include "DesignByContract.h"
#include <sstream>
#include <chrono>

using namespace std;

// No REQUIRE/ENSURE contracts in this file by design (except the one caller-object check in
// parseFile below): it parses untrusted external XML, and malformed input must be rejected
// gracefully (see XMLReader.h for the full rationale), not turned into a program abort.

static string safeGetText(TiXmlElement* elem) {
    const char* text = elem ? elem->GetText() : nullptr;
    return text ? text : "";
}

std::chrono::year_month_day XMLReader::parseDate(const string& DateString) {
    int year = 0, month = 0, day = 0;
    char dash = '-';
    stringstream ss(DateString);
    ss >> year >> dash >> month >> dash >> day;
    return std::chrono::year{year} / month / day;
}

bool XMLReader::parseFile(const string& filename, SystemData& system) {
    // The one precondition this file does enforce: it's about the caller-controlled
    // destination object, not about untrusted file content (see the design note above),
    // so a REQUIRE here is legitimate and safe.
    REQUIRE(system.properlyConstructed(), "XMLReader::parseFile requires a properly constructed SystemData object");

    auto& out = OutputManager::getInstance();

    out.print(OutputLevel::INFO, "Parsing file: " + filename);

    TiXmlDocument doc(filename.c_str());
    if (!doc.LoadFile()) {
        out.print(OutputLevel::ERROR, "Failed to load file '" + filename + "': " + doc.ErrorDesc());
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
    bool meetingsAndParticipationsValid = parseMeetingsAndParticipations(root, system);

    if (!meetingsAndParticipationsValid) {
        out.print(OutputLevel::ERROR, "System consistency check failed: one or more meetings/participations were rejected (duplicate room booking or duplicate participant) — see earlier messages for detail.");
        return false;
    }

    if (!system.isValid()) {
        out.print(OutputLevel::ERROR, "System consistency check failed: final validation of meetings/rooms/capacity failed — see earlier messages for detail.");
        return false;
    }

    return true;
}

void XMLReader::parseCampuses(TiXmlElement* root, SystemData& system) {
    auto& out = OutputManager::getInstance();

    for (auto* elem = root->FirstChildElement("CAMPUS"); elem; elem = elem->NextSiblingElement("CAMPUS")) {
        if (!elem->FirstChildElement("IDENTIFIER")) {
            out.print(OutputLevel::ERROR, "CAMPUS missing IDENTIFIER — skipping.");
            continue;
        }

        string id = safeGetText(elem->FirstChildElement("IDENTIFIER"));

        if (!elem->FirstChildElement("NAME")) {
            out.print(OutputLevel::ERROR, "CAMPUS '" + id + "' missing NAME — skipping.");
            continue;
        }

        string name = safeGetText(elem->FirstChildElement("NAME"));

        Campus c(name, id);
        if (c.isValid()) system.addCampus(c);
        else out.print(OutputLevel::ERROR, "Invalid campus '" + id + "': NAME and IDENTIFIER must both be non-empty and not whitespace-only — skipping.");
    }
}

void XMLReader::parseBuildings(TiXmlElement* root, SystemData& system) {
    auto& out = OutputManager::getInstance();

    for (auto* elem = root->FirstChildElement("BUILDING"); elem; elem = elem->NextSiblingElement("BUILDING")) {
        if (!elem->FirstChildElement("IDENTIFIER")) {
            out.print(OutputLevel::ERROR, "BUILDING missing IDENTIFIER — skipping.");
            continue;
        }

        string id = safeGetText(elem->FirstChildElement("IDENTIFIER"));

        if (!elem->FirstChildElement("NAME")) {
            out.print(OutputLevel::ERROR, "BUILDING '" + id + "' missing NAME — skipping.");
            continue;
        }

        if (!elem->FirstChildElement("CAMPUS")) {
            out.print(OutputLevel::ERROR, "BUILDING '" + id + "' missing CAMPUS — skipping.");
            continue;
        }

        string name = safeGetText(elem->FirstChildElement("NAME"));
        string cid  = safeGetText(elem->FirstChildElement("CAMPUS"));

        Campus* campus = system.findCampusById(cid);
        if (!campus) {
            out.print(OutputLevel::ERROR, "Unknown campus '" + cid + "'.");
            continue;
        }

        Building b(name, id, campus);
        if (b.isValid()) system.addBuilding(b);
        else out.print(OutputLevel::ERROR, "Invalid building '" + id + "': NAME and IDENTIFIER must both be non-empty/non-whitespace and CAMPUS must be set — skipping.");
    }
}

void XMLReader::parseRooms(TiXmlElement* root, SystemData& system) {
    auto& out = OutputManager::getInstance();

    for (auto* elem = root->FirstChildElement("ROOM"); elem; elem = elem->NextSiblingElement("ROOM")) {
        if (!elem->FirstChildElement("IDENTIFIER")) {
            out.print(OutputLevel::ERROR, "ROOM missing IDENTIFIER — skipping.");
            continue;
        }

        string id = safeGetText(elem->FirstChildElement("IDENTIFIER"));

        if (!elem->FirstChildElement("NAME")) {
            out.print(OutputLevel::ERROR, "ROOM '" + id + "' missing NAME — skipping.");
            continue;
        }

        if (!elem->FirstChildElement("CAPACITY")) {
            out.print(OutputLevel::ERROR, "ROOM '" + id + "' missing CAPACITY — skipping.");
            continue;
        }

        if (!elem->FirstChildElement("CAMPUS")) {
            out.print(OutputLevel::ERROR, "ROOM '" + id + "' missing CAMPUS — skipping.");
            continue;
        }

        if (!elem->FirstChildElement("BUILDING")) {
            out.print(OutputLevel::ERROR, "ROOM '" + id + "' missing BUILDING — skipping.");
            continue;
        }

        string name = safeGetText(elem->FirstChildElement("NAME"));
        int cap     = atoi(safeGetText(elem->FirstChildElement("CAPACITY")).c_str());
        string cid  = safeGetText(elem->FirstChildElement("CAMPUS"));
        string bid  = safeGetText(elem->FirstChildElement("BUILDING"));

        Campus* campus = system.findCampusById(cid);
        Building* building = system.findBuildingById(bid);

        if (!campus) {
            out.print(OutputLevel::ERROR, "ROOM '" + id + "' references unknown campus '" + cid + "' — skipping.");
            continue;
        }

        if (!building) {
            out.print(OutputLevel::ERROR, "ROOM '" + id + "' references unknown building '" + bid + "' — skipping.");
            continue;
        }

        Room r(name, id, cap, building, campus);
        if (r.isValid()) system.addRoom(r);
        else out.print(OutputLevel::ERROR, "Invalid room '" + id + "': NAME/IDENTIFIER must be non-empty/non-whitespace, CAPACITY must be >= 0, and CAMPUS/BUILDING must be set — skipping.");
    }
}

void XMLReader::parseRenovations(TiXmlElement* root, SystemData& system) {
    auto& out = OutputManager::getInstance();

    for (auto* elem = root->FirstChildElement("RENOVATION"); elem; elem = elem->NextSiblingElement("RENOVATION")) {
        if (!elem->FirstChildElement("ROOM")) {
            out.print(OutputLevel::ERROR, "RENOVATION missing ROOM — skipping.");
            continue;
        }

        string roomId = safeGetText(elem->FirstChildElement("ROOM"));

        if (!elem->FirstChildElement("START")) {
            out.print(OutputLevel::ERROR, "RENOVATION for room '" + roomId + "' missing START date — skipping.");
            continue;
        }

        if (!elem->FirstChildElement("END")) {
            out.print(OutputLevel::ERROR, "RENOVATION for room '" + roomId + "' missing END date — skipping.");
            continue;
        }

        string startStr = safeGetText(elem->FirstChildElement("START"));
        string endStr   = safeGetText(elem->FirstChildElement("END"));
        auto start = parseDate(startStr);
        auto end   = parseDate(endStr);

        if (end < start) {
            out.print(OutputLevel::ERROR, "RENOVATION for room '" + roomId + "' has END ('" + endStr + "') before START ('" + startStr + "') — skipping.");
            continue;
        }

        if (!system.findRoomById(roomId)) {
            out.print(OutputLevel::ERROR, "RENOVATION references unknown room '" + roomId + "' — skipping.");
            continue;
        }

        system.addRenovation(Renovation(roomId, start, end));
    }
}

bool XMLReader::parseMeetingsAndParticipations(TiXmlElement* root, SystemData& system) {
    auto& out = OutputManager::getInstance();
    bool allParticipationsValid = true;
    bool allMeetingsValid = true;

    for (auto* elem = root->FirstChildElement("MEETING"); elem; elem = elem->NextSiblingElement("MEETING")) {
        if (!elem->FirstChildElement("IDENTIFIER")) {
            out.print(OutputLevel::ERROR, "MEETING missing IDENTIFIER — skipping.");
            continue;
        }

        string id = safeGetText(elem->FirstChildElement("IDENTIFIER"));

        if (!elem->FirstChildElement("LABEL")) {
            out.print(OutputLevel::ERROR, "MEETING '" + id + "' missing LABEL — skipping.");
            continue;
        }

        if (!elem->FirstChildElement("DATE")) {
            out.print(OutputLevel::ERROR, "MEETING '" + id + "' missing DATE — skipping.");
            continue;
        }

        string label = safeGetText(elem->FirstChildElement("LABEL"));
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

        auto parsedDate = parseDate(date);
        if (!parsedDate.ok()) {
            out.print(OutputLevel::ERROR, "Invalid date '" + date + "' for meeting '" + id + "' — skipping.");
            continue;
        }

        auto m = Meeting::create(label, id, roomPtr, parsedDate, isOnline, externals);

        if (!m->isValid()) {
            out.print(OutputLevel::ERROR, "Invalid meeting '" + id + "': LABEL/IDENTIFIER must be non-empty — skipping.");
            continue;
        }

        if (system.hasConflictingMeeting(*m)) {
            out.print(OutputLevel::ERROR, "Meeting '" + id + "' conflicts with an existing meeting in room '" + roomId + "' on '" + date + "' — skipping.");
            allMeetingsValid = false;
            continue;
        }

        system.addMeeting(std::move(m));
    }

    for (auto* elem = root->FirstChildElement("PARTICIPATION"); elem; elem = elem->NextSiblingElement("PARTICIPATION")) {
        if (!elem->FirstChildElement("MEETING")) {
            out.print(OutputLevel::ERROR, "PARTICIPATION missing MEETING — skipping.");
            continue;
        }

        string mid = safeGetText(elem->FirstChildElement("MEETING"));

        if (!elem->FirstChildElement("USER")) {
            out.print(OutputLevel::ERROR, "PARTICIPATION for meeting '" + mid + "' missing USER — skipping.");
            continue;
        }

        string user = safeGetText(elem->FirstChildElement("USER"));

        if (user.empty() || HelperFunctie::isWhitespaceOnly(user)) {
            out.print(OutputLevel::ERROR, "PARTICIPATION for meeting '" + mid + "' has an empty or whitespace-only USER — skipping.");
            continue;
        }

        bool extFlag = (safeGetText(elem->FirstChildElement("EXTERNAL")) == "true" ||
                        safeGetText(elem->FirstChildElement("EXTERNAL")) == "1");
        ParticipationType pType = extFlag ? ParticipationType::External : ParticipationType::Internal;

        Meeting* meeting = system.findMeetingById(mid);
        if (!meeting) {
            out.print(OutputLevel::ERROR, "Unknown meeting '" + mid + "' for participation of user '" + user + "' — skipping.");
            continue;
        }

        if (extFlag && !meeting->getAllowsExternals()) {
            out.print(OutputLevel::ERROR, "External not allowed for meeting '" + mid + "'.");
            continue;
        }

        if (meeting->hasParticipantNamed(user)) {
            out.print(OutputLevel::ERROR, "Duplicate participant '" + user + "' for meeting '" + mid + "'.");
            allParticipationsValid = false;
            continue;
        }

        Participation p(mid, user, pType);
        if (p.isValid()) system.addParticipation(p, *meeting);
    }

    return allMeetingsValid && allParticipationsValid;
}

void XMLReader::parseCatering(TiXmlElement* root, SystemData& system) {
    auto& out = OutputManager::getInstance();

    for (auto* elem = root->FirstChildElement("CATERING"); elem; elem = elem->NextSiblingElement("CATERING")) {
        string campusId = safeGetText(elem->FirstChildElement("CAMPUS"));
        string co2Text  = safeGetText(elem->FirstChildElement("CO2"));

        if (campusId.empty()) {
            out.print(OutputLevel::ERROR, "CATERING missing CAMPUS — skipping.");
            continue;
        }

        if (co2Text.empty()) {
            out.print(OutputLevel::ERROR, "CATERING for campus '" + campusId + "' missing CO2 — skipping.");
            continue;
        }

        int co2 = 0;
        try { co2 = stoi(co2Text); }
        catch (...) {
            out.print(OutputLevel::ERROR, "Invalid CO2 value '" + co2Text + "' for catering (campus '" + campusId + "'): not a numeric value — skipping.");
            continue;
        }

        if (co2 <= 0) {
            out.print(OutputLevel::ERROR, "Invalid CO2 value for catering: must be positive.");
            continue;
        }

        Campus* campus = system.findCampusById(campusId);
        if (!campus) campus = system.findCampusByName(campusId);

        if (!campus) {
            out.print(OutputLevel::ERROR, "Unknown campus '" + campusId + "' for catering — skipping.");
            continue;
        }

        Catering c(campus->getIdentifier(), co2);
        if (c.isValid()) system.addCatering(c, campus);
    }
}