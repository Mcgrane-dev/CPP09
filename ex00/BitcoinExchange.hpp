#ifndef BITCOIN_EXCHANGE_HPP
#define BITCOIN_EXCHANGE_HPP

#include <map>
#include <string>
#include <fstream>
#include <iostream>

bool checkDate(const std::string& date);
bool isLeapYear(const std::string& date);
bool checkDateFormat(const std::string& date);
bool createDataMap(std::multimap<std::string, float>& dataMap);
bool validateInputFile(std::ifstream& input, std::multimap<std::string, float>& inputMap);
bool checkValueUpdateMap(const std::string& line, std::multimap<std::string, float>& inputMap);
void calculateOutput(std::multimap<std::string, float>& inputMap, std::multimap<std::string, float>& dataMap);

#endif
