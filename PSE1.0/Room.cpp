#include "Room.h"
#include "Helperfunctie.h"
#include <cassert>
#include "DesignByContract.h"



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
    REQUIRE(isValid(),
        "Room element should be valid. ");
}

string Room::getName() const {
    REQUIRE(isValid(),
        "Room element should be valid to get a Room Name. ");
    return name;
}

string Room::getIdentifier() const {
    REQUIRE(isValid(),
        "Room element should be valid to get a Room Identifier. ");
    return identifier;
}
int Room::getCapacity() const {
    REQUIRE(isValid(),
        "Room element should be valid to get a Room Capacity. ");
    return capacity;
}
