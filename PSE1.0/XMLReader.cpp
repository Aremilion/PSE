#include "XMLReader.h"
#include <iostream>
#include <sstream>
#include <chrono>
#include <map>
using namespace std;

static string safeGetText(TiXmlElement* elem) {
    const char* text = elem->GetText();
    return text ? text : "";
}


std::chrono::year_month_day XMLReader::parseDate(const string& DateString) {
    int year,month,day;
    char dash;
    std::stringstream ss(DateString);
    ss >> year >> dash >> month >> dash >> day;

    return std::chrono::year{year} / month / day;
}

bool XMLReader::parseFile(const string& filename, SystemData& system) {

    TiXmlDocument doc(filename.c_str());
    if(!doc.LoadFile()){
        cout << "Error: cannot open XML file.\n";
        return false;
    }

    TiXmlElement* root = doc.FirstChildElement("SYSTEM");
    if(!root){
        cout << "Error: invalid XML structure.\n";
        return false;
    }

    parseRooms(root, system);
    parseMeetingsAndParticipations(root, system);


    if(!system.isValid()){
        cout << "Error: system consistency check failed.\n";
        return false;
    }

    return true;
}


void XMLReader::parseRooms(TiXmlElement* root, SystemData& system) {
    for(TiXmlElement* roomElem = root->FirstChildElement("ROOM"); roomElem; roomElem = roomElem->NextSiblingElement("ROOM")){
        if(!roomElem->FirstChildElement("NAME") || !roomElem->FirstChildElement("IDENTIFIER") || !roomElem->FirstChildElement("CAPACITY"))
            continue;

        string name = safeGetText(roomElem->FirstChildElement("NAME"));
        string id   = safeGetText(roomElem->FirstChildElement("IDENTIFIER"));
        int cap     = atoi(safeGetText(roomElem->FirstChildElement("CAPACITY")).c_str());

        Room r(name, id, cap);
        if(r.isValid())
            system.addRoom(r);
        else
            cout << "Warning: invalid room skipped.\n";
    }
}

void XMLReader::parseMeetingsAndParticipations(TiXmlElement* root, SystemData& system) {
    std::map<std::string, Meeting*> meetingMap;
    for (TiXmlElement* mElem = root->FirstChildElement("MEETING"); mElem; mElem = mElem->NextSiblingElement("MEETING")) {
        if (!mElem->FirstChildElement("LABEL") || !mElem->FirstChildElement("IDENTIFIER") ||
            !mElem->FirstChildElement("ROOM") || !mElem->FirstChildElement("DATE"))
            continue;

        string label = safeGetText(mElem->FirstChildElement("LABEL"));
        string id    = safeGetText(mElem->FirstChildElement("IDENTIFIER"));
        string room  = safeGetText(mElem->FirstChildElement("ROOM"));
        string date  = safeGetText(mElem->FirstChildElement("DATE"));

        auto parsedDate = parseDate(date);
        Meeting mt(label, id, room, parsedDate, 0);

        if (mt.isValid()) {
            system.addMeeting(mt);
            meetingMap[id] = system.findMeetingById(id);
        } else {
            cout << "Warning: invalid meeting skipped.\n";
        }
    }

    for (TiXmlElement* pElem = root->FirstChildElement("PARTICIPATION"); pElem; pElem = pElem->NextSiblingElement("PARTICIPATION")) {
        if (!pElem->FirstChildElement("MEETING") || !pElem->FirstChildElement("USER"))
            continue;

        string meetingId = safeGetText(pElem->FirstChildElement("MEETING"));
        string user      = safeGetText(pElem->FirstChildElement("USER"));

        Participation p(meetingId, user);

        auto it = meetingMap.find(meetingId);
        if (p.isValid() && it != meetingMap.end()) {
            system.addParticipation(p, *(it->second));
        } else {
            cout << "Warning: invalid participation or unknown meeting skipped.\n";
        }
    }
}
