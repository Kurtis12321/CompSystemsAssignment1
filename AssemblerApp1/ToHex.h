#ifndef TOHEX_H
#define TOHEX_H

#include "Includes.h"

class ToHex 
{
public:
	std::string convertCMD(const std::vector<std::string>&);
	std::string getOpcode(const std::vector<std::string>&, bool&, bool&, std::string&);
	std::string getDestReg(const std::string&, bool&, std::string&);
	std::string getSrcReg(const std::string&, bool&, std::string&);
};

#endif // !TOHEX_H
