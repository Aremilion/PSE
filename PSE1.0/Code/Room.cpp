#include "Room.h"
#include "HelperFunctie.h"
#include "DesignByContract.h"
#include "Campus.h"
#include "Building.h"

bool Room::isValid() const {
    if (name.empty()       || HelperFunctie::isWhitespaceOnly(name)       ||
        identifier.empty() || HelperFunctie::isWhitespaceOnly(identifier) ||
        capacity < 0       ||
        campus   == nullptr ||
        building == nullptr) {
        return false;
        }
    return true;
}

Room::Room(const string& name, const string& id, int capacity,
           Building* building, Campus* campus) {
    this->name       = HelperFunctie::trim(name);
    this->identifier = HelperFunctie::trim(id);
    this->capacity   = capacity;
    this->campus     = campus;
    this->building   = building;
    ENSURE(isValid(), "All rooms should have valid data.");
}

string Room::getName() const {
    REQUIRE(isValid(), "Room element should be valid to get a Room Name.");
    return name;
}

string Room::getIdentifier() const {
    REQUIRE(isValid(), "Room element should be valid to get a Room Identifier.");
    return identifier;
}

int Room::getCapacity() const {
    REQUIRE(isValid(), "Room element should be valid to get a Room Capacity.");
    return capacity;
}

Campus* Room::getCampus() const {
    REQUIRE(isValid(), "Room element needs to be valid to get the Campus.");
    return campus;
}

Building* Room::getBuilding() const {
    REQUIRE(isValid(), "Room element needs to be valid to get the Building.");
    return building;
}

void Room::addRenovation(const Renovation& r) {
    REQUIRE(isValid(), "Room must be valid before adding a renovation.");
    REQUIRE(r.getRoomId() == identifier,
            "Renovation must belong to this room.");
    renovations.push_back(r);
}

bool Room::isOccupied(const unordered_set<string>& occupiedRooms) const {
    return occupiedRooms.count(identifier) > 0;
}

void Room::markOccupied(unordered_set<string>& occupiedRooms) const {
    occupiedRooms.insert(identifier);
}

bool Room::isUnderRenovation(chrono::year_month_day date) const {
    REQUIRE(isValid(), "Room must be valid to check renovation status.");
    for (const auto& r : renovations) {
        if (r.getStartDate() <= date && date <= r.getEndDate()) {
            return true;
        }
    }
    return false;
}