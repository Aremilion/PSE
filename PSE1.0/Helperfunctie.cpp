//
// Created by jules on 4/03/2026.
//

#include "Helperfunctie.h"

#include <string>

bool isWhitespaceOnly(const std::string& s){

    for(auto c : s){
        if(c != ' ' && c != '\t' && c != '\n' && c != '\r')
            return false;
    }

    return true;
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
        std::chrono::month{5},
        std::chrono::day{20}
    };
}