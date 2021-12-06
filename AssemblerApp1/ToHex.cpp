#include "ToHex.h"

//function which reads the users command and then converts it into binary notation | returns a string
std::string ToHex::convertCMD(std::vector<std::string>& cmd)
{
	std::stringstream hexString; //stringstream used to store the hexadecimal value

	std::string binVal; //string that will store the final binary value of the whole command
	std::string binValOP; //string that will be used to store the binary value of the Opcode
	std::string binValDestReg; //string that will be used to store the binary value of the Destination Register
	std::string binValSrcReg; //string that will be used to store the binary value of the Source Register/Value

	std::string hexAddress; //string used to store the address (should be provided in hex so does not need conversion)
	std::string hexVal; //string used to store the converted hex value of a decimal value

	bool validArgs = true;
	bool isJMP = false;
	std::string error = "";

	binValOP = getOpcode(cmd, validArgs, isJMP, error); //get the opcode | supply the whole vector so that its size can be checked for num of arguments

	if (cmd[0] == "ADD" && validArgs)
	{
		//determine type of ADD : dest & src || dest & val
		binValDestReg = getDestReg(cmd[1], validArgs, error);
		binValSrcReg = getSrcReg(cmd[2], validArgs, error);

		if (binValSrcReg == "101") //if srcreg is 101 then a value is to be contained in an extension word.
		{
			Utilities utils;
			hexVal = utils.convertDecToHex(cmd[2]); //convert the value to hexadecimal
		}
	}
	else if (cmd[0] == "MOVE" && validArgs)
	{
		//determine type of MOVE : dest & src || dest & val
		binValDestReg = getDestReg(cmd[1], validArgs, error);
		binValSrcReg = getSrcReg(cmd[2], validArgs, error);

		if (binValSrcReg == "101" && validArgs) //extension word
		{
			Utilities utils; 
			hexVal = utils.convertDecToHex(cmd[2]);
		}
	}
	else if (cmd[0] == "STORE" && validArgs)
	{
		//STORE : addr & src
		hexAddress = getAddress(cmd[1], validArgs, error);
		binValDestReg = "110"; //dest reg is 110 indicating 2 extension words
		binValSrcReg = getSrcReg(cmd[2], validArgs, error);
	}
	else if (cmd[0] == "LOAD" && validArgs)
	{
		//LOAD : dest & addr
		binValDestReg = getDestReg(cmd[1], validArgs, error);
		binValSrcReg = "110"; //dest reg is 110 indicating 2 extension words
		hexAddress = getAddress(cmd[2], validArgs, error);
	}
	else if (isJMP)
	{
		//JUMP : jump & addr
		hexAddress = getAddress(cmd[1], validArgs, error);
	}

	if (validArgs && !isJMP) //if arguments are valid and is not a jump
	{
		binVal = binValOP + binValDestReg + binValSrcReg; //combine the individual parts

		std::bitset<8> set(binVal); //create a bitset
		hexString << std::hex << std::uppercase << set.to_ulong(); //convert the binary value to hexadecimal
		
		if (binValSrcReg == "101") // if src register is 101 then an extension word was used
		{
			hexString << " " << hexVal; // add hex val to the string stream
		}
		else if (binValDestReg == "110") //if dest reg is 110 then 2 extension words were used
		{
			hexString << " " << hexAddress; // add hex address to the string stream
		}
		else if (binValSrcReg == "110") //if src reg is 110 then 2 extension words were used
		{
			hexString << " " << hexAddress; // add hex address to the string stream
		}
	} 
	else if (validArgs && isJMP) //if arguments are valid and is a jump
	{
		binVal = binValOP;
		std::bitset<8> set(binVal); //create a bitset
		hexString << std::hex << std::uppercase << set.to_ulong(); //convert the binary value to hexadecimal
		hexString << " " << hexAddress; //add the address to the string stream
	}
	else // arguments were not valid
	{
		hexString.clear(); //clear the stringstream
		hexString << error; //get last error
	}

	return hexString.str(); //return the hex value as a string
}

std::string ToHex::getOpcode(std::vector<std::string>& cmd, bool& args, bool& jump, std::string& err)
{
	std::string binVal; //string used to store the opcodes binary value

	if (cmd[0] == "ADD" && cmd.size() == 3) //ADD command | requires 3 arguments
	{
		binVal = "00";
	}
	else if (cmd[0] == "MOVE" && cmd.size() == 3) //MOVE command | requires 3 arguments
	{
		binVal = "01";
	}
	else if (cmd[0] == "STORE" && cmd.size() == 3) //STORE command | requires 3 arguments
	{
		binVal = "01";
	}
	else if (cmd[0] == "LOAD" && cmd.size() == 3) //LOAD command | requires 3 arguments
	{
		binVal = "01";
	}
	else if (cmd[0] == "JMP" && cmd.size() == 2) //JMP command | requires 2 arguments
	{
		jump = true;
		binVal = "10000000";
	}
	else if (cmd[0] == "JPZ" && cmd.size() == 2) //JPZ command | requires 2 arguments
	{
		jump = true;
		binVal = "10000001";
	}
	else if (cmd[0] == "JPP" && cmd.size() == 2) //JPP command | requires 2 arguments
	{
		jump = true;
		binVal = "10000010";
	}
	else if (cmd[0] == "JPN" && cmd.size() == 2) //JPN command | requires 2 arguments
	{
		jump = true;
		binVal = "10000011";
	}
	else if (cmd.size() != 3) //check if 3 arguments were given, if not then tell the user that they supplied invalid arguments
	{
		args = false;
		err = "Invalid number of arguments for the given command, try 'help' for more information.";
		return "0";
	}
	else //else the instruction was invalid
	{
		args = false;
		err = "Invalid instruction, try 'help' for more information.";
		return "0";
	}
	return binVal; //return the opcodes binary value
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
	std::string binVal;

	if (cmd == "A")
	{
		binVal = "000";
	}
	else if (cmd == "B")
	{
		binVal = "001";
	}
	else if (cmd == "C")
	{
		binVal = "010";
	}
	else if (cmd == "D")
	{
		binVal = "011";
	}
	else if (cmd == "E")
	{
		binVal = "100";
	}
	else
	{
		if (utils.isNum(cmd))
		{
			binVal = "101"; //return 101 indicating the value is in one extension word.
		}
		else
		{
			args = false;
			err = "Invalid source register, source register can be: A,B,C,D,E";
			return "0";
		}
	}
	return binVal;
}

//Function to check if a given hexadecimal address is valid.
std::string ToHex::getAddress(std::string addr, bool& args, std::string& err)
{
	Utilities utils;
	if (utils.isAlphaNum(addr)) //check if the address is alphanumeric
	{
		addr = utils.convertToLittleEndian(addr);
		return addr;
	}
	err = "Invalid address, address should be a hexadecimal value.";
	return "";
}