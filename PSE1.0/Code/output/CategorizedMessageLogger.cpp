#include "CategorizedMessageLogger.h"
#include "DesignByContract.h"

#include <filesystem>
#include <fstream>

using namespace std;

namespace {
    string pathFor(const string& dir, const string& component, const string& suffix) {
        return dir + component + "_" + suffix + ".txt";
    }
}

CategorizedMessageLogger::CategorizedMessageLogger(const string& dir, const string& component)
    : infoPath(pathFor(dir, component, "info")),
      warningPath(pathFor(dir, component, "warning")),
      errorPath(pathFor(dir, component, "error")) {
    REQUIRE(!dir.empty(), "CategorizedMessageLogger requires a non-empty directory");
    REQUIRE(!component.empty(), "CategorizedMessageLogger requires a non-empty component name");

    filesystem::create_directories(dir);

    ENSURE(!infoPath.empty() && !warningPath.empty() && !errorPath.empty(),
           "CategorizedMessageLogger must have non-empty file paths after construction.");
}

void CategorizedMessageLogger::log(OutputLevel level, const string& fullMessage) const {
    const string& path = (level == OutputLevel::WARNING) ? warningPath
                        : (level == OutputLevel::ERROR)   ? errorPath
                                                           : infoPath;

    ofstream out(path, ios::app);
    if (out.is_open()) {
        out << fullMessage << "\n";
        out.flush();
        out.close();
    }
}

void CategorizedMessageLogger::resetFiles(const string& dir, const string& component) {
    REQUIRE(!dir.empty(), "CategorizedMessageLogger::resetFiles requires a non-empty directory");
    REQUIRE(!component.empty(), "CategorizedMessageLogger::resetFiles requires a non-empty component name");

    filesystem::create_directories(dir);
    for (const char* suffix : {"info", "warning", "error"}) {
        ofstream(pathFor(dir, component, suffix), ios::trunc);
    }
}
