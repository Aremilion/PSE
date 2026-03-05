#include "Meeting.h"
#include "SystemData.h"
#include <fstream>
#include <iostream>
#include <cassert>

#include "DesignByContract.h"
#include"Helperfunctie.h"

bool Meeting::isValid() const {
    if (identifier.empty() || isWhitespaceOnly(identifier) ||
        roomId.empty() || isWhitespaceOnly(roomId) ||
        label.empty() || isWhitespaceOnly(label) ||
        !date.ok()) {
        return false;
    }
    return true;
}

Meeting::Meeting(){}

Meeting::Meeting(string label, string id, string roomId, std::chrono::year_month_day date){
    this->label = label;
    this->identifier = id;
    this->roomId = roomId;
    this->date = date;
    ENSURE(isValid(), "Meeting object should have valid data.");

}



string Meeting::getLabel() const {
    REQUIRE(isValid(), "Label needs to be valid.");
    return label;
}
string Meeting::getIdentifier() const {
    REQUIRE(isValid(), "Identifier needs to be valid.");
    return identifier;
}
string Meeting::getRoomId() const {
    REQUIRE(isValid(), "Roomidentifier needs to be valid.");
    return roomId;
}
std::chrono::year_month_day Meeting::getDate() const {
    REQUIRE(isValid(), "Date needs to be valid.");
    return date;
}







