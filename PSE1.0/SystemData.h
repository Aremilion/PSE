#ifndef SYSTEMDATA_H
#define SYSTEMDATA_H

#include <vector>
#include <string>
#include "Room.h"
#include "Meeting.h"
#include "Participation.h"
#include "Renovation.h"
#include "Catering.h"

using namespace std;

class Meeting;
class Room;
class Participation;
class Campus;
class Building;
class Renovation;
class Catering;
struct OccupancyRecord ;
struct CateringRecord ;
struct CO2Record;

class SystemData {

private:
    vector<Room> rooms;
    vector<Meeting> meetings;
    vector<Participation> participations;
    vector<Building> buildings;
    vector<Campus> campuses;
    vector<Renovation> renovations;
    vector<Catering> caterings;
    vector<OccupancyRecord> occupancyRecords;
    vector<CateringRecord> cateringRecords;
    vector<CO2Record> co2Records;
    int totalCO2Emissions = 0;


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

    std::vector<Meeting>& getMeetings() { return meetings; }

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
    * @param m een Meeting element aan welke de Participation wordt toegevoegd.
    * @pre SystemData is valid.
    * @post Participation p is toegevoegd aan participations. SystemData blijft valid.
    * @see Participation
    */
    void addParticipation(const Participation& p , Meeting& m);


    /**
     * @brief Deze functie voegt een Campus element toe aan het systeem.
     * @param c een Campus element dat als input waarde van de functie gegeven wordt. Dit is het element dat,
     * indien alle SystemData valid is, wordt toegevoegd aan de vector Campus, bevattende alle campussen die reeds
     * aan het systeem zijn toegevoegd.
     * @pre SystemData is valid.
     * @post Campus c is toegevoegd aan campuses. SystemData blijft valid.
     * @see Campus
     */

    void addCampus(const Campus& c);

    /**
    * @brief Deze functie voegt een Building element toe aan het systeem.
    * @param b een Building element dat als input waarde van de functie gegeven wordt. Dit is het element dat,
    * indien alle SystemData valid is, wordt toegevoegd aan de vector Buildings, bevattende alle Buidlings die reeds
    * aan het systeem zijn toegevoegd.
    * @pre SystemData is valid.
    * @post Building b is toegevoegd aan Buildings. SystemData blijft valid.
    * @see Building
    */

    void addBuilding(const Building& b);

    /**
     * @brief Deze functie voegt een Renovation element toe aan het systeem.
     * @param r een Renovation element dat als input waarde van de functie gegeven wordt. Dit is het element dat,
     * indien alle SystemData valid is, wordt toegevoegd aan de vector Renovation, bevattende alle Renovation die reeds
     * aan het systeem zijn toegevoegd.
     * @pre SystemData is valid.
     * @post Renovation r is toegevoegd aan Renovations. SystemData blijft valid.
     * @see Renovation
     */

    void addRenovation(const Renovation& r);

    /**
 * @brief Deze functie voegt een Catering element toe aan het systeem.
 * @param c een Catering element dat als input waarde van de functie gegeven wordt. Dit is het element dat,
 * indien alle SystemData valid is, wordt toegevoegd aan de vector Caterings, bevattende alle Catering die reeds
 * aan het systeem zijn toegevoegd.
 * @pre SystemData is valid.
 * @post Catering c is toegevoegd aan Caterings. SystemData blijft valid.
 * @see Catering
 */

    void addCatering(const Catering& c , Campus* campus);

    /**
    * @brief Deze functie voegt een Cateringrecord element toe aan het systeem.
    * @param rec een Cateringrecord element dat als input waarde van de functie gegeven wordt. Dit is het element dat,
    * indien alle SystemData valid is, wordt toegevoegd aan de vector Cateringrecords, bevattende alle Cateringrecords die reeds
    * aan het systeem zijn toegevoegd.
    * @pre SystemData is valid.
    * @post Cateringrecord rec is toegevoegd aan Cateringrecords. SystemData blijft valid.
    * @see Catering
    */
    void addCateringRecord(const CateringRecord& rec);

    bool writeCateringFile(const std::string& filename);

    /**
    * @brief Deze functie controleerd of een kamer in renovatie is.
    * @param string RoomId, bevattende de id van een kamer.
    * @param std::chrono::year_month_day date, een datum element. deze zijn beide afkomstig van een meeting.
    * @pre SystemData is valid.
    * @see Renovation
    */
    bool isUnderRenovation(const string& roomId, chrono::year_month_day date) const;

    /**
    * @brief De functie loopt over meetings, schrapt meetings die in gerenoveerde rooms staan of dubbel bezet zijn, bouwt occupancy records op en print
    * @pre SystemData is valid.
    * @post Terminal is gevuld met output.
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
    * @brief Deze functie zoekt een Campus op basis van zijn identifier.
    * @param id De identifier van de te zoeken Campus.
    * @return Een pointer naar de gevonden Campus, of nullptr als er geen Campus met die id bestaat.
    * @see Campus
    */
    Campus* findCampusById(const string& id);

    /**
    * @brief Deze functie zoekt een Campus op basis van zijn naam.
    * @param name De naam van de te zoeken Campus.
    * @return Een pointer naar de gevonden Campus, of nullptr als er geen Campus met die naam bestaat.
    * @see Campus
    */
    Campus* findCampusByName(const string& name);

    /**
* @brief Deze functie zoekt een Catering op basis van zijn Campus.
* @param Campus De identifier van de te zoeken Catering.
* @return Een pointer naar de gevonden Catering, of nullptr als er geen Catering met die campus bestaat.
* @see Catering
*/
    Catering* findCateringByCampus(const Campus& c);

    /**
    * @brief Deze functie zoekt een Building op basis van zijn identifier.
    * @param id De identifier van de te zoeken Building.
    * @return Een pointer naar de gevonden Building, of nullptr als er geen Building met die id bestaat.
    * @see Meeting
    */
    Building* findBuildingById(const string& id);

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


    /**
     * @brief Deze functie berekent en geeft de verhouding tussen de @param room.capacity en @param participations.
     * @details uitgedrukt in %
     * @return een double met het percentage.
     */
    const vector<OccupancyRecord>& getOccupancyRecords() const;

    /**
     * @brief Voegt een CO2Record toe aan het systeem.
     * @pre SystemData is valid.
     * @post Het CO2Record is toegevoegd, totalCO2Emissions is geüpdatet.
     */
    void addCO2Record(const CO2Record& rec);

    /**
     * @brief Geeft alle CO2-records terug.
     */
    const vector<CO2Record>& getCO2Records() const;

    /**
     * @brief Geeft de totale opgetelde CO2-uitstoot (in gram) terug.
     */
    [[nodiscard]] int getTotalCO2Emissions() const;



};


struct OccupancyRecord {
    string meetingId;
    string roomId;
    int participants;
    int capacity;
    chrono::year_month_day date;

    double occupancyRate() const {
        if (capacity == 0) return 0.0;
        return (static_cast<double>(participants) / capacity) * 100.0;
    }

};

struct CateringRecord {
    string meetingId;
    string roomId;
    string campusId;
    int participants;
    int cost ;
    chrono::year_month_day date;

};

struct CO2Record {
    string meetingId;
    string roomId;        //kan ook leeg zijn als online meeting
    bool isOnline;
    int participants;
    int meetingCO2;       //uistoot van meeting zelf
    int cateringCO2;      //uitstoot van catering (0 als niet aanwezig)
    int totalCO2;         //meeting + catering uitstoot
    chrono::year_month_day date;
};

#endif