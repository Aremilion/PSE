#pragma once

#include <string>

namespace OutputPaths {
    inline const std::string RELEASE_OUTPUT_DIR       = "../releaseOutput/";
    inline const std::string TEST_ACTUAL_OUTPUT_DIR    = "../tests/actualOutput/";
    inline const std::string TEST_EXPECTED_OUTPUT_DIR  = "../tests/expectedOutput/";

    // Map met de proceslogging van de laatste run (debug of release), opgesplitst
    // per component (bv. "xmlreader", "meetings") en per niveau (info/warning/error).
    inline const std::string LATEST_MESSAGES_DIR       = "../latest-messages/";
}
