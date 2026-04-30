#include "Room.h"
#include "Helperfunctie.h"
#include <cassert>
#include "DesignByContract.h"
#include "Campus.h"
#include "Building.h"



bool Room::isValid() const {
    if (name.empty() || isWhitespaceOnly(name) ||
        identifier.empty() || isWhitespaceOnly(identifier) ||
        capacity<0 ||  campus == nullptr || building == nullptr) {
        return false;
    }

    return true;
}





Room::Room(const string& name, const string& id, int capacity ,  Building* building , Campus* campus){
    this->name = trim(name);
    this->identifier = trim(id);
    this->capacity = capacity;
    this ->campus = campus;
    this-> building = building;
    ENSURE(isValid() , "All rooms should have valid data.");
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

Campus* Room::getCampus() const {

    REQUIRE(isValid(), "Room element needs to be valid to get the Campus.") ;
    return campus ;
}

Building* Room::getBuilding() const {
    REQUIRE(isValid() , "Room element needs to be valid to get the Building.") ;
    return building ;
}
