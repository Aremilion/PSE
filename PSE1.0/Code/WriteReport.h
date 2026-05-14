#ifndef PSE1_0_REPORTGENERATOR_H
#define PSE1_0_REPORTGENERATOR_H

#include <string>
#include <vector>
#include <fstream>
#include <chrono>
#include "CO2Record.h"
#include "CateringRecord.h"

class Meeting;
class Room;

/**
 * @enum OutputFormat
 * @brief Bepaalt het uitvoerformaat van een rapport.
 */
enum class OutputFormat { TXT, HTML, JSON };

/**
 * @class WriteReport
 * @brief Genereert rapportages in TXT, HTML of JSON formaat.
 */
class WriteReport {
public:

    /**
     * @brief Controleert of de bestandsnaam geldig is.
     * @return true als filename niet leeg is.
     */
    bool isValid(const std::string& filename) const;

    /**
     * @brief Schrijft een statusrapport.
     * @param filename Doelbestand.
     * @param meetings Alle meetings.
     * @param rooms Alle rooms.
     * @param co2Records Alle CO2-records.
     * @param format Uitvoerformaat (standaard TXT).
     * @return true als succesvol.
     */
    bool writeStatusReport(const std::string& filename,
                           const std::vector<Meeting>& meetings,
                           const std::vector<Room>& rooms,
                           const std::vector<CO2Record>& co2Records,
                           OutputFormat format = OutputFormat::TXT) const;

    /**
     * @brief Schrijft een CO2-rapport.
     * @param filename Doelbestand.
     * @param co2Records Alle CO2-records.
     * @param format Uitvoerformaat (standaard TXT).
     * @return true als succesvol.
     */
    bool writeCO2Report(const std::string& filename,
                        const std::vector<CO2Record>& co2Records,
                        OutputFormat format = OutputFormat::TXT) const;

    /**
     * @brief Schrijft een cateringrapport.
     * @param filename Doelbestand.
     * @param cateringRecords Alle catering-records.
     * @param format Uitvoerformaat (standaard TXT).
     * @return true als succesvol.
     */
    bool writeCateringReport(const std::string& filename,
                             const std::vector<CateringRecord>& cateringRecords,
                             OutputFormat format = OutputFormat::TXT) const;

private:
    /** @brief Escapet speciale tekens in een string voor gebruik in JSON-waarden. */
    static std::string jsonEscape(const std::string& s);

    /** @brief Converteert een year_month_day naar ISO-8601 formaat (yyyy-mm-dd). */
    static std::string isoDate(std::chrono::year_month_day ymd);

    /** @brief Schrijft het statusrapport in TXT-formaat naar de gegeven stream. */
    void writeStatusTXT     (std::ofstream& out, const std::vector<Meeting>& meetings,
                             const std::vector<Room>& rooms,
                             const std::vector<CO2Record>& co2Records) const;

    /** @brief Schrijft het statusrapport in HTML-formaat naar de gegeven stream. */
    void writeStatusHTML    (std::ofstream& out, const std::vector<Meeting>& meetings,
                             const std::vector<Room>& rooms,
                             const std::vector<CO2Record>& co2Records) const;

    /** @brief Schrijft het statusrapport in JSON-formaat naar de gegeven stream. */
    void writeStatusJSON    (std::ofstream& out, const std::vector<Meeting>& meetings,
                             const std::vector<Room>& rooms,
                             const std::vector<CO2Record>& co2Records) const;

    /** @brief Schrijft het CO2-rapport in TXT-formaat naar de gegeven stream. */
    void writeCO2TXT        (std::ofstream& out, const std::vector<CO2Record>& co2Records) const;

    /** @brief Schrijft het CO2-rapport in HTML-formaat naar de gegeven stream. */
    void writeCO2HTML       (std::ofstream& out, const std::vector<CO2Record>& co2Records) const;

    /** @brief Schrijft het CO2-rapport in JSON-formaat naar de gegeven stream. */
    void writeCO2JSON       (std::ofstream& out, const std::vector<CO2Record>& co2Records) const;

    /** @brief Schrijft het cateringrapport in TXT-formaat naar de gegeven stream. */
    void writeCateringTXT   (std::ofstream& out, const std::vector<CateringRecord>& records) const;

    /** @brief Schrijft het cateringrapport in HTML-formaat naar de gegeven stream. */
    void writeCateringHTML  (std::ofstream& out, const std::vector<CateringRecord>& records) const;

    /** @brief Schrijft het cateringrapport in JSON-formaat naar de gegeven stream. */
    void writeCateringJSON  (std::ofstream& out, const std::vector<CateringRecord>& records) const;
};

#endif //PSE1_0_REPORTGENERATOR_H
