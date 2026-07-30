#pragma once

#include "OutputDestinationStrategy.h"

/**
 * @class FileOutputDestination
 * @brief Schrijft berichten naar een logbestand.
 */
class FileOutputDestination : public OutputDestinationStrategy {
    std::string filename;

public:
    explicit FileOutputDestination(std::string filename);

    void write(OutputLevel level, const std::string& fullMessage) override;
};
