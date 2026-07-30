#pragma once
#include "OutputDestinationStrategy.h"
#include "ConsoleOutputDestination.h"
#include "FileOutputDestination.h"

/**
 * @class BothOutputDestination
 * @brief Schrijft berichten zowel naar console als naar bestand.
 *
 * Samenstelling van een ConsoleOutputDestination en een FileOutputDestination,
 * geen aparte derde implementatie.
 */
class BothOutputDestination : public OutputDestinationStrategy {
    ConsoleOutputDestination console_;
    FileOutputDestination file_;
public:
    explicit BothOutputDestination(std::string filename);
    void write(OutputLevel level, const std::string& fullMessage) override;
};
