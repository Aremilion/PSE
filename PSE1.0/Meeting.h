#ifndef MEETING_H
#define MEETING_H

#include <chrono>
#include <string>


using namespace std;

class Meeting {
private:
    string label;
    string identifier;
    string roomId; //shoul be ointer
    std::chrono::year_month_day date{};
    int ParticipationCount ;
    bool allowsExternals ;  // should be classses
    bool isOnline;
    bool hasCatering;


public:
    /**
    * @brief Constructor voor Meeting.
    * @param label Het label van de meeting.
    * @param id De identifier van de meeting.
    * @param roomId De identifier van de room waarin de meeting plaatsvindt.
    * @param date De datum van de meeting.
    * @param ParticipationCount Het aantal participants van de meeting.
    * @post De aangemaakte Meeting moet valid zijn.
    *     ENSURE(isValid() , "All meetings should have valid data.");
    */
    Meeting(const string& label, const string& id, const string& roomId, std::chrono::year_month_day date , int ParticipationCount , bool externals, bool isOnline);

    /**
    * @brief Deze functie geeft het label van de Meeting terug.
    * @return Het label van de Meeting als string.
    * @pre Meeting is valid.
    *     REQUIRE(isValid() , "All meetings should have valid data.");

    */
    [[nodiscard]] string getLabel() const;

    /**
    * @brief Deze functie geeft de identifier van de Meeting terug.
    * @return De identifier van de Meeting als string.
    * @pre Meeting is valid.
    */
    [[nodiscard]] string getIdentifier() const;

    /**
    * @brief Deze functie geeft de room identifier van de Meeting terug.
    * @return De room identifier als string.
    * @pre Meeting is valid.
    */
    [[nodiscard]] string getRoomId() const;

    /**
    * @brief Deze functie geeft de datum van de Meeting terug.
    * @return De datum van de Meeting als type std::chrono::year_month_day.
    * @pre Meeting is valid.
    */
    [[nodiscard]] std::chrono::year_month_day getDate() const;

    /**
    * @brief Deze functie controleert of de Meeting geldig is.
    * @details Een Meeting is valid als identifier, roomId en label niet leeg of whitespace zijn,
    * en de datum geldig is. Een fysieke meeting moet een roomId hebben; een online
    * meeting mag geen catering hebben (catering wordt enkel op campussen voorzien).
    * @return true indien de Meeting valid is, anders false.
    */
    [[nodiscard]] bool isValid() const;

    /**
    * @brief Deze functie geeft het aantal participanten van de Meeting terug.
    * @return Het aantal participants als integer.
    * @pre Meeting is valid.
    */
    [[nodiscard]] int getParticipationCount() const ;


    /**
    * @brief Deze functie geeft terug of er 'externals' aanwezig mogen zijn
    * @return Bool of het mag.
    * @pre Meeting is valid.
    */
    [[nodiscard]] bool getAllowsExternals() const;

    /**
* @brief Deze functie geeft terug of er 'catering' aanwezig moet zijn
* @return Bool of het mag.
* @pre Meeting is valid.
*/
    [[nodiscard]] bool getHasCatering() const;

    [[nodiscard]] bool get_isOnline() const;

    [[nodiscard]] bool get_hasCatering() const;

    /**
    * @brief Deze functie stelt het aantal participants van de Meeting in.
    * @param participation_count Het nieuwe aantal participanten.
    * @pre IsValid()
    */
    void setParticipationCount(int participation_count) ;

    /**
    * @brief Deze functie zet hasCatering op true voor een fysieke meeting.
    * @pre De meeting mag niet online zijn (catering wordt enkel op campussen voorzien).
    *      REQUIRE(!isOnline, "Online meetings cannot have catering.");
    * @post De meeting blijft valid.
    *      ENSURE(isValid(), "Meeting needs to be valid after enabling catering.");
    */
    void setCateringTrue() ;
};
#endif
