#include "Meeting.h"
#include "SystemData.h"
#include <fstream>
#include <iostream>
#include <cassert>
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

}



string Meeting::getLabel() const {
    return label;
}
string Meeting::getIdentifier() const {
    return identifier;
}
string Meeting::getRoomId() const {
    return roomId;
}
std::chrono::year_month_day Meeting::getDate() const {
    return date;
}







