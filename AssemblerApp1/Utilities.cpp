#include "Utilities.h"

//check if a string is numeric.
bool Utilities::isNum(const std::string& str)
{
	for (char const& c : str) //loop through each character 
	{
		if (std::isdigit(c) == 0) return false; //check if it is a digit, if it isn't return false
	}
	return true;
}

//check if a string is alphanumeric
bool Utilities::isAlphaNum(const std::string &str)
{
	for (char const& c : str) //loop through each character in given string
	{
		if (std::isalnum(c) == 0) return false; //check if the character is alphanumeric, if not return false
	}
	return true;
}

//check if a given vector is a valid hexadecimal input
bool Utilities::isValidHex(const std::string &hexInput)
{
	if (!isAlphaNum(hexInput))
	{
		return false;
	}
}

//convert a string to uppercase
std::string Utilities::toUpper(std::string& str)
{
	std::string upprStr;
	for (char& c : str)
	{
		c = toupper(c);
		upprStr += c;
	}
	return upprStr;
}

//function to split a string | used to seperate the users command input | returns a vector
std::vector<std::string> Utilities::split(const std::string& cmd, char delim) 
{
	std::vector<std::string> elements; //vector to store the elements of the string
	std::size_t start = 0, end = 0; //size_t to count the parts of the string
	while ((end = cmd.find(delim, start)) != std::string::npos) //loop through each word in the command and add them to the vector (seperated by the provided deliminator)
	{ 
		elements.push_back(cmd.substr(start, end - start));//add the elements to the vector
		start = end + 1;
	}
	elements.push_back(cmd.substr(start)); //add the elements to the vector
	return elements; //return the result
}

//Function that converts a decimal number to hexadecimal
std::string Utilities::convertDecToHex(std::string val)
{
	const int HEX_VAL_LENGTH = 20; //length of hex array
	char hexString[HEX_VAL_LENGTH]; //array to store hex number
	int valLength = val.length(); //get the length of the decimal num

	_itoa_s(std::stoi(val), hexString, 16); //convert the number to base 16 (hex) | (stoi = convert str to int)
	hexString[valLength + 1] = '/0'; //add zero terminator to the end of the hex char array

	return static_cast<std::string>(hexString); //cast array to string & return
}

std::string Utilities::convertHexToBin(std::string hex)
{
	return hex;
}

std::string Utilities::convertToLittleEndian(std::string hex)
{
	int charCount = 0; //integer used to count characters
	std::vector<std::string> hexVec(2, ""); //vector used to hold each part of the hex

	for (char c : hex) //loop through each char in the hex value
	{
		if (charCount <= 1) // add the first two chars to index 1 in the vector
		{
			hexVec[1] += c;
		}
		else // add the third and fourht chars to index 0 in the vector.
		{
			hexVec[0] += c;
		}
		charCount++;//increment charCount
	}

	hex = hexVec[0] + " " + hexVec[1]; //convert to a string (put a space in the middle for formatting)
	return hex;
}

//A function that creates a stringstream containing help for commands that the application can convert.
std::stringstream Utilities::displayHelp()
{
	std::stringstream helpMSG;

	helpMSG << "*** HELP MENU ***" << std::endl;
	helpMSG << std::endl;
	helpMSG << "* Assembly Commands *" << std::endl;
	helpMSG << "ADD <Destination Register> <Source Register>" << std::endl;
	helpMSG << "ADD <Destination Register> <Value>" << std::endl;
	helpMSG << "MOVE <Destination Register> <Source Register>" << std::endl;
	helpMSG << "MOVE <Destination Register> <Value>" << std::endl;
	helpMSG << "STORE <Address> <Source Register>" << std::endl;
	helpMSG << "LOAD <Destination Register> <Address>" << std::endl;
	helpMSG << "JMP <Address>" << std::endl;
	helpMSG << "JPZ <Address>" << std::endl;
	helpMSG << "JPP <Address>" << std::endl;
	helpMSG << "JPN <Address>" << std::endl;
	helpMSG << std::endl;
	helpMSG << "* Available Registers *" << std::endl;
	helpMSG << "There are 5 available registers which are: A, B, C, D, E" << std::endl;
	helpMSG << std::endl;
	helpMSG << "* Information *" << std::endl;
	helpMSG << "Values should be provided in decimal notation." << std::endl;
	helpMSG << "Addresses should be provided in hexadecimal notation." << std::endl;

	return helpMSG;
}