#ifndef UTILITIES_H
#define UTILITIES_H

#include "Includes.h"

class Utilities
{
public:
	bool isNum(const std::string&);
	bool isAlphaNum(const std::string&);
	bool isValidHex(const std::string&);
	std::string toUpper(std::string&);
	std::vector<std::string> split(const std::string&, char);
	std::string convertDecToHex(const std::string);
	std::string convertHexToBin(std::string);
	std::string convertToLittleEndian(std::string);
	std::stringstream displayHelp();
};

#endif // !UTILITIES_H
