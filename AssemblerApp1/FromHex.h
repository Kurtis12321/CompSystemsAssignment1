#ifndef FROMHEX_H
#define FROMHEX_H

#include "Includes.h"

class FromHex 
{
public:
	static std::string convertHex(const std::vector<std::string>&);
	static std::string convertBinToAssembly(const std::string&, const std::string& extReg, std::string& err, bool&);
	static std::string getDestReg(std::string&, std::string&, bool&, bool&);
	static std::string getSrcReg(std::string&, std::string&, bool&, bool&);
};

#endif // !FROMHEX_H