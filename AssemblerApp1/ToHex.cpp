#include "ToHex.h"

/*

********************************* IMPORTANT - CHECK ENDIANESS *********************************

*/
//function which reads the users command and then converts it into binary notation | returns a string
std::string ToHex::convertCMD(std::vector<std::string>& cmd)
{
	std::stringstream hexString; //stringstream used to store the hexadecimal value

	std::string binVal; //string that will store the final binary value of the whole command
	std::string binValOP; //string that will be used to store the binary value of the Opcode
	std::string binValDestReg; //string that will be used to store the binary value of the Destination Register - will hold the hex value if an address is given
	std::string binValSrcReg; //string that will be used to store the binary value of the Source Register/Value - will hold the hex value if an address is given

	bool validArgs = true;
	bool isJMP = false;
	std::string error = "";

	binValOP = getOpcode(cmd, validArgs, isJMP, error); //get the opcode | supply the whole vector so that its size can be checked for num of arguments

	//check for valid arguments to prevent vector being out of bounds and crashing also check if it is a jump cmd
	if (validArgs && !isJMP)
		binValDestReg = getDestReg(cmd[1], validArgs, error); //get the destination register
	if (validArgs && !isJMP)
		binValSrcReg = getSrcReg(cmd[2], validArgs, error); //get the source register
	if (validArgs)
	{
		binVal = binValOP + binValDestReg + binValSrcReg; //combine the individual parts

		std::bitset<8> set(binVal); //create a bitset
		hexString << std::hex << std::uppercase << set.to_ulong(); //convert the binary value to hexadecimal
	}
	else
	{
		binVal = error; //get last issue
	}

	return hexString.str(); //return the hex value
}

std::string ToHex::getOpcode(std::vector<std::string>& cmd, bool& args, bool& jump, std::string& err)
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

std::string ToHex::getDestReg(std::string& cmd, bool& args, std::string& err)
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

std::string ToHex::getSrcReg(std::string& cmd, bool& args, std::string& err)
{
	Utilities utils;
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
		if (utils.isNum(cmd))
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