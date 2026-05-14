#pragma once

#include <vector>
#include <string>
#include <chrono>

#include "Campus.h"
#include "Building.h"
#include "Room.h"
#include "Meeting.h"
#include "Participation.h"
#include "Catering.h"
#include "Renovation.h"
#include "CO2Record.h"
#include "OccupancyRecord.h"
#include "CateringRecord.h"
#include "WriteReport.h"

class SystemData {
private:
    std::vector<Campus> campuses;
    std::vector<Building> buildings;
    std::vector<Room> rooms;
    std::vector<Meeting> meetings;
    std::vector<Participation> participations;
    std::vector<Catering> caterings;

    std::vector<CO2Record> co2Records;
    std::vector<OccupancyRecord> occupancyRecords;
    std::vector<CateringRecord> cateringRecords;

    int totalCO2Emissions = 0;
    WriteReport writeReport;

public:
    /**
     * @brief Controleert de interne consistentie van het systeem.
     * @return true als alle data (rooms, meetings, participants) geldig zijn.
     */
    bool isValid() const;

    /**
     * @brief Voegt een campus toe aan het systeem.
     * @param c Campus die toegevoegd wordt.
     */
    void addCampus(const Campus& c);

    /**
     * @brief Zoekt een campus op basis van ID.
     * @param id Campus identifier.
     * @return Pointer naar Campus of nullptr indien niet gevonden.
     */
    Campus* findCampusById(const std::string& id) const;

    /**
     * @brief Zoekt een campus op basis van naam.
     * @param name Campus naam.
     * @return Pointer naar Campus of nullptr.
     */
    Campus* findCampusByName(const std::string& name) const;

    /**
     * @brief Voegt een building toe aan het systeem.
     * @param b Building object.
     */
    void addBuilding(const Building& b);

    /**
     * @brief Zoekt building op basis van ID.
     * @param id Building identifier.
     * @return Pointer naar Building of nullptr.
     */
    Building* findBuildingById(const std::string& id) const;

    /**
     * @brief Voegt een room toe.
     * @param r Room object.
     */
    void addRoom(const Room& r);

    /**
     * @brief Zoekt room op basis van ID.
     * @param id Room identifier.
     * @return Pointer naar Room of nullptr.
     */
    Room* findRoomById(const std::string& id) const;

    /**
     * @brief Voegt een meeting toe aan het systeem.
     * @param m Meeting object.
     */
    void addMeeting(const Meeting& m);

    /**
     * @brief Zoekt meeting op basis van ID.
     * @param id Meeting identifier.
     * @return Pointer naar Meeting of nullptr.
     */
    Meeting* findMeetingById(const std::string& id) const;

    /**
     * @brief Voegt een participatie toe aan een meeting.
     * @param p Participation object.
     * @param m Meeting waarin de participatie wordt toegevoegd.
     */
    void addParticipation(const Participation& p, Meeting& m);

    /**
     * @brief Voegt catering toe aan een campus.
     * @param c Catering object.
     * @param campus Pointer naar bestaande campus.
     */
    void addCatering(const Catering& c, Campus* campus);

    /**
     * @brief Zoekt catering op basis van campus.
     * @param c Campus object.
     */
    Catering* findCateringByCampus(const Campus& c) const;

    /**
     * @brief Zoekt catering op basis van room ID.
     * @param roomId string room-identifier.
     */
    Catering* findCateringByRoom(const std::string& roomId) const;

    /**
     * @brief Voegt renovatie toe aan een room.
     * @param r Renovation object.
     */
    void addRenovation(const Renovation& r);

    /**
     * @brief Verwerkt alle meetings (planning + CO2 berekening).
     */
    void processMeetings();

    /**
     * @brief Voegt CO2 record toe.
     * @param rec CO2Record dat opgeslagen wordt.
     */
    void addCO2Record(const CO2Record& rec);

    /**
     * @return Alle CO2 records.
     */
    const std::vector<CO2Record>& getCO2Records() const;
    /**
 * @return Alle Catering records.
 */
    const std::vector<CateringRecord>& getCateringRecords() const;

    /**
     * @return Totale CO2 uitstoot van alle meetings.
     */
    int getTotalCO2Emissions() const;

    /**
     * @brief Voegt occupancy record toe.
     * @param rec Occupancyrecord dat toegevoegd wordt.
     */
    void addOccupancyRecord(const OccupancyRecord& rec);

    /**
     * @return Alle occupancy records.
     */
    const std::vector<OccupancyRecord>& getOccupancyRecords() const;

    /**
 * @return Alle occupancy rate van 1 meeting.
 * @param m een meeting object vanwelke de ratio berekent word.
 */
    double getOccupancyRate( Meeting m) const;

    /**
     * @brief Voegt catering record toe.
     * @param rec Cateringrecord dat toegevoegd wordt.
     */
    void addCateringRecord(const CateringRecord& rec);

    /**
     * @brief Schrijft statusrapport naar bestand.
     * @param filename Outputbestand.
     * @param format OutputFormat , het format waarin de output weergegeven is.
     * @return true indien succesvol geschreven.
     */
    bool writeStatusReport(const std::string& filename, OutputFormat format = OutputFormat::TXT);

    /**
     * @brief Schrijft cateringdata naar bestand.
     * @param filename Outputbestand.
     * @return true indien succesvol geschreven.
     * @param format OutputFormat , het format waarin de output weergegeven is.
     */
    bool writeCateringFile(const std::string& filename, OutputFormat format = OutputFormat::TXT);

    /**
 * @brief Schrijft CO2 data naar bestand.
 * @param filename Outputbestand.
 * @param format OutputFormat , het format waarin de output weergegeven is.
 * @return true indien succesvol geschreven.
 */
    bool writeCO2File(const string& filename, OutputFormat format = OutputFormat::TXT);
};
