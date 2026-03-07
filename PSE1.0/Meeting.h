#ifndef MEETING_H
#define MEETING_H

#include <chrono>
#include <string>
#include "SystemData.h"

using namespace std;

class Meeting {
private:
    string label;
    string identifier;
    string roomId;
    std::chrono::year_month_day date;


public:
    Meeting();
    Meeting(string label, string id, string roomId, std::chrono::year_month_day date);

    string getLabel() const;
    string getIdentifier() const;
    string getRoomId() const;
    std::chrono::year_month_day getDate() const;
    string getWeekday() const;
    bool isValid() const;
    int participants = 0;
};

#endif