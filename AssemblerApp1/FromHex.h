#ifndef FROMHEX_H
#define FROMHEX_H

#include "Includes.h"

class FromHex 
{
public:
	std::string convertHex(const std::vector<std::string>&);
	std::string convertBinToAssembly(const std::string&, const std::string& extReg, std::string& err, bool&);
	std::string getDestReg(std::string&, std::string&, bool&, bool&);
	std::string getSrcReg(std::string&, std::string&, bool&, bool&);
};

#endif // !FROMHEX_H