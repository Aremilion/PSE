#include "Participation.h"

Participation::Participation(){}

Participation::Participation(string meetingId, string userName){
    this->meetingId = meetingId;
    this->userName = userName;
}

string Participation::getMeetingId() const { return meetingId; }
string Participation::getUserName() const { return userName; }

bool Participation::isValid() const{
    return !meetingId.empty() && !userName.empty();
}