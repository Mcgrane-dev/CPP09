#include "BitcoinExchange.hpp"

bool createDataMap(std::multimap<std::string, float>& dataMap)
{
	std::ifstream data("database.csv");
	if(!data.is_open())
	{
		std::cerr << "Error: Could not open database.csv\n";
		return false;
	}
	std::string line;
	bool firstLine = true;
	while(std::getline(data, line))
	{
		if(firstLine == true)
		{
			if(line != "date,exchange_rate")
				return false;
			firstLine = false;
			continue;
		}
		if(line.empty())
			continue;
		std::string date = line.substr(0, 10);
		std::string valueStr = line.substr(11);
		float exchangeRate = stof(valueStr);
		dataMap.insert(std::make_pair(date, exchangeRate));
	}
	if(firstLine == true)
		return false;
	if(dataMap.empty())
		return false;
	return true;
}

bool validateInputFile(std::ifstream& input, std::multimap<std::string, float>& inputMap)
{
	std::string line;
	int firstLine = true;
	int lineNum = 1;
	while(std::getline(input, line))
	{
		if(firstLine == true)
		{
			if(line.empty())
			{
				lineNum++;
				continue;
			}
			if(line != "date | value")
			{
				std::cerr << "Error: Invalid input file.\n";
				return false;
			}
			firstLine = false;
			lineNum++;
			continue;
		}
		if(line.empty())
		{
			lineNum++;
			continue;
		}
		if(line.length() < 13 || line[11] != '|' || line[10] != ' ' || line[12] != ' ')
		{
			std::cerr << "Error: (input file) - Invalid line format - line " 
					  << lineNum << ".\nContents: " << line <<  "\n\n";
			lineNum++;
			continue;
		}
		std::string date = line.substr(0, 10);
		if(!checkDateFormat(date))
		{
			std::cerr << "Error: (input file) - Invalid date Format - line " 
					  << lineNum << ".\nContents: " << line <<  "\n\n";
			lineNum++;
			continue;
		}
		if(!checkDate(date))
		{			
			std::cerr << "Error: (input file) - Invalid date - line " 
					  << lineNum << ".\nContents: " << line <<  "\n\n";
			lineNum++;
			continue;
		}
		if(!checkValueUpdateMap(line, inputMap))
		{
			std::cerr << "Error: (input file) - Invalid btc value - line " 
					  << lineNum << ".\nContents: " << line <<  "\n\n";
			lineNum++;
			continue;			
		}
		lineNum++;
	}
	if(firstLine == true || inputMap.empty())
	{
		std::cerr << "Error: Invalid input file.\n";
		return false;
	}
	return true;
}

bool checkDateFormat(const std::string& date)
{
	if(date[4] != '-' || date[7] != '-')
		return false;

	for(size_t i = 0; i < date.length(); i++)
	{
		if(!isdigit(date[i]) && date[i] != '-')
			return false;
	}
	return true;
}


bool checkDate(const std::string& date)
{
	// Year
	std::string yearStr = date.substr(0, 4);
	int year = stoi(yearStr);
	if(year < 2009)
		return false;

	// Month
	std::string monthStr = date.substr(5, 2);
	int month = stoi(monthStr);
	if(month < 1 || month > 12)
		return false; 

	// Day
	std::string dayStr = date.substr(8, 2);
	int day = stoi(dayStr);
	if(day < 1 || day > 31)
		return false;

	// Lowest possible date in database.csv
	if(year == 2009 && month == 1 && day < 2)
		return false;

	// Feburary
	if(month == 2)
	{
		if(day > 29)
			return false;
		if(!isLeapYear(date) && day > 28)
			return false;
	}
	// 30 day months
	if(month == 4 || month == 6 || month == 9 || month == 11)
		if(day > 30)
			return false;
	return true;
}

bool checkValueUpdateMap(const std::string& line, std::multimap<std::string, float>& inputMap)
{
	int dot = 0;
	std::string date = line.substr(0, 10);
	std::string valueStr = line.substr(13);

	for(size_t i = 0; i < valueStr.length(); i++)
	{
		if(valueStr[i] == '.')
		{
			dot++;
			if(dot > 1)
				return false;
		}
		if(!isdigit(valueStr[i]) && valueStr[i] != '.')
			return false;
	}
	try
	{
		double value = stod(valueStr);
		if(value > 1000)
			return false;
	}
	catch(const std::exception& e){return false;}

	float value = stof(valueStr);
	inputMap.insert(std::make_pair(date, value));
	return true;
}

void calculateOutput(std::multimap<std::string, float>& inputMap, std::multimap<std::string, float>& dataMap)
{
	std::multimap<std::string, float>::iterator csv;
	std::multimap<std::string, float>::iterator input = inputMap.begin();
	std::multimap<std::string, float>::iterator inputE = inputMap.end();

	for(; input != inputE; input++)
	{
		csv = dataMap.lower_bound(input->first);
		if(csv == dataMap.end())
		{
			csv--;
		}
		else if(csv->first != input->first)
		{
			csv--;
		}
		float value = input->second * csv->second;
		std::cout << input->first << " => " << input->second 
					<< " = " << value << "\n";
	}
}

bool isLeapYear(const std::string& date)
{
	std::string year = date.substr(0, 4);
	int num = stoi(year);

	if((num % 4 == 0 && num % 100 != 0) || num % 400 == 0)
		return true;
	return false;	
}
