#include "Renovation.h"
#include "DesignByContract.h"
#include "HelperFunctie.h"


Renovation::Renovation(const string& roomId,
                       chrono::year_month_day start,
                       chrono::year_month_day end) {
    this->roomId    = HelperFunctie::trim(roomId);
    this->startDate = start;
    this->endDate   = end;
    ENSURE(isValid(), "Renovation should have valid data.");
}


bool Renovation::isValid() const {
    return !roomId.empty() && startDate <= endDate;
}



const string& Renovation::getRoomId() const {
    REQUIRE(isValid(), "Renovation must be valid to get room ID.");
    return roomId;
}


chrono::year_month_day Renovation::getStartDate() const {
    REQUIRE(isValid(), "Renovation must be valid to get start date.");
    return startDate;
}



chrono::year_month_day Renovation::getEndDate() const {
    REQUIRE(isValid(), "Renovation must be valid to get end date.");
    return endDate;
}