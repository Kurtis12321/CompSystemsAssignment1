#ifndef UTILITIES_H
#define UTILITIES_H

#include "Includes.h"

class Utilities
{
public:
	static bool littleEndian_;
	static bool saveToFile_;

	static bool isNum(const std::string&);
	static bool isAlphaNum(const std::string&);
	static bool isValidHex(const std::string&);
	static std::string toUpper(std::string);
	static std::vector<std::string> split(const std::string&, const char&);
	 
	static std::string convertDecToHex(const std::string&);
	static std::string convertHexToDec(const std::string&);
	static std::string convertHexToBin(const std::string&);
	 
	static std::string getBinFromHexChar(const char&);
	static std::string getAddress(std::string, bool&, std::string&);
	 
	static std::string convertEndian(const std::string&);
	 
	static std::stringstream displayHelp();
	static std::stringstream displayOptions();
};

#endif // !UTILITIES_H
