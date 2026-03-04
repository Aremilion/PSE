#include "XMLReader.h"
#include <iostream>
#include <sstream>
#include <chrono>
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
        cout << "Error: cannot open XML file.\n";
        return false;
    }

    TiXmlElement* root = doc.FirstChildElement("SYSTEM");
    if(!root){
        cout << "Error: invalid XML structure.\n";
        return false;
    }

    parseRooms(root, system);
    parseMeetings(root, system);
    parseParticipations(root, system);

    if(!system.isConsistent()){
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

void XMLReader::parseMeetings(TiXmlElement* root, SystemData& system) {
    for(TiXmlElement* mElem = root->FirstChildElement("MEETING"); mElem; mElem = mElem->NextSiblingElement("MEETING")){
        if(!mElem->FirstChildElement("LABEL") || !mElem->FirstChildElement("IDENTIFIER") || !mElem->FirstChildElement("ROOM") || !mElem->FirstChildElement("DATE"))
            continue;

        string label = mElem->FirstChildElement("LABEL")->GetText();
        string id = mElem->FirstChildElement("IDENTIFIER")->GetText();
        string room = mElem->FirstChildElement("ROOM")->GetText();
        string date = mElem->FirstChildElement("DATE")->GetText();

        //intermezzo voor date te parsen
        auto parsedDate = parseDate(date);
        Meeting mt(label, id, room , parsedDate);
        if(mt.isValid())
            system.addMeeting(mt);
        else
            cout << "Warning: invalid meeting skipped.\n";
    }
}

void XMLReader::parseParticipations(TiXmlElement* root, SystemData& system) {
    for(TiXmlElement* pElem = root->FirstChildElement("PARTICIPATION");pElem; pElem = pElem->NextSiblingElement("PARTICIPATION")){
        if(!pElem->FirstChildElement("MEETING") || !pElem->FirstChildElement("USER"))
            continue;

        string meetingId = pElem->FirstChildElement("MEETING")->GetText();
        string user = pElem->FirstChildElement("USER")->GetText();

        Participation p(meetingId, user);
        if(p.isValid())
            system.addParticipation(p);
        else
            cout << "Warning: invalid participation skipped.\n";
    }
}
