// Campus.cpp
#include "Campus.h"
#include <stdexcept>
#include "Helperfunctie.h"
#include "DesignByContract.h"




Campus::Campus(const string& name, const string& id , bool campusHasCatering) {
    this->name = name;
    this->identifier = id;
    this->campusHasCatering = campusHasCatering;
    ENSURE(isValid(), "Campus should have valid data.");
}


bool Campus::isValid() const {
    return !name.empty() && !identifier.empty() &&
        !isWhitespaceOnly(name) && !isWhitespaceOnly(identifier);
}

const string& Campus::getName() const { return name; }


const string& Campus::getIdentifier() const { return identifier; }

void Campus::setCampusHasCatering(Campus campus) {
    campus.campusHasCatering = true;

}
