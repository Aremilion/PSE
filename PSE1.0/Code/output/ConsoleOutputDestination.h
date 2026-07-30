#pragma once

#include "OutputDestinationStrategy.h"

/**
 * @class ConsoleOutputDestination
 * @brief Schrijft berichten naar de console (cout/cerr).
 */
class ConsoleOutputDestination : public OutputDestinationStrategy {
public:
    void write(OutputLevel level, const std::string& fullMessage) override;
};
