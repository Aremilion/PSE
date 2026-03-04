#include "Participation.h"
#include <cassert>

bool Participation::isValid() const{
    assert(!meetingId.empty());
    assert(!userName.empty());
    return true;
}
Participation::Participation(){}

Participation::Participation(string meetingId, string userName){
    this->meetingId = meetingId;
    this->userName = userName;
    assert(isValid());
}

string Participation::getMeetingId() const {
    assert(isValid());
    return meetingId;
}
string Participation::getUserName() const {
    assert(isValid());
    return userName;
}

