#ifndef MEETING_H
#define MEETING_H

#include <chrono>
#include <string>


using namespace std;

class Meeting {
private:
    string label;
    string identifier;
    string roomId;
    std::chrono::year_month_day date;
    int ParticipationCount ;


public:
    Meeting(const string& label, const string& id, const string& roomId, std::chrono::year_month_day date , int ParticipationCount);

    string getLabel() const;
    string getIdentifier() const;
    string getRoomId() const;
    std::chrono::year_month_day getDate() const;
    bool isValid() const;
    int getParticipationCount() const ;
    void setParticipationCount(int participation_count) ;
};
#endif
