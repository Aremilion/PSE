// Campus.h
#ifndef CAMPUS_H
#define CAMPUS_H

#include <string>
using namespace std;

class Campus {
private:
    string name;
    string identifier;

public:
    Campus(const string& name, const string& id);

    bool isValid() const;

    const string& getName() const;
    const string& getIdentifier() const;
};

#endif