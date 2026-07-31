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
     * @post Het aangemaakte SystemData-object moet valid zijn.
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
     * @pre REQUIRE(other.properlyConstructed(), "...")
     * @post ENSURE(properlyConstructed(), "...")
     */
    SystemData(SystemData&& other) noexcept;

    /**
     * @brief Move-assignment; zelfde herstel van de sentinel als de move-constructor.
     * @pre REQUIRE(other.properlyConstructed(), "...")
     * @post ENSURE(properlyConstructed(), "...")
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
     * @param m unique_ptr naar het Meeting object (ownership wordt overgenomen).
     * @pre REQUIRE(m != nullptr, "Meeting pointer cannot be null")
     * @pre REQUIRE(m->isValid(), "Meeting must be valid")
     * @pre REQUIRE(!m->conflictsWith(existing), "Room is already booked on this date") — voor elke bestaande meeting
     * @pre REQUIRE(properlyConstructed(), "SystemData::addMeeting requires a properly constructed SystemData object")
     * @pre REQUIRE(isValid(), "SystemData must be valid to add a meeting")
     */
    void addMeeting(std::unique_ptr<Meeting> m);

    /**
     * @brief Zoekt meeting op basis van ID.
     * @param id Meeting identifier.
     * @return Pointer naar Meeting of nullptr.
     */
    Meeting* findMeetingById(const std::string& id) const;

    /**
     * @brief Controleert of de gegeven meeting conflicteert met een reeds toegevoegde meeting
     *        (zelfde room + datum) — laat XMLReader een conflict gracieus afwijzen in plaats
     *        van via addMeeting's REQUIRE te crashen.
     * @param m De kandidaat-meeting.
     * @return true als er een conflict is met een bestaande meeting.
     */
    bool hasConflictingMeeting(const Meeting& m) const;

    /**
     * @brief Voegt een participatie toe aan een meeting.
     * @param p Participation object.
     * @param m Meeting waarin de participatie wordt toegevoegd.
     * @pre REQUIRE(p.isValid(), "Participation must be valid")
     * @pre REQUIRE(m.getTotalParticipants() + 1 <= room->getCapacity(), "Room capacity exceeded") — alleen voor fysieke meetings
     */
    void addParticipation(const Participation& p, Meeting& m);

    /**
     * @brief Voegt catering toe aan een campus.
     * @param c Catering object.
     * @param campus Pointer naar bestaande campus.
     * @pre REQUIRE(campus != nullptr, "Campus cannot be null")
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
     * @pre REQUIRE(room != nullptr, "Room must exist") — room opgezocht via r.getRoomId()
     */
    void addRenovation(const Renovation& r);

    /**
     * @brief Verwerkt alle meetings (planning + CO2 berekening).
     * @param out OutputWriter voor proceslogging.
     * @pre REQUIRE(properlyConstructed(), "SystemData::processMeetings requires a properly constructed SystemData object")
     * @pre REQUIRE(isValid(), "Vectordata should be valid before processing.")
     * @pre REQUIRE(out != nullptr, "OutputWriter cannot be null")
     */
    void processMeetings(OutputWriter* out);

    /**
     * @brief Voegt CO2 record toe.
     * @param rec CO2Record dat opgeslagen wordt.
     * @pre REQUIRE(properlyConstructed(), "SystemData::addCO2Record requires a properly constructed SystemData object")
     * @pre REQUIRE(isValid(), "SystemData must be valid to add a CO2 record")
     * @post ENSURE(properlyConstructed(), "SystemData::addCO2Record must leave the SystemData object properly constructed")
     * @post ENSURE(isValid(), "SystemData must remain valid after adding a CO2 record")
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
     * @pre REQUIRE(properlyConstructed(), "SystemData::addOccupancyRecord requires a properly constructed SystemData object")
     * @pre REQUIRE(isValid(), "SystemData must be valid to add an occupancy record")
     * @post ENSURE(properlyConstructed(), "SystemData::addOccupancyRecord must leave the SystemData object properly constructed")
     * @post ENSURE(isValid(), "SystemData must remain valid after adding an occupancy record")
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
    double getOccupancyRate(const Meeting& m) const;

    /**
     * @brief Voegt catering record toe.
     * @param rec Cateringrecord dat toegevoegd wordt.
     * @pre REQUIRE(properlyConstructed(), "SystemData::addCateringRecord requires a properly constructed SystemData object")
     * @pre REQUIRE(isValid(), "SystemData must be valid to add a catering record")
     * @post ENSURE(properlyConstructed(), "SystemData::addCateringRecord must leave the SystemData object properly constructed")
     * @post ENSURE(isValid(), "SystemData must remain valid after adding a catering record")
     */
    void addCateringRecord(const CateringRecord& rec);

    /**
     * @brief Schrijft statusrapport via de meegegeven writer.
     * @param output Niet-null pointer naar de gewenste OutputWriter.
     * @return true indien output niet null is.
     * @pre REQUIRE(output != nullptr, "OutputWriter cannot be null")
     */
    bool writeStatusReport(OutputWriter* output);

    /**
     * @brief Schrijft cateringdata via de meegegeven writer.
     * @param output Niet-null pointer naar de gewenste OutputWriter.
     * @return true indien output niet null is.
     * @pre REQUIRE(output != nullptr, "OutputWriter cannot be null")
     */
    bool writeCateringFile(OutputWriter* output);

    /**
     * @brief Schrijft CO2-data via de meegegeven writer.
     * @param output Niet-null pointer naar de gewenste OutputWriter.
     * @return true indien output niet null is.
     * @pre REQUIRE(output != nullptr, "OutputWriter cannot be null")
     */
    bool writeCO2File(OutputWriter* output);
};
