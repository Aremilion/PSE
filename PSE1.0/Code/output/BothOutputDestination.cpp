#include "BothOutputDestination.h"

BothOutputDestination::BothOutputDestination(std::string filename)
    : file_(std::move(filename)) {}

void BothOutputDestination::write(OutputLevel level, const std::string& fullMessage) {
    console_.write(level, fullMessage);
    file_.write(level, fullMessage);
}
