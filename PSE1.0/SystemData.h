#ifndef SYSTEMDATA_H
#define SYSTEMDATA_H

#include <vector>
#include <string>
#include "Room.h"
#include "Meeting.h"
#include "Participation.h"

using namespace std;

class Meeting;
class Room;
class Participation;

class SystemData {

private:
    vector<Room> rooms;
    vector<Meeting> meetings;
    vector<Participation> participations;


public:
    /**
    * @brief Deze functie voegt een Room element toe aan het systeem.
    * @param r een Room element dat als input waarde van de functie gegeven wordt. Dit is het element dat,
    * indien alle SystemData valid is, wordt toegevoegd aan de vector rooms, bevattende alle rooms die reeds
    * aan het systeem zijn toegevoegd.
    * @pre SystemData is valid.
    * @post Room r is toegevoegd aan rooms. SystemData blijft valid.
    * @see Room
    */
    void addRoom(const Room& r);

    /**
    * @brief Deze functie voegt een Meeting element toe aan het systeem.
    * @param m een Meeting element dat als input waarde van de functie gegeven wordt. Dit is het element dat,
    * indien alle SystemData valid is, wordt toegevoegd aan de vector meetings, bevattende alle meetings die reeds
    * aan het systeem zijn toegevoegd.
    * @pre SystemData is valid.
    * @post Meeting m is toegevoegd aan meetings. SystemData blijft valid.
    * @see Meeting
    */
    void addMeeting(const Meeting& m);

    /**
    * @brief Deze functie voegt een Participation element toe aan het systeem.
    * @param p een Participation element dat als input waarde van de functie gegeven wordt. Dit is het element dat,
    * indien alle SystemData valid is, wordt toegevoegd aan de vector participations, bevattende alle participations die reeds
    * aan het systeem zijn toegevoegd.
    * @pre SystemData is valid.
    * @post Participation p is toegevoegd aan participations. SystemData blijft valid.
    * @see Participation
    */
    void addParticipation(const Participation& p , Meeting& m);

    /**
    * @brief Deze functie verwerkt alle meetings(m) in het systeem en detecteert conflicten.
    * @details Overloopt alle meetings en controleert of een room op een bepaalde datum
    * al bezet is. Bij een conflict wordt de meeting geannuleerd en verwijderd uit het systeem.
    * Succesvolle meetings worden uitgeprint naar de console.
    * @pre SystemData is valid.
    * @post Alle meetings met een roomconflict zijn verwijderd. SystemData blijft valid.
    * @see Meeting, Room
    */
    void processMeetings();

    /**
    * @brief Deze functie zoekt een Room aan de hand van zijn identifier.
    * @param id De identifier van de te zoeken Room.
    * @return Een pointer naar de gevonden Room, of nullptr als er geen room met die id bestaat.
    * @see Room
    */
    Room* findRoomById(const string& id);

    /**
    * @brief Deze functie zoekt een Meeting op basis van zijn identifier.
    * @param id De identifier van de te zoeken Meeting.
    * @return Een pointer naar de gevonden Meeting, of nullptr als er geen meeting met die id bestaat.
    * @see Meeting
    */
    Meeting* findMeetingById(const string& id);

    /**
    * @brief Telt het aantal participations voor een specifieke meeting.
    * @param meetingId De identifier van de meeting.
    * @return Het aantal participations gelinkt aan de gegeven meeting.
    * @see Participation
    */
    [[nodiscard]] int countParticipants(const string& meetingId)const;

    /**
    * @brief Deze functie controleert of de huidige SystemData geldig is.
    * @details Verifieert dat elke meeting plaatsvindt in een bestaande room,
    * dat geen enkele gebruiker twee keer deelneemt aan dezelfde meeting,
    * en dat het aantal participanten de capaciteit van de room niet overschrijdt.
    * @return true als de SystemData valid is.
    * @pre Alle meetings hebben een geldig room-id.
    * @pre Geen enkele gebruiker neemt twee keer deel aan dezelfde meeting.
    * @pre Het aantal participanten overschrijdt de capaciteit van de room niet.
    */
    bool isValid();

    /**
    * @brief Deze functie chrijft een statusrapport van het systeem naar een bestand.
    * @details Het rapport bevat een overzicht van verleden meetings, toekomstige meetings,
    * conflicten tussen meetings, en alle rooms in het systeem.
    * @param filename De naam van het outputbestand.
    * @return true als het bestand succesvol aangemaakt werd, false als het bestand niet geopend kon worden.
    * @see Meeting, Room, Participation
    */
    bool writeStatusReport(const std::string& filename) ;

    /**
    * @brief Deze functie zet een datum van year_month_day formaat om naar een leesbare string.
    * @details Zet een std::chrono::year_month_day om naar formaat "dd/mm/yyyy".
    * @param date De datum in year_month_day formaat.
    * @return Een string met de datum in "dd/mm/yyyy" formaat.
    */
    static string ymd_to_dmy(std::chrono::year_month_day date);

};

#endif