#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <string>
#include <map>

class BitcoinExchange
{
private:
    std::map<std::string, float> db;

    static std::string trim(const std::string& s);
    static bool isValidDate(const std::string& date);

public:
    BitcoinExchange();
    BitcoinExchange(const std::string& filename);
    BitcoinExchange(const BitcoinExchange& other);
    BitcoinExchange& operator=(const BitcoinExchange& other);
    ~BitcoinExchange();

    float getRate(const std::string& date) const;
    void processInput(const std::string& filename) const;
};

#endif