//
// Created by jules on 4/03/2026.
//

#ifndef HELPERFUNCTIE_H
#define HELPERFUNCTIE_H

#include <string>
#include <chrono>

/**
 * @brief Controleert of een string enkel uit witruimtes bestaat.
 * @param s De te controleren string.
 * @return true als enkel spaties/tab/newline/carriage return, anders false.
 */
bool isWhitespaceOnly(const std::string& s);

/**
 * @brief Maakt een opzettelijk ongeldige datum (29/02/2025).
 * @return Ongeldige year_month_day.
 */
std::chrono::year_month_day createInvalidDate();

/**
 * @brief Maakt een geldige vaste datum (20/05/2025).
 * @return Geldige year_month_day.
 */
std::chrono::year_month_day createValidDate();

/**
 * @brief Maakt een datum op basis van jaar, maand en dag.
 * @param y Jaar.
 * @param m Maand (1–12).
 * @param d Dag (1–31).
 * @return year_month_day zonder validatie.
 */
std::chrono::year_month_day createDate(int y, unsigned m, unsigned d);
std::string trim(const std::string& s);
std::string ymd_to_dmy(std::chrono::year_month_day date);


#endif // HELPERFUNCTIE_H
