#include "FromHex.h"

std::string FromHex::convertHex(std::vector<std::string>& hexVec)
{
	// IMPORTANT:::::  endianess - flip last address

	Utilities utils;

	//convert to binary first
	utils.convertHexToBin(hexVec[0]);

	return hexVec[0]; //temp return
}