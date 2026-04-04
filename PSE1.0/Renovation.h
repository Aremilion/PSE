#ifndef RENOVATION_H
#define RENOVATION_H

#include <string>
#include <chrono>
using namespace std;

class Renovation {
private:
    string roomId;
    chrono::year_month_day startDate;
    chrono::year_month_day endDate;

public:
    Renovation(const string& roomId,
               chrono::year_month_day start,
               chrono::year_month_day end);
     [[nodiscard]] bool isValid() const;

    [[nodiscard]] const string& getRoomId() const;
    [[nodiscard]] chrono::year_month_day getStartDate() const;
    [[nodiscard]] chrono::year_month_day getEndDate() const;
};

#endif