#ifndef UTILITIES_H
#define UTILITIES_H

#include "Includes.h"

class Utilities
{
public:
	bool isNum(const std::string&);
	bool isAlphaNum(const std::string&);
	bool isValidHex(const std::string&);
	std::string toUpper(std::string);
	std::vector<std::string> split(const std::string&, const char&);

	std::string convertDecToHex(const std::string&);
	std::string convertHexToDec(const std::string&);
	std::string convertHexToBin(const std::string&);

	std::string getBinFromHexChar(const char&);
	std::string getAddress(std::string, bool&, std::string&);

	std::string convertEndian(const std::string&);

	std::stringstream displayHelp();
	std::stringstream displayOptions(bool&);
};

#endif // !UTILITIES_H
