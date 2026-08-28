#include "ConsoleOutputDestination.h"
#include <iostream>

using namespace std;

void ConsoleOutputDestination::write(OutputLevel level, const string& fullMessage) {
    if (level == OutputLevel::ERROR || level == OutputLevel::WARNING) {
        cerr << fullMessage << "\n";
        cerr.flush();
    } else {
        cout << fullMessage << "\n";
        cout.flush();
    }
}
