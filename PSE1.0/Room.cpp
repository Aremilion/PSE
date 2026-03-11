#include "Room.h"
#include "Helperfunctie.h"
#include <cassert>



bool Room::isValid() const {
    if (name.empty() || isWhitespaceOnly(name) ||
        identifier.empty() || isWhitespaceOnly(identifier) ||
        capacity<0) {
        return false;
    }

    return true;
}





Room::Room(const string& name, const string& id, int capacity){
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
