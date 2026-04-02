//
// Created by jules on 4/03/2026.
//

#ifndef PSE1_0_WHITESPACEREMOVE_H
#define PSE1_0_WHITESPACEREMOVE_H

#pragma once
#include <string>
#include <chrono>

bool isWhitespaceOnly(const std::string& s);
std::chrono::year_month_day createInvalidDate();
std::chrono::year_month_day createValidDate();
std::chrono::year_month_day createDate(int y , unsigned m , unsigned d);

#endif //PSE1_0_WHITESPACEREMOVE_H