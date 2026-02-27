#include "Meeting.h"
#include "SystemData.h"
#include <fstream>
#include <iostream>

Meeting::Meeting(){}

Meeting::Meeting(string label, string id, string roomId, std::chrono::year_month_day date){
    this->label = label;
    this->identifier = id;
    this->roomId = roomId;
    this->date = date;
}


string Meeting::getLabel() const { return label; }
string Meeting::getIdentifier() const { return identifier; }
string Meeting::getRoomId() const { return roomId; }
std::chrono::year_month_day Meeting::getDate() const { return date; }

bool Meeting::isValid() const{
    return !identifier.empty() && !roomId.empty() && !label.empty(); //required by blackboard
}



