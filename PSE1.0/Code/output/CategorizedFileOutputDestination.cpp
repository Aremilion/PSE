#include "CategorizedFileOutputDestination.h"
#include "DesignByContract.h"

CategorizedFileOutputDestination::CategorizedFileOutputDestination(const std::string& dir, const std::string& component)
    : logger(dir, component) {
    REQUIRE(!dir.empty(), "CategorizedFileOutputDestination requires a non-empty directory");
    REQUIRE(!component.empty(), "CategorizedFileOutputDestination requires a non-empty component name");
}

void CategorizedFileOutputDestination::write(OutputLevel level, const std::string& fullMessage) {
    logger.log(level, fullMessage);
}
