#include "Room.h"
#include <cassert>

#include "DesignByContract.h"
#include "IsWhitespaceOnly.h"


bool Room::isValid() const {
    if (name.empty() || isWhitespaceOnly(name)
        || identifier.empty() || isWhitespaceOnly(identifier)
            || capacity <0) {
        return false;
    }
    return true;
}

Room::Room(){}

Room::Room(string name, string id, int capacity){
    this->name = name;
    this->identifier = id;
    this->capacity = capacity;
    ENSURE(isValid(),"Constructor should make valid object.");
}

string Room::getName() const {
    REQUIRE(isValid(),"Name should be valid.");
    return name;
}

string Room::getIdentifier() const {
    REQUIRE(isValid(),"Identifier should be valid.");
    return identifier;
}
int Room::getCapacity() const {
    REQUIRE(isValid(),"Capacity should be valid.");
    return capacity;
}
