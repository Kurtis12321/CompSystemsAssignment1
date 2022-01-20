#ifndef TOHEX_H
#define TOHEX_H

#include "Includes.h"

class ToHex 
{
public:
	static std::string convertCMD(const std::vector<std::string>&);
	static std::string getOpcode(const std::vector<std::string>&, bool&, bool&, std::string&);
	static std::string getDestReg(const std::string&, bool&, std::string&);
	static std::string getSrcReg(const std::string&, bool&, std::string&);
};

#endif // !TOHEX_H
