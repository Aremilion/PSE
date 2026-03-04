#include "Room.h"
#include <cassert>



bool Room::isValid() const {
    assert(!name.empty());
    assert(!identifier.empty());
    assert(capacity > 0);

    return true;
}

Room::Room(){}



Room::Room(string name, string id, int capacity){
    this->name = name;
    this->identifier = id;
    this->capacity = capacity;
    assert(isValid());
}

string Room::getName() const {
    assert(isValid());
    return name;
}

string Room::getIdentifier() const {
    assert(isValid());
    return identifier;
}
int Room::getCapacity() const {
    assert(isValid());
    return capacity;
}
