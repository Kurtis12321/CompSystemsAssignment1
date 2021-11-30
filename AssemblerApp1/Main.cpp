#include "Includes.h"

int main()
{
	bool running = true; //boolean to check if the application is running

	const char DELIMINATOR = ' '; //constant char used as a deliminator to determine where to split the command

	//create objects of ToHex & Utilities
	ToHex toHex;
	Utilities utils;

	std::string cmd = ""; //string used to store the entered command
	std::string hex = ""; //stringstream used to store the final hex notation

	while (running) //while running loop
	{
		std::cout << "Enter a command (type 'exit' to close): "; //ask the user to enter a command
		std::getline(std::cin, cmd); //store the users input

		if (cmd == "exit") //check if the users command was to exit the application
		{
			running = false; //set running to false
		} 
		else
		{
			std::vector<std::string> cmdVec = utils.split(cmd, DELIMINATOR); //vector used to store the split command
			hex = toHex.convertCMD(cmdVec); //convert the command to hex
			std::cout << hex << std::endl; //output the converted command
		}
	}

	return 0;
}