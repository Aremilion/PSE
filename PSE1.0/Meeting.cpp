#include "Meeting.h"
#include "SystemData.h"
#include <fstream>
#include <iostream>
#include <cassert>

bool Meeting::isValid() const {
    assert(!identifier.empty());
    assert(!roomId.empty());
    assert(!label.empty());
    assert(date.ok());  //ingebouwe check van std::chrono

    return true;  //als de asserts niets zeggen is het true
}

Meeting::Meeting(){}

Meeting::Meeting(string label, string id, string roomId, std::chrono::year_month_day date){
    this->label = label;
    this->identifier = id;
    this->roomId = roomId;
    this->date = date;
    assert(isValid());
}



string Meeting::getLabel() const {
    assert(isValid());
    return label;
}
string Meeting::getIdentifier() const {
    assert(isValid());
    return identifier;
}
string Meeting::getRoomId() const {
    assert(isValid());
    return roomId;
}
std::chrono::year_month_day Meeting::getDate() const {
    assert(isValid());
    return date;
}







