#ifndef CATERING_H
#define CATERING_H

#include <string>

class Catering {
private:
    std::string campusId;
    float co2;

public:
    Catering() : campusId(""), co2(0) {}

    Catering(const std::string& campusId, float co2)
        : campusId(campusId), co2(co2) {}

    bool isValid() const {
        return !campusId.empty() && co2 > 0;
    }

    const std::string& getCampusId() const { return campusId; }
    int getCO2() const { return co2; }
};

#endif
