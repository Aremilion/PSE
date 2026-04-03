// Building.h
#ifndef BUILDING_H
#define BUILDING_H

#include <string>
#include "Campus.h"
using namespace std;

class Building {
private:
    string name;
    string identifier;
    Campus* campus;

public:
    Building(const string& name, const string& id, Campus* campus);

    bool isValid() const;

    const string& getName() const;
    const string& getIdentifier() const;
    Campus* getCampus() const;
};

#endif