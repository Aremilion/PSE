#include "Participation.h"
#include "Helperfunctie.h"
#include <cassert>

#include "DesignByContract.h"

bool Participation::isValid() const{
    if (meetingId.empty() || isWhitespaceOnly(meetingId) ||
        userName.empty()  || isWhitespaceOnly(userName) ) {
        return false;
    }
    return true;
}
Participation::Participation()= default;

Participation::Participation(const string& meetingId, const string& userName ){
    this->meetingId = meetingId;
    this->userName = userName;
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

