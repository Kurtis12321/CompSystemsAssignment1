#ifndef TOHEX_H
#define TOHEX_H

#include "Includes.h"

class ToHex 
{
public:
	std::string convertCMD(std::vector<std::string>&);
	std::string getOpcode(std::vector<std::string>&, bool&, bool&, std::string&);
	std::string getDestReg(std::string&, bool&, std::string&);
	std::string getSrcReg(std::string&, bool&, std::string&);
	std::string getAddress(std::string, bool&, std::string&);
};

#endif // !TOHEX_H
