//============================================================================
// Name        : HelperFunctie.h
// Author      : [Your Name]
// Version     :
// Copyright   : Project Software Engineering - BA1 Informatica
// Description : General utility functions for the project
//============================================================================

#ifndef HELPERFUNCTIE_H
#define HELPERFUNCTIE_H

#include <string>
#include <chrono>
#include <fstream>
#include <sys/stat.h>

class HelperFunctie {
public:
    /**
     * @brief Check if a string contains only whitespace
     * @param s The string to check
     * @return True if string is whitespace only, false otherwise
     */
    static bool isWhitespaceOnly(const std::string& s);

    /**
     * @brief Trim whitespace from both ends of a string
     * @param s The string to trim
     * @return Trimmed string
     */
    static std::string trim(const std::string& s);

    /**
     * @brief Create a date from year, month, day
     * @param y Year
     * @param m Month (1-12)
     * @param d Day (1-31)
     * @return A year_month_day object
     */
    static std::chrono::year_month_day createDate(int y, unsigned m, unsigned d);

    /**
     * @brief Create a valid test date
     * @return A valid year_month_day (2025-05-20)
     */
    static std::chrono::year_month_day createValidDate();

    /**
     * @brief Create an invalid test date
     * @return An invalid year_month_day (2025-02-29)
     */
    static std::chrono::year_month_day createInvalidDate();

    /**
     * @brief Convert year_month_day to DD/MM/YYYY format
     * @param date The date to convert
     * @return String in DD/MM/YYYY format
     */
    static std::string ymd_to_dmy(std::chrono::year_month_day date);

    // ============ FILE UTILITIES (for testing) ============

    /**
     * @brief Check if a directory exists
     * @param dirname The directory name to check
     * @return True if directory exists, false otherwise
     */
    static bool DirectoryExists(const std::string& dirname);

    /**
     * @brief Check if a file exists
     * @param filename The filename to check
     * @return True if file exists, false otherwise
     */
    static bool FileExists(const std::string& filename);

    /**
     * @brief Check if a file is empty
     * @param filename The filename to check
     * @return True if file is empty, false otherwise
     */
    static bool FileIsEmpty(const std::string& filename);

    /**
     * @brief Compare two files byte-by-byte
     * @param file1 Path to the first file
     * @param file2 Path to the second file
     * @return True if files are identical, false otherwise
     */
    static bool FileCompare(const std::string& file1, const std::string& file2);
};

#endif // HELPERFUNCTIE_H