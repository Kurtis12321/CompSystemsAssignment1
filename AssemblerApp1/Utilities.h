#ifndef UTILITIES_H
#define UTILITIES_H

#include "Includes.h"

class Utilities
{
public:
	bool isNum(const std::string& cmd);
	std::vector<std::string> split(const std::string& cmd, char delim);
	std::string convertDecToHex(std::string);
	std::stringstream displayHelp();
};

#endif // !UTILITIES_H
