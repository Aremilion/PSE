#ifndef XMLREADER_H
#define XMLREADER_H

#include <string>
#include "XMLparser/tinyxml.h"
#include "SystemData.h"

using namespace std;

//this XML wrapper is written bcs tinyxml cant convert the xml data straight into our C++ Objects(like Room etc)
//this way by making a sort of wrapper function we can also check for the rules tied to our C++ objects.
//for example this wrapper checks if there is any unvalid data

class XMLReader {

public:
    bool parseFile(const string& filename, SystemData& system);

private:
    void parseRooms(TiXmlElement* root, SystemData& system);
    void parseMeetings(TiXmlElement* root, SystemData& system);
    void parseParticipations(TiXmlElement* root, SystemData& system);
    std::chrono::year_month_day parseDate(const string &DateString);
};

#endif