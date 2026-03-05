#include "Meeting.h"
#include "SystemData.h"
#include <fstream>
#include <iostream>
#include <cassert>
#include "DesignByContract.h"
#include"IsWhitespaceOnly.h"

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
    ENSURE(isValid(),"Constructor should make valid object.");
}



string Meeting::getLabel() const {
    REQUIRE(isValid(),"Lable should be valid.");
    return label;
}
string Meeting::getIdentifier() const {
    REQUIRE(isValid(),"Identifier should be valid.");
    return identifier;
}
string Meeting::getRoomId() const {
    REQUIRE(isValid(),"RoomID should be valid.");
    return roomId;
}
std::chrono::year_month_day Meeting::getDate() const {
    REQUIRE(isValid(),"Date should be valid.");
    return date;
}







