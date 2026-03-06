#include "SystemData.h"
#include <iostream>
#include <fstream>
#include <unordered_set>
#include <cassert>
#include "DesignByContract.h"
using namespace std;


bool SystemData::isValid() const {
    //vr meetings
    for(const auto& m : meetings){

        //MEETING MOET IN EEN BESTAANDE ROOM PLAATSVINDEN
        Room* room = const_cast<SystemData*>(this)->findRoomById(m.getRoomId());
//        REQUIRE(room != nullptr,
 //           "Meeting should be taking place in an existing room. ");

        int participants = 0;
        for(const auto& p : participations){
            if(p.getMeetingId() == m.getIdentifier())
                participants++;
        }

        //ALLE PARTICIPANTS MOETEN IN DE ROOM PASSEN
        ENSURE(room->getCapacity() >= participants,
            "All participants should be able to fit into one room. ");



        /*         true mr een meeting word aangemaakt zonder participants en later toegevoegd dus nu crashen we bij alle meetings
                //DE MEETING MOET MINSTENS 1 PARTICIPANT HEBBEN
                ENSURE(participants >= 1,
                    "Every meeting should have at least 1 participant ");

            }

            bro deze for-loop... dit is gwn niet over naged8
            //1 PARTICIPANT MEERDERE KEREN IN 1 MEETING
            for (const auto& it:participations) {
                for (const auto& it2: participations) {
                    REQUIRE(!(it.getMeetingId() == it2.getMeetingId() &&
                              it.getUserName() == it2.getUserName()),
                            "A user cannot participate twice in the same meeting. ");
                }
            }


            //MEERDERE MEETINGS OP HETZELFDE MOMENT IN DEZELFDE ROOM
            for (auto it = meetings.begin(); it != meetings.end(); ++it) {
                for (auto it2 = it + 1; it2 != meetings.end(); ++it2) {
                    REQUIRE(!(it->getRoomId() == it2->getRoomId() &&
                              it->getDate() == it2->getDate()),
                            "Two meetings cannot take place in the same room on the same date. ");
                }
            }
            return true;
            */
    }
    return true;   //staat hier gwn vr compiler redenen
}

void SystemData::addRoom(const Room& r){
    REQUIRE(isValid(),
        "SystemData should be valid before adding a room. ");
    //all room elements are valid (checked in room.cpp)
    rooms.push_back(r);

    ENSURE(isValid(),
        "SystemData must be valid after adding a room.");
}

void SystemData::addMeeting(const Meeting& m) {
    REQUIRE(isValid(),
        "SystemData should be valid before planning a meeting. ");
    //all meeting elements are valid (checked in meeting.cpp)
    meetings.push_back(m);

    ENSURE(isValid(),
        "SystemData must be valid after planning a meeting.");
}

void SystemData::addParticipation(const Participation& p){
    REQUIRE(isValid(),
        "SystemData should be valid before adding participants. ");
    //all participations are valid (checked in participation.cpp)
    participations.push_back(p);

    ENSURE(isValid(),
        "SystemData must be valid after adding participants. ");
}

Room* SystemData::findRoomById(const string& id){
    for(auto& r : rooms){  //iterate the rooms
        if(r.getIdentifier() == id) //correct room
            return &r;
    }
    return nullptr;  //there is no correct room in the vector
}

Meeting* SystemData::findMeetingById(const string& id){
    for(auto& m : meetings){
        if(m.getIdentifier() == id)
            return &m;
    }
    return nullptr;
}

int SystemData::countParticipants(const string& meetingId)const{
    int count = 0;

    for(auto& p : participations){
        if(p.getMeetingId() == meetingId)
            count++;
    }

    return count;
}

bool SystemData::isConsistent(){
    REQUIRE(isValid(),
        "SystemData should be valid in isConsistent. ");
    for(auto& m : meetings){  //iterate meetings

        Room* room = findRoomById(m.getRoomId());  //pointer to room
        if(room == nullptr)
            return false;  //nullptr would mean the room isnt in the vector

        if (!m.isValid()) { //validity check
            cerr << "ERROR: Invalid meeting '" << m.getIdentifier() << "'. Cancelled.\n";
            return false;
        }

        int participants = countParticipants(m.getIdentifier());

        if(participants > room->getCapacity())
            return false;  //the amount of participants should not be bigger than the capacity
    }

    return true;
}

string SystemData::ymd_to_dmy(std::chrono::year_month_day date) {
    int y = int(date.year());
    unsigned int m = unsigned(date.month());
    unsigned int d = unsigned(date.day());

    return format("{:02d}/{:02d}/{:04d}", d, m, y);
}

bool SystemData::writeStatusReport(const std::string& filename)  {
    std::ofstream file(filename); //outputfilestream

    if(!file.is_open()){
        std::cout << "Error: cannot create output file.\n";
        return false;
    }

    auto today = std::chrono::system_clock::now();
    auto today_date = std::chrono::floor<std::chrono::days>(today);  //wss een makkelijkere manier mr ik ben blij dat het werkt

    file <<"Past meetings:";

    for(const auto& meeting : meetings){


        Room* room = findRoomById(meeting.getRoomId());

        // Convert date to comparable value
        std::chrono::year_month_day ymd = meeting.getDate();
        auto meeting_days = std::chrono::sys_days(ymd);

        if(meeting_days <= today_date){

            // Past meetings
            if(room){
                file << "\n" << "\t"<< "- " << room->getIdentifier()
                     << "\t"<<", " << ymd_to_dmy(meeting.getDate()) << "\n";
            }

            file <<"\t"  "  " << meeting.getLabel() << "\n";

            bool first = true;
            for(const auto& p : participations){
                if(p.getMeetingId() == meeting.getIdentifier()){
                    if (first) file << "\t" "  ";
                    if(!first) file << ", ";
                    file << p.getUserName();
                    first = false;
                }
            }

            file << "\n";
            file << "\t" "  " << "Meeting ID: " << meeting.getIdentifier() << "\n";
        }


    }
    file << "\n" ;


    file << "Future meetings:\n";

    for(const auto& meeting : meetings){

        std::chrono::sys_days meeting_days =
            std::chrono::sys_days(meeting.getDate());
        //future meeting
        if(meeting_days > today_date){

            Room* room = findRoomById(meeting.getRoomId());

            if(room){
                file << "\t" << "- " << room->getIdentifier()
                     << ", " << ymd_to_dmy(meeting.getDate()) << "\n";
            }

            file << "\t" "  "<<meeting.getLabel() << "\n";

            bool first = true;
            for(const auto& p : participations){
                if(p.getMeetingId() == meeting.getIdentifier()){
                    if (first)file << "\t" "  ";
                    if(!first)file << ", ";
                    file << p.getUserName();
                    first = false;
                }
            }

            file << "\n";
            file << "\t" "  " << "Meeting ID: " << meeting.getIdentifier() << "\n";
        }
        file << "\n" ;
    }

    file <<"\n"<< "Conflicts:\n";

    for(size_t i = 0; i < meetings.size(); i++){
        for(size_t j = i+1; j < meetings.size(); j++){

            const auto& m1 = meetings[i];
            const auto& m2 = meetings[j];

            if(m1.getRoomId() == m2.getRoomId() &&
               m1.getDate() == m2.getDate()){


                file << "\t" << "- " << m1.getRoomId()
                     << ", " << ymd_to_dmy(m1.getDate()) << "\n";

                file << "\t" "  " << m1.getLabel() << "\n";

                bool first = true;
                for(const auto& p : participations){
                    if(p.getMeetingId() == m1.getIdentifier()){
                        if (first) file << "\t" "  ";
                        if(!first) file << ", ";
                        file << p.getUserName();
                        first = false;
                    }
                }

                file << "\n";
                file << "\t" "  " << "Meeting ID: " << m1.getIdentifier() << "\n";
                file << "\t" "  " << "Reason: conflict with meeting "
                     << m2.getIdentifier() << "\n";
            }
        }

    }

    file << "\n" << "Rooms:\n";

    for(const auto& room : rooms){
        file << "\t" << "- " << room.getIdentifier() << "\n"
             << "\t" "  " << "Capacity: " << room.getCapacity() << " people\n";
    }

    file.close();
    return true;
}
void SystemData::processMeetings() {
    unordered_set<string> occupied;

    REQUIRE(isValid(),
        "SystemData should be valid before processing meetings. ");
    for (auto it = meetings.begin(); it != meetings.end(); ){

        auto d = it->getDate();

        string dateStr =
            to_string(unsigned(d.day())) + "/" +
            to_string(unsigned(d.month())) + "/" +
            to_string(int(d.year()));
        string key = it->getRoomId() + "@" + dateStr;

        if (occupied.find(key) != occupied.end()) {
            cerr << "ERROR: Room '" << it->getRoomId()
                 << "' already occupied on '" << dateStr
                 << "'. Meeting in room '" << it->getRoomId()
                 << "' cancelled.\n";

            it = meetings.erase(it);
        }
        else {
            occupied.insert(key);

            cout << "Meeting '" << dateStr
                 << "' (" << it->getIdentifier()
                 << ") took place in room '" << it->getRoomId()
                 << "' on '" << dateStr
                 << "'.\n";

            ++it;
        }
    }
    ENSURE(isValid(),
        "SystemData should still be valid after processing meetings. ");

}


