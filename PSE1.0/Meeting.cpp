#include "Meeting.h"
#include <fstream>
#include <iostream>

#include "DesignByContract.h"
#include"Helperfunctie.h"

bool Meeting::isValid() const {
    if (identifier.empty() || isWhitespaceOnly(identifier) ||
        roomId.empty() || isWhitespaceOnly(roomId) ||
        label.empty() || isWhitespaceOnly(label) ||
        !date.ok() || ParticipationCount < 0) {
        return false;
        }
    return true;
}


Meeting::Meeting(const string& label, const string& id, const string& roomId, std::chrono::year_month_day date , int ParticipationCount){
    this->label = label;
    this->identifier = id;
    this->roomId = roomId;
    this->date = date;
    this->ParticipationCount = ParticipationCount;
    ENSURE(isValid() , "All meetings should have valid data.");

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

int Meeting::getParticipationCount() const {
    REQUIRE(isValid(), "ParticipationCount needs to be valid.");
    return ParticipationCount;
}

void Meeting::setParticipationCount(int participation_count) {
    ParticipationCount = participation_count;
}







