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
    Participation(const string& meetingId, const string& userName);

    string getMeetingId() const;
    string getUserName() const;
    bool isValid() const;

};

#endif