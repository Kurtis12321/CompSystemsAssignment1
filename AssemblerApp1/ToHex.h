#ifndef TOHEX_H
#define TOHEX_H

#include "Includes.h"

class ToHex 
{
public:
	std::string convertCMD(std::vector<std::string>& cmd);
	std::string getOpcode(std::vector<std::string>& cmd, bool& args, bool& jump, std::string& err);
	std::string getDestReg(std::string& cmd, bool& args, std::string& err);
	std::string getSrcReg(std::string& cmd, bool& args, std::string& err);
};

#endif // !TOHEX_H
