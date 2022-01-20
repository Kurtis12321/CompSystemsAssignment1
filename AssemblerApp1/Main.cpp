#include "Includes.h"

int main()
{
	//boolean to check if the application is running
	bool running = true;

	//constant char used as a deliminator to determine where to split the command
	const char CMD_SPLIT_DELIMINATOR = ' ';

	std::string cmdIn = ""; //string used to store the entered command
	std::string hex = ""; //strings used to store the final hex notation
	std::string assembly = ""; //string used to store the final assembly command
	
	//Initial outputs
	std::cout << "Assembly Language Encoder & Decoder" << std::endl;
	std::cout << "Either enter an assmebly command or a hexadecimal notation to convert." << std::endl;

	while (running) //while running loop
	{
		std::cout << std::endl; //create a new line
		std::cout << "Enter a command (type 'exit' to close | type 'help' for help): "; //ask the user to enter a command
		std::getline(std::cin, cmdIn); //get the users input; store in cmdIn
		cmdIn = Utilities::toUpper(cmdIn); //convert cmd to uppercase

		if (cmdIn == "EXIT" || cmdIn == "QUIT" || cmdIn == "CLOSE" || cmdIn == "STOP") //check if the users command was to exit the application
		{
			running = false; //set running to false
		}
		else if (cmdIn == "HELP") //check if the users command was help
		{
			std::cout << Utilities::displayHelp().str(); //display help string stream
		}
		else if (cmdIn == "OPTIONS") //check if the users command was options
		{
			std::cout << Utilities::displayOptions().str(); //display the options menu
		}
		else if (cmdIn.substr(0, 6) == "ENDIAN") //check if the users command was endian
		{
			std::vector<std::string> cmdVec = Utilities::split(cmdIn, CMD_SPLIT_DELIMINATOR); //split the cmd
			if (cmdVec.size() > 1) //if there is more than 1 argument
			{
				if (cmdVec[1] == "LITTLE") //if they entered little then set littleEndian_ to true
				{
					Utilities::littleEndian_ = true;
					std::cout << Utilities::displayOptions().str();
				}
				else if (cmdVec[1] == "BIG") //if they entered big then set littleEndian_ to false
				{
					Utilities::littleEndian_ = false;
					std::cout << Utilities::displayOptions().str();
				}
				else
				{
					std::cout << "Invalid endian type, endian type can be big or little" << std::endl;
				}
			}
			else //invalid num of args
			{
				std::cout << "Invalid number of argmunents the command should be: endian <type>" << std::endl;
			}
		}
		else
		{
			//determine if the input is an instruction to be encoded or decoded
			bool isAssembly = false;
			bool isHex = Utilities::isValidHex(cmdIn);
			if (!isHex)
			{
				isAssembly = Utilities::isAlphaNum(cmdIn);
			}

			if (isHex)
			{
				std::vector<std::string> hexVec = Utilities::split(cmdIn, CMD_SPLIT_DELIMINATOR); //vector used to store the split hex values
				assembly = FromHex::convertHex(hexVec); //convert the hex to assembly
				std::cout << assembly << std::endl; //output the converted hex
			}
			else if (isAssembly)
			{
				std::vector<std::string> cmdVec = Utilities::split(cmdIn, CMD_SPLIT_DELIMINATOR); //vector used to store the split command
				hex = ToHex::convertCMD(cmdVec); //convert the command to hex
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