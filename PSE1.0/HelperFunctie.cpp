#include "HelperFunctie.h"
#include <cctype>
#include <sstream>
#include <iomanip>

bool HelperFunctie::isWhitespaceOnly(const std::string& s) {
    for (char c : s) {
        if (!std::isspace(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

std::string HelperFunctie::trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";

    size_t end = s.find_last_not_of(" \t\n\r");
    return s.substr(start, end - start + 1);
}

std::chrono::year_month_day HelperFunctie::createDate(int y, unsigned m, unsigned d) {
    return std::chrono::year{y} / m / d;
}

std::chrono::year_month_day HelperFunctie::createValidDate() {
    return std::chrono::year{2025} / 5 / 20;
}

std::chrono::year_month_day HelperFunctie::createInvalidDate() {
    return std::chrono::year{2025} / 2 / 29;
}

std::string HelperFunctie::ymd_to_dmy(std::chrono::year_month_day date) {
    std::ostringstream oss;
    oss << std::setfill('0')
        << std::setw(2) << unsigned(date.day()) << "/"
        << std::setw(2) << unsigned(date.month()) << "/"
        << int(date.year());
    return oss.str();
}