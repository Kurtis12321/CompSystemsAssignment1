#include "Includes.h"

int main()
{
	//boolean to check if the application is running
	bool running = true;

	//constant char used as a deliminator to determine where to split the command
	const char CMD_SPLIT_DELIMINATOR = ' ';

	//create objects of ToHex & Utilities
	ToHex toHex;
	Utilities utils;

	std::string cmdIn = ""; //string used to store the entered command
	std::string hex = ""; //stringstream used to store the final hex notation

	//Initial outputs
	std::cout << "Assembly Language Converter" << std::endl;
	std::cout << "Either enter an assmebly command or a hexadecimal notation." << std::endl;

	while (running) //while running loop
	{
		std::cout << std::endl;
		std::cout << "Enter a command (type 'exit' to close | type 'help' for help): "; //ask the user to enter a command
		std::getline(std::cin, cmdIn); //get the users input; store in cmdIn
		cmdIn = utils.toUpper(cmdIn);

		if (cmdIn == "EXIT" || cmdIn == "QUIT" || cmdIn == "CLOSE") //check if the users command was to exit the application
		{
			running = false; //set running to false
		}
		else if (cmdIn == "HELP")
		{
			std::cout << utils.displayHelp().str();
		}
		else
		{
			//
			//determine if the input is assembly, hex or invalid
			//

			bool isAssembly = true;
			bool isHex = true;

			if (isAssembly)
			{
				std::vector<std::string> cmdVec = utils.split(cmdIn, CMD_SPLIT_DELIMINATOR); //vector used to store the split command
				hex = toHex.convertCMD(cmdVec); //convert the command to hex
				std::cout << hex << std::endl; //output the converted command
			}
			else if (isHex)
			{
				//convert hex to assembly here
			}
			else
			{
				std::cout << "Invalid input" << std::endl;
			}
		}
	}

	return 0;
}