#include <iostream>
#include <string>
#include <vector>

std::string readCMD(std::vector<std::string> inCMD);

std::string getOpcode(std::string& cmd);
std::string getDestReg(std::string& cmd);
std::string getSrcReg(std::string& cmd);

bool isNum(const std::string& cmd);

std::vector<std::string> split(const std::string& inCMD, char delim);

int main()
{
	bool running = true; //boolean to check if the application is running
	std::string cmd = ""; //string used to store the entered command
	std::string hex; //string used to store the final hex notation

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
			std::vector<std::string> cmdVec = split(cmd, ' '); //vector used to store the split command
			if (cmdVec.size() != 3) //Check that the command has the correct number of arguments supplied
			{
				std::cout << "Invalid args: " << cmdVec.size() << std::endl; // tell the user that the args they provided are invalid
			}
			else
			{
				hex = readCMD(cmdVec); //convert the command to hex
				std::cout << hex << std::endl; //output the converted command
			}
		}
	}

	return 0;
}

/*

********************************* IMPORTANT - CHECK ENDIANESS *********************************

*/
//function which reads the users command and then converts it into the correct hexadecimal notation | returns a string
std::string readCMD(std::vector<std::string> inCMD)
{
	std::string hexVal; //string that will store the final hexadecimal value of the command
	std::string hexValOP; //string that will be used to store the hexadecimal value of the Opcode
	std::string hexValDestReg; //string that will be used to store the hexadecimal value of the Destination Register
	std::string hexValSrcReg; //string that will be used to store the hexadecimal value of the Source Register

	hexValOP = getOpcode(inCMD[0]); //get the opcode
	hexValDestReg = getDestReg(inCMD[1]); //get the destination register
	hexValSrcReg = getSrcReg(inCMD[2]); //get the source register

	hexVal = hexValOP + hexValDestReg + hexValSrcReg; //combine the individual parts

	return hexVal;
}

std::string getOpcode(std::string& cmd)
{
	std::string hexVal;

	if (cmd == "ADD")
	{
		hexVal = "00";
	}
	else if (cmd == "MOVE")
	{
		hexVal = "01";
	}
	else if (cmd == "STORE")
	{
		hexVal = "01";
	}
	else if (cmd == "LOAD")
	{
		hexVal = "01";
	}
	else if (cmd == "JMP")
	{
		hexVal = "10000000";
	}
	else if (cmd == "JPZ")
	{
		hexVal = "10000001";
	}
	else if (cmd == "JPP")
	{
		hexVal = "10000010";
	}
	else if (cmd == "JPN")
	{
		hexVal = "10000011";
	}
	else
	{
		return "Invalid instruction, valid instructions: ADD,MOVE,STORE,LOAD,JMP,JPZ,JPP,JPN";
	}
	return hexVal;
}

std::string getDestReg(std::string& cmd)
{
	std::string hexVal;

	if (cmd == "A")
	{
		hexVal = "000";
	} 
	else if (cmd == "B")
	{
		hexVal = "001";
	}
	else if (cmd == "C")
	{
		hexVal = "010";
	}
	else if (cmd == "D")
	{
		hexVal = "011";
	}
	else if (cmd == "E")
	{
		hexVal = "100";
	}
	else
	{
		//check here if it is supposed to be a register or an address
		return "Invalid destination register, destination register can be: A,B,C,D,E";
	}
	return hexVal;
}

std::string getSrcReg(std::string& cmd)
{
	std::string hexVal;

	if (cmd == "A")
	{
		hexVal = "000";
	}
	else if (cmd == "B")
	{
		hexVal = "001";
	}
	else if (cmd == "C")
	{
		hexVal = "010";
	}
	else if (cmd == "D")
	{
		hexVal = "011";
	}
	else if (cmd == "E")
	{
		hexVal = "100";
	}
	else
	{
		if (isNum(cmd))
		{
			//convert dec number to hex
		}
		else
		{
			return "Invalid source register, source register can be: A,B,C,D,E";
		}
	}
	return hexVal;
}

//check if a string is numeric.
bool isNum(const std::string& cmd)
{
	for (char const& c : cmd) //loop through each character 
	{
		if (std::isdigit(c) == 0) return false; //check if it is a digit, if it isn't return false
	}
	return true;
}

//function to split a string | used to seperate the users command input | returns a vector
std::vector<std::string> split(const std::string& inCMD, char delim) {
	std::vector<std::string> elements; //vector to store the elements of the string
	std::size_t start = 0, end = 0; //size_t to count the parts of the string
	while ((end = inCMD.find(delim, start)) != std::string::npos) { //loop through each word in the command and add them to the vector (seperated by the provided deliminator)
		elements.push_back(inCMD.substr(start, end - start));//add the elements to the vector
		start = end + 1;
	}
	elements.push_back(inCMD.substr(start)); //add the elements to the vector
	return elements; //return the result
}