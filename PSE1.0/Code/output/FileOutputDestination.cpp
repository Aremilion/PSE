#include "FileOutputDestination.h"
#include <fstream>

using namespace std;

FileOutputDestination::FileOutputDestination(std::string filename)
    : filename(std::move(filename)) {}

void FileOutputDestination::write(OutputLevel, const string& fullMessage) {
    ofstream logFile(filename, ios::app);
    if (logFile.is_open()) {
        logFile << fullMessage << "\n";
        logFile.flush();  // CRITICAL: Force the OS to write immediately
        logFile.close();
    }
}
