#include "FromHex.h"

std::string FromHex::convertHex(const std::vector<std::string>& hexVec)
{
	Utilities utils;
	std::string bin;
	std::string hexAddr;
	std::string assemblyCMD;

	if (hexVec.size() > 2) // if vector has more than 2 elements then convert it to big endian
	{
		std::string hexString = "";
		for (int i = 1; i < hexVec.size(); i++) //start at 1 to skip the first element becuase only the address is in little endian
		{
			hexString += hexVec[i];
		}
		hexAddr = utils.convertEndian(hexString);
	}

	//convert the hex to binary to decode it
	bin = utils.convertHexToBin(hexVec[0]);

	assemblyCMD = bin + hexAddr;

	return assemblyCMD;
}