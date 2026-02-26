#ifndef MEETING_H
#define MEETING_H

#include <string>

using namespace std;

class Meeting {
private:
    string label;
    string identifier;
    string roomId;
    string date; // keep as string for now

public:
    Meeting();
    Meeting(string label, string id, string roomId, string date);

    string getLabel() const;
    string getIdentifier() const;
    string getRoomId() const;
    string getDate() const;

    bool isValid() const;
};

#endif