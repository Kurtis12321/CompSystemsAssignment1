#include <iostream>
#include <string>
#include <vector>

std::string convertCMD(std::vector<std::string>& cmd);

std::string getOpcode(std::vector<std::string>& cmd, bool &args, bool& jump, std::string& err);
std::string getDestReg(std::string& cmd, bool &args, std::string& err);
std::string getSrcReg(std::string& cmd, bool &args, std::string& err);

bool isNum(const std::string& cmd);
std::vector<std::string> split(const std::string& cmd, char delim);

int main()
{
	bool running = true; //boolean to check if the application is running

	const char DELIMINATOR = ' '; //constant char used as a deliminator to determine where to split the command

	std::string cmd = ""; //string used to store the entered command
	std::string hex = ""; //string used to store the final hex notation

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
			std::vector<std::string> cmdVec = split(cmd, DELIMINATOR); //vector used to store the split command
			hex = convertCMD(cmdVec); //convert the command to hex
			std::cout << hex << std::endl; //output the converted command
		}
	}

	return 0;
}

/*

********************************* IMPORTANT - CHECK ENDIANESS *********************************

*/
//function which reads the users command and then converts it into the correct hexadecimal notation | returns a string
std::string convertCMD(std::vector<std::string>& cmd)
{
	std::string hexVal; //string that will store the final hexadecimal value of the whole command
	std::string hexValOP; //string that will be used to store the hexadecimal value of the Opcode
	std::string hexValDestReg; //string that will be used to store the hexadecimal value of the Destination Register/Address
	std::string hexValSrcReg; //string that will be used to store the hexadecimal value of the Source Register/Value/Address

	bool validArgs = true;
	bool isJMP = false;
	std::string error = "";

	hexValOP = getOpcode(cmd, validArgs, isJMP, error); //get the opcode | supply the whole vector so that its size can be checked for num of arguments

	//check for valid arguments to prevent vector being out of bounds and crashing also check if it is a jump cmd
	if (validArgs && !isJMP) 
		hexValDestReg = getDestReg(cmd[1], validArgs, error); //get the destination register
	if (validArgs && !isJMP)
		hexValSrcReg = getSrcReg(cmd[2], validArgs, error); //get the source register
	if (validArgs)
	{
		hexVal = hexValOP + hexValDestReg + hexValSrcReg; //combine the individual parts
	}
	else
	{
		hexVal = error; //get last issue
	}

	return hexVal; //return the hex value
}

std::string getOpcode(std::vector<std::string>& cmd, bool &args, bool &jump, std::string& err)
{
	std::string hexVal; //string used to store the opcodes hex value

	if (cmd[0] == "ADD" && cmd.size() == 3) //ADD command | requires 3 arguments
	{
		hexVal = "00";
	}
	else if (cmd[0] == "MOVE" && cmd.size() == 3) //MOVE command | requires 3 arguments
	{
		hexVal = "01";
	}
	else if (cmd[0] == "STORE" && cmd.size() == 3) //STORE command | requires 3 arguments
	{
		hexVal = "01";
	}
	else if (cmd[0] == "LOAD" && cmd.size() == 3) //LOAD command | requires 3 arguments
	{
		hexVal = "01";
	}
	else if (cmd[0] == "JMP") //JMP command
	{
		jump = true;
		hexVal = "10000000";
	}
	else if (cmd[0] == "JPZ") //JPZ command
	{
		jump = true;
		hexVal = "10000001";
	}
	else if (cmd[0] == "JPP") //JPP command
	{
		jump = true;
		hexVal = "10000010";
	}
	else if (cmd[0] == "JPN") //JPN command
	{
		jump = true;
		hexVal = "10000011";
	}
	else if (cmd.size() != 3) //check if 3 arguments were given, if not then tell the user that they supplied invalid arguments
	{
		args = false;
		err = "Invalid number of arguments for the given command.";
		return "0";
	}
	else //else the instruction was invalid
	{
		args = false;
		err = "Invalid instruction, valid instructions: ADD,MOVE,STORE,LOAD,JMP,JPZ,JPP,JPN";
		return "0";
	}
	return hexVal; //return the opcodes hex value
}

std::string getDestReg(std::string& cmd, bool &args, std::string& err)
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
		args = false;
		err = "Invalid destination register, destination register can be: A,B,C,D,E";
		return "0";
	}
	return hexVal;
}

std::string getSrcReg(std::string& cmd, bool &args, std::string& err)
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
			char hexString[20]; //array to store hex number
			int cmdLength = cmd.length(); //get the length of the decimal num
			_itoa_s(std::stoi(cmd), hexString, 16); //convert the number to hex | (stoi = convert str to int)
			hexString[cmdLength + 1] = '/0'; //add zero terminator to the hex char array
			hexVal = hexString;
		}
		else
		{
			args = false;
			err = "Invalid source register, source register can be: A,B,C,D,E";
			return "0";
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
std::vector<std::string> split(const std::string& cmd, char delim) {
	std::vector<std::string> elements; //vector to store the elements of the string
	std::size_t start = 0, end = 0; //size_t to count the parts of the string
	while ((end = cmd.find(delim, start)) != std::string::npos) { //loop through each word in the command and add them to the vector (seperated by the provided deliminator)
		elements.push_back(cmd.substr(start, end - start));//add the elements to the vector
		start = end + 1;
	}
	elements.push_back(cmd.substr(start)); //add the elements to the vector
	return elements; //return the result
}