#include "OutputManager.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>

using namespace std;

OutputManager& OutputManager::getInstance() {
    static OutputManager instance;
    return instance;
}

void OutputManager::setDestination(OutputDestination dest,
                                    const string& filename) {
    destination = dest;
    if (dest == OutputDestination::FILE || dest == OutputDestination::BOTH) {
        logFilename = filename;
    }
}

string OutputManager::getLevelPrefix(OutputLevel level) const {
    switch (level) {
        case OutputLevel::INFO:    return "[INFO]";
        case OutputLevel::WARNING: return "[WARNING]";
        case OutputLevel::ERROR:   return "[ERROR]";
    }
    return "[UNKNOWN]";
}

void OutputManager::writeMessage(OutputLevel level, const string& message) {
    string prefix = getLevelPrefix(level);
    string fullMessage = prefix + " " + message;

    // Schrijf naar console
    if (destination == OutputDestination::CONSOLE || 
        destination == OutputDestination::BOTH) {
        if (level == OutputLevel::ERROR || level == OutputLevel::WARNING) {
            cerr << fullMessage << "\n";
        } else {
            cout << fullMessage << "\n";
        }
    }

    // Schrijf naar bestand
    if (destination == OutputDestination::FILE || 
        destination == OutputDestination::BOTH) {
        ofstream logFile(logFilename, ios::app);
        if (logFile.is_open()) {
            logFile << fullMessage << "\n";
            logFile.close();
        }
    }
}

void OutputManager::print(OutputLevel level, const string& message) {
    writeMessage(level, message);
}

// ============================================
// In OutputManager.h voeg deze toe:
// ============================================

void printOnlineMeetingProcessed(const std::string& meetingId,
                                  int totalCO2);

void printPhysicalMeetingScheduled(const std::string& meetingId,
                                    const std::string& roomId,
                                    int totalParticipants,
                                    int internalCount,
                                    int externalCount,
                                    int meetingCO2,
                                    double cateringCost,
                                    int totalCO2);

void printMeetingCannotBeScheduled(const std::string& meetingId,
                                    const std::string& roomId);

// ============================================
// In OutputManager.cpp, de implementaties:
// ============================================

void OutputManager::printOnlineMeetingProcessed(const std::string& meetingId,
                                                 int totalCO2) {
    std::string msg = "Meeting '" + meetingId +
                      "' is online — no physical room involvement. CO2: " +
                      std::to_string(totalCO2) + "g";
    writeMessage(OutputLevel::INFO, msg);
}

void OutputManager::printPhysicalMeetingScheduled(const std::string& meetingId,
                                                   const std::string& roomId,
                                                   int totalParticipants,
                                                   int internalCount,
                                                   int externalCount,
                                                   int meetingCO2,
                                                   double cateringCost,
                                                   int totalCO2) {
    std::ostringstream oss;
    oss << "Meeting '" << meetingId << "' scheduled in room '" << roomId
        << "'. Participants: " << totalParticipants
        << " (Internal: " << internalCount
        << ", External: " << externalCount << ")"
        << ". CO2: meeting = " << meetingCO2 << "g, catering = ";

    int cateringCO2 = totalCO2 - meetingCO2;
    oss << cateringCO2 << "g, total = " << totalCO2 << "g";

    if (cateringCost > 0.0) {
        oss << ". Catering cost: €" << std::fixed << std::setprecision(2) << cateringCost;
    }

    writeMessage(OutputLevel::INFO, oss.str());
}

void OutputManager::printMeetingCannotBeScheduled(const std::string& meetingId,
                                                   const std::string& roomId) {
    std::string msg = "Meeting '" + meetingId +
                      "' cannot be scheduled — room '" + roomId +
                      "' is already occupied.";
    writeMessage(OutputLevel::WARNING, msg);
}