#ifndef PSE1_0_REPORTGENERATOR_H
#define PSE1_0_REPORTGENERATOR_H

#include <string>
#include <vector>
#include "CO2Record.h"
#include "CateringRecord.h"

class Meeting;
class Room;

/**
 * @class ReportGenerator
 * @brief Genereert rapportages uit records en entities.
 * 
 * Deze klasse is verantwoordelijk voor het formatteren en schrijven van
 * rapportages naar bestanden. Het scheidt rapportage-logica van data-beheer.
 */
class WriteReport {
public:

    /**
 * @brief Controleert de interne consistentie van het outputsysteem.
 * @return true als alle data geldig zijn.
 */
    bool isValid(const std::string& filename)const ;


    /**
     * Schrijft een status-rapport naar bestand
     * @param filename Doelbestand
     * @param meetings Alle meetings
     * @param rooms Alle rooms
     * @param co2Records Alle CO2-records
     * @return true als succesvol, false als fout
     */
    bool writeStatusReport(const std::string& filename,
                           const std::vector<Meeting>& meetings,
                           const std::vector<Room>& rooms,
                           const std::vector<CO2Record>& co2Records) const;

    /**
     * Schrijft een CO2-rapport naar bestand
     * @param filename Doelbestand
     * @param co2Records Alle CO2-records
     * @return true als succesvol, false als fout
     */
    bool writeCO2Report(const std::string& filename,
                        const std::vector<CO2Record>& co2Records) const;

    /**
     * Schrijft een catering-rapport naar bestand
     * @param filename Doelbestand
     * @param cateringRecords Alle catering-records
     * @return true als succesvol, false als fout
     */
    bool writeCateringReport(const std::string& filename,
                             const std::vector<CateringRecord>& cateringRecords) const;
};

#endif //PSE1_0_REPORTGENERATOR_H