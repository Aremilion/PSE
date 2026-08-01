#include "Participation.h"
#include "HelperFunctie.h"
#include <cassert>

#include "DesignByContract.h"

bool Participation::isValid() const{
    if (meetingId.empty() || HelperFunctie::isWhitespaceOnly(meetingId) ||
        userName.empty()  || HelperFunctie::isWhitespaceOnly(userName) ) {
        return false;
    }
    return true;
}
Participation::Participation() {
    ENSURE(isValid(), "Participation default constructor was called without being followed by valid data; this is never expected in production and is treated as a contract violation.");
}

Participation::Participation(const string& meetingId, const string& userName, ParticipationType type) {
    this->meetingId = HelperFunctie::trim(meetingId);
    this->userName = HelperFunctie::trim(userName);
    this->type = type;
    ENSURE(isValid(), "All data for participation object should be valid.");
}

string Participation::getMeetingId() const {
    REQUIRE(isValid(), "Meetingidentifier data should be valid.");
    return meetingId;
}

string Participation::getUserName() const {
    REQUIRE(isValid(), "Username data should be valid.");
    return userName;
}

ParticipationType Participation::getType() const {
    REQUIRE(isValid(), "Participation data should be valid.");
    return type;
}

bool Participation::getIsExternal() const {
    REQUIRE(isValid(), "External data should be valid.");
    return type == ParticipationType::External;
}
