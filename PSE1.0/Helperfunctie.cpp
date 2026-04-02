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