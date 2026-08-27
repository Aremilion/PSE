#pragma once

#include "OutputDestinationStrategy.h"
#include "CategorizedMessageLogger.h"

/**
 * @class CategorizedFileOutputDestination
 * @brief Schrijft berichten enkel weg naar per-niveau bestanden (geen console).
 *
 * Gebruikt door OutputManager wanneer er geen console-output gewenst is
 * (bv. tijdens de debug/test-run), maar de berichten wel ergens nagekeken
 * moeten kunnen worden — namelijk in de "latest-messages" map, opgesplitst
 * per component en per niveau (info/warning/error).
 */
class CategorizedFileOutputDestination : public OutputDestinationStrategy {
    CategorizedMessageLogger logger;

public:
    /**
     * @brief Maakt een destination aan die enkel naar per-niveau bestanden schrijft.
     * @param dir Map waarin de bestanden terechtkomen.
     * @param component Naam van het onderdeel (bestandsprefix), bv. "xmlreader".
     * @pre REQUIRE(!dir.empty(), "CategorizedFileOutputDestination requires a non-empty directory")
     * @pre REQUIRE(!component.empty(), "CategorizedFileOutputDestination requires a non-empty component name")
     */
    CategorizedFileOutputDestination(const std::string& dir, const std::string& component);

    /**
     * @brief Schrijft een reeds geformatteerd bericht weg naar het bestand voor dit niveau.
     * @param level Het output niveau (bepaalt welk bestand: info/warning/error).
     * @param fullMessage Het volledige, reeds geformatteerde bericht.
     */
    void write(OutputLevel level, const std::string& fullMessage) override;
};
