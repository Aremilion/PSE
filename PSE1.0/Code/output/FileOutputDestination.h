#pragma once

#include "OutputDestinationStrategy.h"

/**
 * @class FileOutputDestination
 * @brief Schrijft berichten naar een logbestand.
 */
class FileOutputDestination : public OutputDestinationStrategy {
    std::string filename;

public:
    /**
     * @brief Maakt een FileOutputDestination aan die naar het opgegeven bestand schrijft.
     * @param filename Pad naar het doelbestand.
     * @pre REQUIRE(!filename.empty(), "FileOutputDestination::FileOutputDestination requires a non-empty filename")
     */
    explicit FileOutputDestination(std::string filename);

    void write(OutputLevel level, const std::string& fullMessage) override;
};
