#include "Utilities.h"

//init littleEndian_ as true
bool Utilities::littleEndian_ = true;
bool Utilities::saveToFile_ = false;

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
	{ //find a way to check if it is a valid assembly (either digit or space is breaking this) ******************************
		if (std::isalnum(c) == 0) return false; //check if the character is alphanumeric, if not return false
	}
	return true;
}

//check if a given string is a valid hexadecimal input
bool Utilities::isValidHex(const std::string &hexInput)
{
	for (char const& c : hexInput)
	{
		switch (c)
		{
		case '0': break;
		case '1': break;
		case '2': break;
		case '3': break;
		case '4': break;
		case '5': break;
		case '6': break;
		case '7': break;
		case '8': break;
		case '9': break;
		case 'A': break;
		case 'B': break;
		case 'C': break;
		case 'D': break;
		case 'E': break;
		case 'F': break;
		case ' ': break;
		default: return false; break;
		}
	}
	return true;
}

//convert a string to uppercase
std::string Utilities::toUpper(std::string str)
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
std::vector<std::string> Utilities::split(const std::string& cmd, const char& delim) 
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
std::string Utilities::convertDecToHex(const std::string& val)
{
	int valLength = val.length() + 1; //get the length of the decimal num
	char* charArrayPtr = new char[valLength]; // array to store the hexadecimal

	_itoa_s(std::stoi(val), charArrayPtr, valLength, 16); //convert the number to base 16 (hex) | (stoi = str to int)

	std::string hex = static_cast<std::string>(charArrayPtr); //cast array to string

	delete[] charArrayPtr; //free memory
	charArrayPtr = nullptr; //null pointer

	return hex;
}

//Function to convert a given hexadecimal to decimal
std::string Utilities::convertHexToDec(const std::string& val)
{
	std::stringstream decS;
	int hex = stoul(val, nullptr, 16);
	decS << std::dec << hex;
	return decS.str();
}

//Function to convert a hexadecimal to binary
std::string Utilities::convertHexToBin(const std::string& hex)
{
	std::string binString;
	for (int i = 0; i < hex.length(); i++)
	{
		binString += getBinFromHexChar(hex.at(i));
	}

	return binString;
}

//Function to get the binary for a given hexadecimal character
std::string Utilities::getBinFromHexChar(const char& c)
{
	switch (c)
	{
		case '0': return "0000";
		case '1': return "0001";
		case '2': return "0010";
		case '3': return "0011";
		case '4': return "0100";
		case '5': return "0101";
		case '6': return "0110";
		case '7': return "0111";
		case '8': return "1000";
		case '9': return "1001";
		case 'A': return "1010";
		case 'B': return "1011";
		case 'C': return "1100";
		case 'D': return "1101";
		case 'E': return "1110";
		case 'F': return "1111";
	}
	return "";
}

//Function to check if a given hexadecimal address is valid, if it is convert it to little endian.
std::string Utilities::getAddress(std::string addr, bool& args, std::string& err)
{
	Utilities utils;
	if (utils.isValidHex(addr)) //check if the address is valid
	{
		return addr;
	}
	args = false;
	err = "Invalid address, address should be a hexadecimal value.";
	return "";
}

// A function to convert the endian of a given hex string
std::string Utilities::convertEndian(const std::string& hex)
{
	if (littleEndian_) //if littleEndian is true then need to flip the address
	{
		std::string convertedStr = ""; //string to store the converted string
		int hexStrLength = static_cast<int>(hex.length()); //length of the hexadecimal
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

		//add each of the vectors to a string (do this backwards to flip the bytes)
		for (int i = (vecSize - 1); i >= 0; i--)
		{
			if (i != 0)
			{
				convertedStr += hexVec[i] + " "; //add a space for formatting
			}
			else
			{
				convertedStr += hexVec[i]; //dont add a space for the last vector in the string
			}

		}
		return convertedStr;
	}
	else //big endian is selected
	{
		//add a space to the address (dont need to flip as it is already in big endian)
		std::string formattedString;
		formattedString = hex.substr(0, 2);
		formattedString += " ";
		formattedString += hex.substr(2);
		return formattedString;
	}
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
	helpMSG << "By default addresses should be provided in little endian" << std::endl;
	helpMSG << "This can be changed by typing 'options'." << std::endl;
	helpMSG << std::endl;

	return helpMSG;
}

//A function to return the options menu as a stringstream
std::stringstream Utilities::displayOptions()
{
	std::stringstream options;
	std::string endianFormatStr = "";
	std::string saveToFileStr = "";

	//change the endian display to the bool value
	littleEndian_ ? endianFormatStr = "Little Endian" : endianFormatStr = "Big Endian";
	//change the save to file display to the bool val
	saveToFile_ ? saveToFileStr = "Yes" : saveToFileStr = "No";

	options << std::endl;
	options << "*** OPTIONS ***" << std::endl;
	options << std::endl;
	options << " - Endian Format: " << endianFormatStr << std::endl;
	options << "   To change the endian format type: -endian <little/big>";
	options << std::endl;
	options << " - Save output to file: " << saveToFileStr << std::endl;
	options << "   To change if the output is saved to a file type: -save <yes/no>";
	options << std::endl;

	return options;
}