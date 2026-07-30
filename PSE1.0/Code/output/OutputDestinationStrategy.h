#pragma once
#include <string>
#include "OutputWriter.h"   // for OutputLevel

/**
 * @class OutputDestinationStrategy
 * @brief Abstracte bestemming voor een reeds geformatteerd logbericht.
 *
 * OutputManager formatteert het bericht (prefix + tekst) zelf; de strategie
 * bepaalt enkel WAAR dat bericht naartoe geschreven wordt.
 */
class OutputDestinationStrategy {
public:
    virtual ~OutputDestinationStrategy() = default;

    /**
     * @brief Schrijft een reeds geformatteerd bericht naar deze bestemming.
     * @param level Het output niveau (bepaalt bv. cout vs cerr voor console).
     * @param fullMessage Het volledige, reeds geformatteerde bericht.
     */
    virtual void write(OutputLevel level, const std::string& fullMessage) = 0;
};
