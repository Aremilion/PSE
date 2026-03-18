#include "XMLReader.h"
#include <iostream>
#include <sstream>
#include <chrono>
#include <map>
using namespace std;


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
        e.cantOpenFile();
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

        string name = roomElem->FirstChildElement("NAME")->GetText();
        string id = roomElem->FirstChildElement("IDENTIFIER")->GetText();
        int cap = atoi(roomElem->FirstChildElement("CAPACITY")->GetText());  //atoi maakt van een string een int


        Room r(name, id, cap);
        if(r.isValid())
            system.addRoom(r);
        else
            cout << "Warning: invalid room skipped.\n";
    }
}

void XMLReader::parseMeetingsAndParticipations(TiXmlElement* root, SystemData& system) {
    // Eerst alle meetings parsen
    std::map<std::string, Meeting*> meetingMap; // map: meetingId -> Meeting*
    for (TiXmlElement* mElem = root->FirstChildElement("MEETING"); mElem; mElem = mElem->NextSiblingElement("MEETING")) {
        if (!mElem->FirstChildElement("LABEL") || !mElem->FirstChildElement("IDENTIFIER") ||
            !mElem->FirstChildElement("ROOM") || !mElem->FirstChildElement("DATE"))
            continue;

        string label = mElem->FirstChildElement("LABEL")->GetText();
        string id = mElem->FirstChildElement("IDENTIFIER")->GetText();
        string room = mElem->FirstChildElement("ROOM")->GetText();
        string date = mElem->FirstChildElement("DATE")->GetText();

        auto parsedDate = parseDate(date);
        Meeting mt(label, id, room, parsedDate , 0 );

        if (mt.isValid()) {
            system.addMeeting(mt);
            // voeg pointer naar meeting toe in map zodat participations de meeting kunnen vinden
            meetingMap[id] = system.findMeetingById(id);
        } else {
            cout << "Warning: invalid meeting skipped.\n";
        }
    }

    // Daarna alle participations parsen
    for (TiXmlElement* pElem = root->FirstChildElement("PARTICIPATION"); pElem; pElem = pElem->NextSiblingElement("PARTICIPATION")) {
        if (!pElem->FirstChildElement("MEETING") || !pElem->FirstChildElement("USER"))
            continue;

        string meetingId = pElem->FirstChildElement("MEETING")->GetText();
        string user = pElem->FirstChildElement("USER")->GetText();

        Participation p(meetingId, user);

        // check of de meeting bestaat
        auto it = meetingMap.find(meetingId);
        if (p.isValid() && it != meetingMap.end()) {
            system.addParticipation(p, *(it->second)); // nu kennen we de meeting
        } else {
            cout << "Warning: invalid participation or unknown meeting skipped.\n";
        }
    }
}
