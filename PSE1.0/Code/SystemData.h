#pragma once

#include <vector>
#include <string>
#include <chrono>
#include <memory>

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
    std::vector<std::unique_ptr<Meeting>> meetings;
    std::vector<Participation> participations;
    std::vector<Catering> caterings;

    std::vector<CO2Record> co2Records;
    std::vector<OccupancyRecord> occupancyRecords;
    std::vector<CateringRecord> cateringRecords;

    int totalCO2Emissions = 0;
    WriteReport writeReport;

    const SystemData* initCheck = nullptr;

public:
    /**
     * @brief Constructor voor SystemData.
     * @details Maakt een leeg en intern consistent systeem aan: geen campussen,
     *          buildings, rooms, meetings, participations, caterings of records.
     * @post ENSURE(properlyConstructed(), "SystemData::SystemData must leave the object properly constructed");
     * @post ENSURE(isValid(), "A newly constructed SystemData should be empty and internally consistent.");
     */
    SystemData();

    /**
     * @brief Copy is niet toegestaan (SystemData bezit meetings via unique_ptr).
     */
    SystemData(const SystemData&) = delete;
    SystemData& operator=(const SystemData&) = delete;

    /**
     * @brief Move-constructor; herstelt de properlyConstructed()-sentinel op de
     *        nieuwe locatie en markeert de bron expliciet als moved-from.
     * @pre REQUIRE(other.properlyConstructed(), "SystemData move constructor requires a properly constructed source object");
     * @post ENSURE(properlyConstructed(), "SystemData::SystemData(SystemData&&) must leave the object properly constructed");
     */
    SystemData(SystemData&& other) noexcept;

    /**
     * @brief Move-assignment; zelfde herstel van de sentinel als de move-constructor.
     * @pre REQUIRE(other.properlyConstructed(), "SystemData move assignment requires a properly constructed source object");
     * @post ENSURE(properlyConstructed(), "SystemData::operator=(SystemData&&) must leave the object properly constructed");
     */
    SystemData& operator=(SystemData&& other) noexcept;

    /**
     * @brief Controleert de interne consistentie van het systeem.
     * @return true als alle data (rooms, meetings, participants) geldig zijn.
     */
    bool isValid() const;

    /**
     * @brief Controleert of de constructor van dit object volledig is doorlopen
     *        (en het dus geen net-verplaatst restje is).
     * @return true indien properly constructed, anders false.
     */
    [[nodiscard]] bool properlyConstructed() const;

    /**
     * @brief Voegt een campus toe aan het systeem.
     * @param c Campus die toegevoegd wordt.
     * @pre REQUIRE(properlyConstructed(), "SystemData::addCampus requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to add a campus");
     * @post ENSURE(properlyConstructed(), "SystemData::addCampus must leave the SystemData object properly constructed");
     * @post ENSURE(isValid(), "SystemData must remain valid after adding a campus");
     * @post ENSURE(findCampusById(c.getIdentifier()) != nullptr, "SystemData::addCampus must result in the campus being findable by its identifier");
     */
    void addCampus(const Campus& c);

    /**
     * @brief Zoekt een campus op basis van ID.
     * @param id Campus identifier.
     * @return Pointer naar Campus of nullptr indien niet gevonden.
     * @pre REQUIRE(properlyConstructed(), "SystemData::findCampusById requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to find a campus by ID");
     */
    Campus* findCampusById(const std::string& id) const;

    /**
     * @brief Zoekt een campus op basis van naam.
     * @param name Campus naam.
     * @return Pointer naar Campus of nullptr.
     * @pre REQUIRE(properlyConstructed(), "SystemData::findCampusByName requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to find a campus by name");
     */
    Campus* findCampusByName(const std::string& name) const;

    /**
     * @brief Voegt een building toe aan het systeem.
     * @param b Building object.
     * @pre REQUIRE(properlyConstructed(), "SystemData::addBuilding requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to add a building");
     * @post ENSURE(properlyConstructed(), "SystemData::addBuilding must leave the SystemData object properly constructed");
     * @post ENSURE(isValid(), "SystemData must remain valid after adding a building");
     * @post ENSURE(findBuildingById(b.getIdentifier()) != nullptr, "SystemData::addBuilding must result in the building being findable by its identifier");
     */
    void addBuilding(const Building& b);

    /**
     * @brief Zoekt building op basis van ID.
     * @param id Building identifier.
     * @return Pointer naar Building of nullptr.
     * @pre REQUIRE(properlyConstructed(), "SystemData::findBuildingById requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to find a building by ID");
     */
    Building* findBuildingById(const std::string& id) const;

    /**
     * @brief Voegt een room toe.
     * @param r Room object.
     * @pre REQUIRE(properlyConstructed(), "SystemData::addRoom requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to add a room");
     * @post ENSURE(properlyConstructed(), "SystemData::addRoom must leave the SystemData object properly constructed");
     * @post ENSURE(isValid(), "SystemData must remain valid after adding a room");
     * @post ENSURE(findRoomById(r.getIdentifier()) != nullptr, "SystemData::addRoom must result in the room being findable by its identifier");
     */
    void addRoom(const Room& r);

    /**
     * @brief Zoekt room op basis van ID.
     * @param id Room identifier.
     * @return Pointer naar Room of nullptr.
     * @pre REQUIRE(properlyConstructed(), "SystemData::findRoomById requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to find a room by ID");
     */
    Room* findRoomById(const std::string& id) const;

    /**
     * @brief Voegt een meeting toe aan het systeem.
     * @param m unique_ptr naar het Meeting object (ownership wordt overgenomen).
     * @pre REQUIRE(m != nullptr, "Meeting pointer cannot be null");
     * @pre REQUIRE(m->isValid(), "Meeting must be valid");
     * @pre REQUIRE(!m->conflictsWith(existing), "Room is already booked on this date"); — voor elke bestaande meeting
     * @pre REQUIRE(properlyConstructed(), "SystemData::addMeeting requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to add a meeting");
     * @post ENSURE(properlyConstructed(), "SystemData::addMeeting must leave the SystemData object properly constructed");
     * @post ENSURE(isValid(), "SystemData must remain valid after adding a meeting");
     * @post ENSURE(findMeetingById(meetingId) != nullptr, "SystemData::addMeeting must result in the meeting being findable by its identifier");
     */
    void addMeeting(std::unique_ptr<Meeting> m);

    /**
     * @brief Zoekt meeting op basis van ID.
     * @param id Meeting identifier.
     * @return Pointer naar Meeting of nullptr.
     * @pre REQUIRE(properlyConstructed(), "SystemData::findMeetingById requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to find a meeting by ID");
     */
    Meeting* findMeetingById(const std::string& id) const;

    /**
     * @brief Controleert of de gegeven meeting conflicteert met een reeds toegevoegde meeting
     *        (zelfde room + datum) — laat XMLReader een conflict gracieus afwijzen in plaats
     *        van via addMeeting's REQUIRE te crashen.
     * @param m De kandidaat-meeting.
     * @return true als er een conflict is met een bestaande meeting.
     * @pre REQUIRE(properlyConstructed(), "SystemData::hasConflictingMeeting requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to check for a conflicting meeting");
     * @pre REQUIRE(m.properlyConstructed(), "SystemData::hasConflictingMeeting requires a properly constructed candidate Meeting");
     * @pre REQUIRE(m.isValid(), "SystemData::hasConflictingMeeting requires a valid candidate Meeting");
     */
    bool hasConflictingMeeting(const Meeting& m) const;

    /**
     * @brief Voegt een participatie toe aan een meeting.
     * @param p Participation object.
     * @param m Meeting waarin de participatie wordt toegevoegd.
     * @pre REQUIRE(properlyConstructed(), "SystemData::addParticipation requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to add a participation");
     * @pre REQUIRE(p.isValid(), "Participation must be valid");
     * @pre REQUIRE(m.getTotalParticipants() + 1 <= room->getCapacity(), "Room capacity exceeded"); — alleen voor fysieke meetings
     * @post ENSURE(properlyConstructed(), "SystemData::addParticipation must leave the SystemData object properly constructed");
     * @post ENSURE(isValid(), "SystemData must remain valid after adding a participation");
     * @post ENSURE(participations.size() == sizeBefore + 1, "SystemData::addParticipation must increase the participations list size by exactly one");
     */
    void addParticipation(const Participation& p, Meeting& m);

    /**
     * @brief Voegt catering toe aan een campus.
     * @param c Catering object.
     * @param campus Pointer naar bestaande campus.
     * @pre REQUIRE(properlyConstructed(), "SystemData::addCatering requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to add catering");
     * @pre REQUIRE(campus != nullptr, "Campus cannot be null");
     * @post ENSURE(properlyConstructed(), "SystemData::addCatering must leave the SystemData object properly constructed");
     * @post ENSURE(isValid(), "SystemData must remain valid after adding catering");
     * @post ENSURE(findCateringByCampus(*campus) != nullptr, "SystemData::addCatering must result in the catering being findable by its campus");
     */
    void addCatering(const Catering& c, Campus* campus);

    /**
     * @brief Zoekt catering op basis van campus.
     * @param c Campus object.
     * @pre REQUIRE(properlyConstructed(), "SystemData::findCateringByCampus requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to find catering by campus");
     */
    Catering* findCateringByCampus(const Campus& c) const;

    /**
     * @brief Zoekt catering op basis van room ID.
     * @param roomId string room-identifier.
     * @pre REQUIRE(properlyConstructed(), "SystemData::findCateringByRoom requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to find catering by room");
     */
    Catering* findCateringByRoom(const std::string& roomId) const;

    /**
     * @brief Voegt renovatie toe aan een room.
     * @param r Renovation object.
     * @pre REQUIRE(properlyConstructed(), "SystemData::addRenovation requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to add a renovation");
     * @pre REQUIRE(room != nullptr, "Room must exist") — room opgezocht via r.getRoomId();
     * @post ENSURE(properlyConstructed(), "SystemData::addRenovation must leave the SystemData object properly constructed");
     * @post ENSURE(isValid(), "SystemData must remain valid after adding a renovation");
     * @post ENSURE(room->isUnderRenovation(r.getStartDate()), "SystemData::addRenovation must result in the room being under renovation on the renovation's start date");
     */
    void addRenovation(const Renovation& r);

    /**
     * @brief Verwerkt alle meetings (planning + CO2 berekening).
     * @param out OutputWriter voor proceslogging.
     * @pre REQUIRE(properlyConstructed(), "SystemData::processMeetings requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "Vectordata should be valid before processing.");
     * @pre REQUIRE(out != nullptr, "OutputWriter cannot be null");
     * @post ENSURE(properlyConstructed(), "SystemData::processMeetings must leave the SystemData object properly constructed");
     * @post ENSURE(isValid(), "SystemData must remain valid after processing all meetings");
     */
    void processMeetings(OutputWriter* out);

    /**
     * @brief Voegt CO2 record toe.
     * @param rec CO2Record dat opgeslagen wordt.
     * @pre REQUIRE(properlyConstructed(), "SystemData::addCO2Record requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to add a CO2 record");
     * @post ENSURE(properlyConstructed(), "SystemData::addCO2Record must leave the SystemData object properly constructed");
     * @post ENSURE(isValid(), "SystemData must remain valid after adding a CO2 record");
     * @post ENSURE(totalCO2Emissions == totalBefore + rec.totalCO2, "SystemData::addCO2Record must increase totalCO2Emissions by exactly the record's totalCO2 value");
     */
    void addCO2Record(const CO2Record& rec);

    /**
     * @return Alle CO2 records.
     * @pre REQUIRE(properlyConstructed(), "SystemData::getCO2Records requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to get its CO2 records");
     */
    const std::vector<CO2Record>& getCO2Records() const;
    /**
 * @return Alle Catering records.
 * @pre REQUIRE(properlyConstructed(), "SystemData::getCateringRecords requires a properly constructed SystemData object");
 * @pre REQUIRE(isValid(), "SystemData must be valid to get its catering records");
 */
    const std::vector<CateringRecord>& getCateringRecords() const;

    /**
     * @return Totale CO2 uitstoot van alle meetings.
     * @pre REQUIRE(properlyConstructed(), "SystemData::getTotalCO2Emissions requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to get its total CO2 emissions");
     */
    int getTotalCO2Emissions() const;

    /**
     * @brief Voegt occupancy record toe.
     * @param rec Occupancyrecord dat toegevoegd wordt.
     * @pre REQUIRE(properlyConstructed(), "SystemData::addOccupancyRecord requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to add an occupancy record");
     * @post ENSURE(properlyConstructed(), "SystemData::addOccupancyRecord must leave the SystemData object properly constructed");
     * @post ENSURE(isValid(), "SystemData must remain valid after adding an occupancy record");
     * @post ENSURE(occupancyRecords.size() == sizeBefore + 1, "SystemData::addOccupancyRecord must increase occupancyRecords size by exactly one");
     */
    void addOccupancyRecord(const OccupancyRecord& rec);

    /**
     * @return Alle occupancy records.
     * @pre REQUIRE(properlyConstructed(), "SystemData::getOccupancyRecords requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to get its occupancy records");
     */
    const std::vector<OccupancyRecord>& getOccupancyRecords() const;

    /**
 * @return Alle occupancy rate van 1 meeting.
 * @param m een meeting object vanwelke de ratio berekent word.
 * @pre REQUIRE(properlyConstructed(), "SystemData::getOccupancyRate requires a properly constructed SystemData object");
 * @pre REQUIRE(isValid(), "SystemData must be valid to compute an occupancy rate");
 * @pre REQUIRE(m.getRoom() != nullptr, "SystemData::getOccupancyRate requires a meeting with a non-null room; online meetings have no occupancy rate");
 */
    double getOccupancyRate(const Meeting& m) const;

    /**
     * @brief Voegt catering record toe.
     * @param rec Cateringrecord dat toegevoegd wordt.
     * @pre REQUIRE(properlyConstructed(), "SystemData::addCateringRecord requires a properly constructed SystemData object");
     * @pre REQUIRE(isValid(), "SystemData must be valid to add a catering record");
     * @post ENSURE(properlyConstructed(), "SystemData::addCateringRecord must leave the SystemData object properly constructed");
     * @post ENSURE(isValid(), "SystemData must remain valid after adding a catering record");
     * @post ENSURE(cateringRecords.size() == sizeBefore + 1, "SystemData::addCateringRecord must increase cateringRecords size by exactly one");
     */
    void addCateringRecord(const CateringRecord& rec);

    /**
     * @brief Schrijft statusrapport via de meegegeven writer.
     * @param output Niet-null pointer naar de gewenste OutputWriter.
     * @return true indien output niet null is.
     * @pre REQUIRE(output != nullptr, "OutputWriter cannot be null");
     */
    bool writeStatusReport(OutputWriter* output);

    /**
     * @brief Schrijft cateringdata via de meegegeven writer.
     * @param output Niet-null pointer naar de gewenste OutputWriter.
     * @return true indien output niet null is.
     * @pre REQUIRE(output != nullptr, "OutputWriter cannot be null");
     */
    bool writeCateringFile(OutputWriter* output);

    /**
     * @brief Schrijft CO2-data via de meegegeven writer.
     * @param output Niet-null pointer naar de gewenste OutputWriter.
     * @return true indien output niet null is.
     * @pre REQUIRE(output != nullptr, "OutputWriter cannot be null");
     */
    bool writeCO2File(OutputWriter* output);
};
