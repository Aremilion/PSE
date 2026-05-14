#ifndef OUTPUTMANAGER_H
#define OUTPUTMANAGER_H

#include <string>
#include <memory>
#include <vector>

/**
 * @enum OutputLevel
 * @brief Bepaalt het niveau van output (INFO, WARNING, ERROR).
 */
enum class OutputLevel {
    INFO,
    WARNING,
    ERROR
};

/**
 * @enum OutputDestination
 * @brief Bepaalt waar output naartoe gaat.
 */
enum class OutputDestination {
    CONSOLE,   ///< Naar console (cout/cerr)
    FILE,      ///< Naar logbestand
    BOTH       ///< Zowel console als bestand
};

/**
 * @class OutputManager
 * @brief Centraliseert alle output van het systeem met flexibele bestemmingen.
 *
 * OutputManager is een singleton die alle berichten verzamelt en naar
 * configureerbare bestemmingen (console, bestand, etc.) verstuurt.
 * Dit maakt het makkelijk om output om te leiden zonder code aan te passen.
 */
class OutputManager {

public:
    /**
     * @brief Geeft het singleton-exemplaar van OutputManager terug.
     * @return Referentie naar de OutputManager instantie.
     */
    static OutputManager& getInstance();

    /**
     * @brief Stelt de output bestemming in.
     * @param destination Waar output naartoe moet gaan (CONSOLE, FILE, BOTH).
     * @param filename Optionele bestandsnaam (nodig bij FILE of BOTH).
     */
    void setDestination(OutputDestination destination,
                        const std::string& filename = "");

    /**
     * @brief Drukt een online meeting af na verwerking.
     * @param meetingId De identifier van de meeting.
     * @param totalCO2 De totale CO2-uitstoot in grammen.
     */
    void printOnlineMeetingProcessed(const std::string& meetingId, int totalCO2);

    /**
     * @brief Drukt een bericht af dat een fysieke meeting niet kan worden gepland.
     * @param meetingId De identifier van de meeting.
     * @param roomId De identifier van de ruimte.
     */
    void printMeetingCannotBeScheduled(const std::string& meetingId,
                                        const std::string& roomId);

    /**
     * @brief Drukt een bericht af dat een fysieke meeting is gepland.
     * @param meetingId De identifier van de meeting.
     * @param roomId De identifier van de ruimte.
     * @param totalParticipants Het totaal aantal deelnemers.
     * @param internalCount Het aantal interne deelnemers.
     * @param externalCount Het aantal externe deelnemers.
     * @param meetingCO2 De CO2-uitstoot van de meeting zelf.
     * @param cateringCost De cateringkosten (0.0 als geen catering).
     * @param totalCO2 De totale CO2-uitstoot.
     */
    void printPhysicalMeetingScheduled(const std::string& meetingId,
                                        const std::string& roomId,
                                        int totalParticipants,
                                        int internalCount,
                                        int externalCount,
                                        int meetingCO2,
                                        double cateringCost,
                                        int totalCO2);

    /**
     * @brief Drukt een algemeen bericht af.
     * @param level Het output niveau (INFO, WARNING, ERROR).
     * @param message Het bericht.
     */
    void print(OutputLevel level, const std::string& message);

private:
    OutputDestination destination = OutputDestination::CONSOLE;
    std::string logFilename;

    OutputManager() = default;
    ~OutputManager() = default;

    OutputManager(const OutputManager&) = delete;
    OutputManager& operator=(const OutputManager&) = delete;

    /**
     * @brief Schrijft een bericht naar de geconfigureerde bestemmingen.
     * @param level Het output niveau.
     * @param message Het bericht.
     */
    void writeMessage(OutputLevel level, const std::string& message);

    /**
     * @brief Geeft het prefix voor het gegeven niveau.
     * @param level Het output niveau.
     * @return Het prefix string (bijv. "[INFO]", "[ERROR]").
     */
    std::string getLevelPrefix(OutputLevel level) const;
};

#endif