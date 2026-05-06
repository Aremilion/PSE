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
Participation::Participation()= default;

Participation::Participation(const string& meetingId, const string& userName , bool isExternal ){
    this->meetingId = HelperFunctie::trim(meetingId);
    this->userName = HelperFunctie::trim(userName);
    this->isExternal = isExternal;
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

bool Participation::getIsExternal() const {
    REQUIRE(isValid(), "External data should be valid.");
    return isExternal;
}

