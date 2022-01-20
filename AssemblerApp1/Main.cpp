#include "Includes.h"

int main()
{
	//boolean to check if the application is running
	bool running = true;

	//constant char used as a deliminator to determine where to split the command
	const char CMD_SPLIT_DELIMINATOR = ' ';

	//create objects of ToHex, FromHex & Utilities
	ToHex tHex;
	FromHex fHex;
	Utilities utils;

	std::string cmdIn = ""; //string used to store the entered command
	std::string hex = ""; //strings used to store the final hex notation
	std::string assembly = ""; //string used to store the final assembly command
	
	//Initial outputs
	std::cout << "Assembly Language Converter" << std::endl;
	std::cout << "Either enter an assmebly command or a hexadecimal notation." << std::endl;

	while (running) //while running loop
	{
		std::cout << std::endl; //create a new line
		std::cout << "Enter a command (type 'exit' to close | type 'help' for help): "; //ask the user to enter a command
		std::getline(std::cin, cmdIn); //get the users input; store in cmdIn
		cmdIn = utils.toUpper(cmdIn); //convert cmd to uppercase

		bool littleEndian = true; //bool used for the users endian choice

		if (cmdIn == "EXIT" || cmdIn == "QUIT" || cmdIn == "CLOSE" || cmdIn == "STOP") //check if the users command was to exit the application
		{
			running = false; //set running to false
		}
		else if (cmdIn == "HELP") //check if the users command was help
		{
			std::cout << utils.displayHelp().str(); //display help string stream
		}
		else if (cmdIn == "OPTIONS")
		{
			std::cout << utils.displayOptions(littleEndian).str(); //display the options menu
		}
		else
		{
			bool isAssembly = true; //false; //true;
			bool isHex = false;// utils.isValidHex(cmdIn);

			if (isHex)
			{
				std::vector<std::string> hexVec = utils.split(cmdIn, CMD_SPLIT_DELIMINATOR); //vector used to store the split hex values
				assembly = fHex.convertHex(hexVec); //convert the hex to assembly
				std::cout << assembly << std::endl; //output the converted hex
			}
			else if (isAssembly)
			{
				std::vector<std::string> cmdVec = utils.split(cmdIn, CMD_SPLIT_DELIMINATOR); //vector used to store the split command
				hex = tHex.convertCMD(cmdVec); //convert the command to hex
				std::cout << hex << std::endl; //output the converted command
			}
			else
			{
				std::cout << "Invalid command or hexadecimal input." << std::endl; //input was invalid
			}
		}
	}

	return 0;
}