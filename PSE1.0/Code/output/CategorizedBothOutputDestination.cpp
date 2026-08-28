#include "CategorizedBothOutputDestination.h"
#include "DesignByContract.h"

CategorizedBothOutputDestination::CategorizedBothOutputDestination(const std::string& dir, const std::string& component)
    : logger(dir, component) {
    REQUIRE(!dir.empty(), "CategorizedBothOutputDestination requires a non-empty directory");
    REQUIRE(!component.empty(), "CategorizedBothOutputDestination requires a non-empty component name");
}

void CategorizedBothOutputDestination::write(OutputLevel level, const std::string& fullMessage) {
    console_.write(level, fullMessage);
    logger.log(level, fullMessage);
}
