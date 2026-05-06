#ifndef HELPERFUNCTIE_H
#define HELPERFUNCTIE_H

#include <string>
#include <chrono>

class HelperFunctie {
public:
    /**
     * @brief Controleert of een string enkel uit witruimtes bestaat.
     */
    static bool isWhitespaceOnly(const std::string& s);

    /**
     * @brief Maakt een opzettelijk ongeldige datum (29/02/2025).
     */
    static std::chrono::year_month_day createInvalidDate();

    /**
     * @brief Maakt een geldige vaste datum (20/05/2025).
     */
    static std::chrono::year_month_day createValidDate();

    /**
     * @brief Maakt een datum op basis van jaar, maand en dag.
     */
    static std::chrono::year_month_day createDate(int y, unsigned m, unsigned d);

    /**
     * @brief Trimt whitespace rond string.
     */
    static std::string trim(const std::string& s);

    /**
     * @brief Zet year_month_day om naar dd/mm/yyyy.
     */
    static std::string ymd_to_dmy(std::chrono::year_month_day date);
};

#endif