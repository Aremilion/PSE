//
// Created by jules on 23/04/2026.
//

#include "Catering.h"
#include "DesignByContract.h"

Catering::Catering(const std::string& campusId, float co2)
    : campusId(campusId), co2(co2) {
    ENSURE(isValid(), "Catering must have a non-empty campus ID and a positive CO2 value after construction.");
}

bool Catering::isValid() const {
    return !campusId.empty() && co2 > 0;
}

const std::string& Catering::getCampusId() const {
    REQUIRE(isValid(), "Catering must be valid to get its campus ID.");
    return campusId;
}

int Catering::getCO2() const {
    REQUIRE(isValid(), "Catering must be valid to get its CO2 value.");
    return co2;
}
