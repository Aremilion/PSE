#include "Meeting.h"
#include <fstream>

#include "DesignByContract.h"
#include"Helperfunctie.h"

bool Meeting::isValid() const {
    if (identifier.empty() || isWhitespaceOnly(identifier) ||
        label.empty() || isWhitespaceOnly(label) ||
        !date.ok() || ParticipationCount < 0) {
        return false;
    }
    // Fysieke meetings hebben een room nodig; online meetings niet.
    if (!isOnline && (roomId.empty() || isWhitespaceOnly(roomId))) {
        return false;
    }
    //online & catering kan niet
    if (isOnline && hasCatering) {
        return false;
    }
    return true;
}


Meeting::Meeting(const string& label, const string& id, const string& roomId, std::chrono::year_month_day date , int ParticipationCount , bool externals, bool isOnline){
    this->label = trim(label);
    this->identifier = trim(id);
    this->roomId = trim(roomId);
    this->date = date;
    this->ParticipationCount = ParticipationCount;
    this->allowsExternals = externals;
    this->isOnline = isOnline;
    this->hasCatering = false;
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

bool Meeting::getAllowsExternals() const {
    REQUIRE(isValid(), "AllowsExternals needs to be valid.");
    return allowsExternals;
}

bool Meeting::getHasCatering() const {
    REQUIRE(isValid(), "HasCatering needs to be valid.");
    return hasCatering;
}

void Meeting::setParticipationCount(int participation_count) {
    ParticipationCount = participation_count;
    ENSURE(isValid(), "ParticipationCount needs to be valid.");
}

void Meeting::setCateringTrue() {
    REQUIRE(!isOnline, "Online meetings cannot have catering.");
    hasCatering = true;
    ENSURE(isValid(), "Meeting needs to be valid after enabling catering.");

}

bool Meeting::get_isOnline() const {
    return isOnline;
}

bool Meeting::get_hasCatering() const {
    return hasCatering;
}






