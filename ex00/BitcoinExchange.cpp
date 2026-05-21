#include "BitcoinExchange.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib>

// ─── Helpers ────────────────────────────────────────────────────────────────

std::string BitcoinExchange::trim(const std::string& s)
{
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end   = s.find_last_not_of(" \t\r\n");
    if (start == std::string::npos)
        return "";
    return s.substr(start, end - start + 1);
}

// Validates "YYYY-MM-DD": correct format, plausible month/day ranges
bool BitcoinExchange::isValidDate(const std::string& date)
{
    if (date.size() != 10)
        return false;
    if (date[4] != '-' || date[7] != '-')
        return false;

    for (int i = 0; i < 10; ++i)
    {
        if (i == 4 || i == 7) continue;
        if (date[i] < '0' || date[i] > '9')
            return false;
    }

    int month = std::atoi(date.substr(5, 2).c_str());
    int day   = std::atoi(date.substr(8, 2).c_str());

    if (month < 1 || month > 12)
        return false;
    if (day < 1 || day > 31)
        return false;
    return true;
}

// ─── Orthodox Canonical Form ─────────────────────────────────────────────────

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const std::string& filename)
{
    std::ifstream file(filename.c_str());
    if (!file.is_open())
    {
        std::cerr << "Error: could not open database file." << std::endl;
        return;
    }

    std::string line;
    std::getline(file, line); // skip CSV header
    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string date;
        std::string rateStr;

        if (!std::getline(ss, date, ',') || !std::getline(ss, rateStr))
            continue;

        date    = trim(date);
        rateStr = trim(rateStr);

        if (!isValidDate(date))
            continue;

        // Parse rate safely with strtof
        char* end;
        float rate = std::strtof(rateStr.c_str(), &end);
        if (end == rateStr.c_str() || *end != '\0')
            continue;

        db[date] = rate;
    }
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) : db(other.db) {}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other)
{
    if (this != &other)
        db = other.db;
    return *this;
}

BitcoinExchange::~BitcoinExchange() {}

// ─── getRate ─────────────────────────────────────────────────────────────────

// Returns -1.0f if no valid rate found (date before entire database)
float BitcoinExchange::getRate(const std::string& date) const
{
    std::map<std::string, float>::const_iterator it = db.lower_bound(date);

    if (it == db.end() || it->first != date)
    {
        if (it == db.begin())
            return -1.0f; // date is before all entries
        --it;
    }
    return it->second;
}

// ─── processInput ────────────────────────────────────────────────────────────

void BitcoinExchange::processInput(const std::string& filename) const
{
    std::ifstream infile(filename.c_str());
    if (!infile.is_open())
    {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }

    std::string line;
    std::getline(infile, line); // skip "date | value" header

    while (std::getline(infile, line))
    {
        if (line.empty())
            continue;

        // Must contain exactly one '|'
        size_t pipe = line.find('|');
        if (pipe == std::string::npos)
        {
            std::cerr << "Error: bad input => " << trim(line) << std::endl;
            continue;
        }

        std::string date     = trim(line.substr(0, pipe));
        std::string valueStr = trim(line.substr(pipe + 1));

        
        if (!isValidDate(date))
        {
            std::cerr << "Error: bad input => " << date << std::endl;
            continue;
        }


        char* endPtr;
        float value = std::strtof(valueStr.c_str(), &endPtr);
        if (endPtr == valueStr.c_str() || *endPtr != '\0')
        {
            std::cerr << "Error: bad input => " << valueStr << std::endl;
            continue;
        }

        if (value < 0)
        {
            std::cerr << "Error: not a positive number." << std::endl;
            continue;
        }
        if (value > 1000)
        {
            std::cerr << "Error: too large a number." << std::endl;
            continue;
        }

        float rate = getRate(date);
        if (rate < 0.0f)
        {
            std::cerr << "Error: bad input => " << date << std::endl;
            continue;
        }

        std::cout << date << " => " << value << " = " << value * rate << std::endl;
    }
}