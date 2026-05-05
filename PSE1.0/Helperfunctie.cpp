//
// Created by jules on 4/03/2026.
//

#include "Helperfunctie.h"
#include <string>

#include <string>
#include <algorithm>
#include <cctype>

// Verwijdert leading en trailing whitespace
std::string trim(const std::string& s) {
    auto start = std::find_if_not(s.begin(), s.end(),
        [](unsigned char c) { return std::isspace(c); });

    auto end = std::find_if_not(s.rbegin(), s.rend(),
        [](unsigned char c) { return std::isspace(c); }).base();

    return (start < end) ? std::string(start, end) : "";
}

// Controleert of string enkel whitespace bevat
bool isWhitespaceOnly(const std::string& s) {
    return trim(s).empty();
}
    std::chrono::year_month_day createValidDate() {
        return std::chrono::year_month_day{
            std::chrono::year{2025},
            std::chrono::month{5},
            std::chrono::day{20}
        };

}
std::chrono::year_month_day createInvalidDate() {
    return std::chrono::year_month_day{
        std::chrono::year{2025},
        std::chrono::month{2},
        std::chrono::day{29}
    };
}

std::chrono::year_month_day createDate(int y, unsigned m, unsigned d) {
    return std::chrono::year_month_day{
        std::chrono::year{y},
        std::chrono::month{m},
        std::chrono::day{d}
    };
}

std::string ymd_to_dmy(std::chrono::year_month_day date) {
    int y = static_cast<int>(date.year());
    unsigned int m = static_cast<unsigned int>(date.month());
    unsigned int d = static_cast<unsigned int>(date.day());
    return std::format("{:02d}/{:02d}/{:04d}", d, m, y);
}