#include "Meeting.h"

Meeting::Meeting(){}

Meeting::Meeting(string label, string id, string roomId, string date){
    this->label = label;
    this->identifier = id;
    this->roomId = roomId;
    this->date = date;
}

string Meeting::getLabel() const { return label; }
string Meeting::getIdentifier() const { return identifier; }
string Meeting::getRoomId() const { return roomId; }
string Meeting::getDate() const { return date; }

bool Meeting::isValid() const{
    return !identifier.empty() && !roomId.empty() && !label.empty(); //required by blackboard
}