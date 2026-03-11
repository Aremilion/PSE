#ifndef ROOM_H
#define ROOM_H

#include <string>

using namespace std;

class Room {
private:
    string name;
    string identifier;
    int capacity;

public:
    Room(const string& name, const string& id, int capacity);

    string getName() const;
    string getIdentifier() const;
    int getCapacity() const;

    bool isValid() const;
};

#endif