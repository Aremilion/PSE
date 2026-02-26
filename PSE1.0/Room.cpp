#include "Room.h"

Room::Room(){}

Room::Room(string name, string id, int capacity){
    this->name = name;
    this->identifier = id;
    this->capacity = capacity;
}

string Room::getName() const {
    return name;
}

string Room::getIdentifier() const {
    return identifier;
}
int Room::getCapacity() const {
    return capacity;
}

bool Room::isValid() const{
    return !name.empty() &&
           !identifier.empty() &&    //return true if name or identifier is not empty and capacity>0
           capacity > 0;             // this was expected from bb
}