#pragma once

#include "OutputDestinationStrategy.h"
#include "ConsoleOutputDestination.h"
#include "CategorizedMessageLogger.h"

/**
 * @class CategorizedBothOutputDestination
 * @brief Schrijft berichten zowel naar de console als naar per-niveau bestanden.
 *
 * Gebruikt door OutputManager tijdens de release-run: de gebruiker ziet de
 * berichten nog steeds gewoon op de console, maar ze worden daarnaast ook
 * weggeschreven naar de "latest-messages" map, opgesplitst per component en
 * per niveau (info/warning/error).
 */
class CategorizedBothOutputDestination : public OutputDestinationStrategy {
    ConsoleOutputDestination console_;
    CategorizedMessageLogger logger;

public:
    /**
     * @brief Maakt een destination aan die zowel naar console als naar per-niveau bestanden schrijft.
     * @param dir Map waarin de bestanden terechtkomen.
     * @param component Naam van het onderdeel (bestandsprefix), bv. "xmlreader".
     * @pre REQUIRE(!dir.empty(), "CategorizedBothOutputDestination requires a non-empty directory")
     * @pre REQUIRE(!component.empty(), "CategorizedBothOutputDestination requires a non-empty component name")
     */
    CategorizedBothOutputDestination(const std::string& dir, const std::string& component);

    /**
     * @brief Schrijft een reeds geformatteerd bericht weg naar de console én naar het
     *        bestand voor dit niveau.
     * @param level Het output niveau (bepaalt bv. cout vs cerr, en welk bestand).
     * @param fullMessage Het volledige, reeds geformatteerde bericht.
     */
    void write(OutputLevel level, const std::string& fullMessage) override;
};
