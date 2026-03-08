#ifndef PARTICIPATION_H
#define PARTICIPATION_H

#include <string>

using namespace std;

class Participation {
private:
    string meetingId;
    string userName;

public:
    Participation();
    Participation(string meetingId, string userName);

    string getMeetingId() const;
    string getUserName() const;
    bool isValid() const;

};

#endif