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
	for (char& c : str) // loop through each character
	{
		c = toupper(c); //convert it to uppercase
		upprStr += c; //add it to a string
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

//issue here
//Function that converts a decimal number to hexadecimal
std::string Utilities::convertDecToHex(const std::string val)
{
	int valLength = val.length() + 1; //get the length of the decimal num
	char* charArrayptr = new char[valLength]; // array to store the hexadecimal

	_itoa_s(std::stoi(val), charArrayptr, valLength, 16); //convert the number to base 16 (hex) | (stoi = str to int)

	std::string hex = static_cast<std::string>(charArrayptr); //cast array to string

	delete[] charArrayptr; //free memory
	charArrayptr = nullptr; //null pointer

	return hex;
}

std::string Utilities::convertHexToBin(std::string hex)
{
	return hex;
}
 //issue here
std::string Utilities::convertToLittleEndian(std::string hex)
{
	int hexStrLength = hex.length(); //length of the hexadecimal
	int vecSize = (hexStrLength / 2 == 0) ? 2 : hexStrLength / 2; //vector size == the length of the hexadecimal / 2 (Conditional operator prevents vecsize being 0)
	std::vector<std::string> hexVec(vecSize, ""); //vector used to hold each part of the hex

	int charCount = 0; //int to count characters

	//for every 2 characters in the hexadecimal add them to their own vector
	for (int i = 0; i < vecSize; i++) //vector count loop
	{
		for (int j = 0; j < 1; j++) //character count loop
		{
			hexVec[i] += hex.substr(charCount, 2); //find the charcters within the string
			charCount += 2; //increment charCount by 2 to find the next 2 characters.
		}
	}

	//clear the hex string
	hex = "";

	//add each of the vectors to a string(backwards for little endian format)
	for (int i = (vecSize - 1); i >= 0; i--)
	{
		if (i != 0)
		{
			hex += hexVec[i] + " "; //add a space for formatting
		} 
		else
		{
			hex += hexVec[i]; //dont add a space for the last vector in the string
		}

	}

	return hex;
}

//A function that creates a stringstream containing help for commands that the application can convert.
std::stringstream Utilities::displayHelp()
{
	std::stringstream helpMSG;

	helpMSG << std::endl;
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