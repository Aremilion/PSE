#include "Participation.h"
#include <cassert>

#include "DesignByContract.h"
#include "IsWhitespaceOnly.h"

bool Participation::isValid() const{
    if (meetingId.empty() || isWhitespaceOnly(meetingId) ||
        userName.empty() || isWhitespaceOnly(userName)) {
        return false;
    }
    return true;
}
Participation::Participation(){}

Participation::Participation(string meetingId, string userName){
    this->meetingId = meetingId;
    this->userName = userName;
    ENSURE(isValid(),"Constructor should make valid object");
}

string Participation::getMeetingId() const {
    REQUIRE(isValid(),"MeetingID should be valid.");
    return meetingId;
}
string Participation::getUserName() const {
    REQUIRE(isValid(),"Username should be valid.");
    return userName;
}

