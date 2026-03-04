//
// Created by jules on 4/03/2026.
//

#include "IsWhitespaceOnly.h"


#include <string>

bool isWhitespaceOnly(const std::string& s){

    for(auto c : s){
        if(c != ' ' && c != '\t' && c != '\n' && c != '\r')
            return false;
    }

    return true;
}