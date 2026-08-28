#pragma once

#include <string>
#include "OutputWriter.h"   // for OutputLevel

/**
 * @class CategorizedMessageLogger
 * @brief Schrijft berichten weg naar per-niveau bestanden voor één component.
 *
 * Voor een component (bv. "xmlreader" of "meetings") worden drie bestanden
 * bijgehouden in een gegeven map: <component>_info.txt, <component>_warning.txt
 * en <component>_error.txt.
 *
 * Meerdere instanties voor hetzelfde (dir, component) mogen naast elkaar bestaan
 * (bv. omdat een testfixture telkens een nieuwe destination/writer aanmaakt) —
 * de constructor zelf maakt de bestanden niet leeg, enkel resetFiles() doet dat.
 * Zo kan resetFiles() één keer bij het opstarten van het programma opgeroepen
 * worden ("laatste run"), terwijl er nadien probleemloos aangevuld wordt.
 */
class CategorizedMessageLogger {
    std::string infoPath;
    std::string warningPath;
    std::string errorPath;

public:
    /**
     * @brief Maakt een logger aan voor het gegeven component in de gegeven map.
     * @param dir Map waarin de bestanden terechtkomen (wordt aangemaakt indien nodig).
     * @param component Naam van het onderdeel, gebruikt als bestandsprefix.
     * @pre REQUIRE(!dir.empty(), "CategorizedMessageLogger requires a non-empty directory")
     * @pre REQUIRE(!component.empty(), "CategorizedMessageLogger requires a non-empty component name")
     * @post De drie bestandspaden (info/warning/error) zijn opgebouwd en niet leeg.
     *     ENSURE(!infoPath.empty() && !warningPath.empty() && !errorPath.empty(), "CategorizedMessageLogger must have non-empty file paths after construction.");
     */
    CategorizedMessageLogger(const std::string& dir, const std::string& component);

    /**
     * @brief Schrijft een reeds geformatteerd bericht naar het bestand dat bij het niveau hoort.
     * @param level Het output niveau (bepaalt welk bestand: info/warning/error).
     * @param fullMessage Het volledige, reeds geformatteerde bericht.
     */
    void log(OutputLevel level, const std::string& fullMessage) const;

    /**
     * @brief Maakt de drie bestanden voor dit component leeg (bedoeld om één keer per
     *        programma-run opgeroepen te worden, zodat enkel de laatste run overblijft).
     * @param dir Map waarin de bestanden staan (wordt aangemaakt indien nodig).
     * @param component Naam van het onderdeel, gebruikt als bestandsprefix.
     * @pre REQUIRE(!dir.empty(), "CategorizedMessageLogger::resetFiles requires a non-empty directory")
     * @pre REQUIRE(!component.empty(), "CategorizedMessageLogger::resetFiles requires a non-empty component name")
     */
    static void resetFiles(const std::string& dir, const std::string& component);
};
