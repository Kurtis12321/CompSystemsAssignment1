#include "FromHex.h"

//A function to decode hexadecimal notation to assembly language
std::string FromHex::convertHex(const std::vector<std::string>& hexVec)
{
	std::string bin; //used to store the converted hex in binary
	std::string extReg; //used to store anything from an extension register (eg. a value or address)
	std::string assemblyCMD; //used to store the assembly command

	std::string err; //passed to methods to get an error msg if there is one
	bool validArgs = true; //bool used to pass to methods to check if args are still valid

	bool addr = false; //temp

	std::stringstream assemblyStr; //stringstream used to assemble the final assembly cmd and return it to main

	if (hexVec.size() > 2) // if vector has more than 2 elements then it has an address that needs to be converted to big endian
	{
		std::string hexString = "";
		for (int i = 1; i < hexVec.size(); i++) //start at 1 to skip the first element becuase only the address is in little endian
		{
			hexString += hexVec[i];
		}
		extReg = Utilities::convertEndian(hexString); //put the hexstring into the ext reg
		extReg = extReg.substr(0, 2) + extReg.substr(3, 4); //remove space
	}
	else if (hexVec.size() == 2)
	{
		extReg = hexVec[1];
	}

	//convert the hex to binary to decode it
	bin = Utilities::convertHexToBin(hexVec[0]);

	//convert the binary to assembly
	assemblyCMD = convertBinToAssembly(bin, extReg, err, validArgs);

	if (!validArgs) //if there were invalid args then return the error msg
	{
		assemblyStr.clear();
		assemblyStr << err;
	}
	else
	{
		assemblyStr << assemblyCMD;
	}

	return assemblyStr.str();
}

//A function to convert binary to assembly
std::string FromHex::convertBinToAssembly(const std::string& binStr, const std::string& extReg, std::string& err, bool& validArgs)
{
	std::string opcode;
	std::string destReg;
	std::string srcReg;
	std::string assemblyOP;
	std::string assemblyDest;
	std::string assemblySrc;
	std::string assemblyExt;
	std::string assemblyCMD;

	bool flag = false; //bool used to pass to getDestReg & getSrcReg to check if it was a val or addr

	opcode = binStr.substr(0, 2); //get the opcode from the binary string (first 2 characters)
	destReg = binStr.substr(2, 3); //get the destination register (3,4,5 characters)
	srcReg = binStr.substr(5, 3); //get the source register (6,7,8 characters)

	if (opcode == "00") //ADD DestReg SrcReg/Value
	{
		assemblyOP = "ADD";
		assemblyDest = getDestReg(destReg, err, flag, validArgs); //get destination register
		assemblySrc = getSrcReg(srcReg, err, flag, validArgs); //get source register

		if (flag) //src reg was 101 (src reg is a value not a reg)
		{
			assemblyExt = Utilities::convertHexToDec(extReg); //convert the value in the ext register to decimal
			assemblyCMD = assemblyOP + " " + assemblyDest + " " + assemblyExt;
		}
		else
		{
			assemblyCMD = assemblyOP + " " + assemblyDest + " " + assemblySrc + " " + assemblyExt;
		}
	}
	else if (opcode == "01") //MOVE DestReg SrcReg/Value | Store Addr SrcReg | Load DestReg Addr | 
	{
		assemblyDest = getDestReg(destReg, err, flag, validArgs); //get destination register
		assemblySrc = getSrcReg(srcReg, err, flag, validArgs); //get source register

		if (flag)
		{
			if (assemblyDest == "EXT") //STORE ADDR SRCREG
			{
				assemblyOP = "STORE";
				assemblyExt = Utilities::getAddress(extReg, validArgs, err); //get address
				assemblyCMD = assemblyOP + " " + assemblyExt + " " + assemblySrc;
			}
			else if (assemblySrc == "EXT")
			{
				if (srcReg == "110")
				{
					assemblyOP = "LOAD"; //LOAD DESTREG ADDR
					assemblyExt = Utilities::getAddress(extReg, validArgs, err); //get address
				}
				else
				{
					assemblyOP = "MOVE"; //MOVE DESTREG VALUE
					assemblyExt = Utilities::convertHexToDec(extReg); //get address
				}
				assemblyCMD = assemblyOP + " " + assemblyDest + " " + assemblyExt;
			}
		}
		else
		{
			assemblyOP = "MOVE"; //MOVE DESTREG SRCREG

			assemblyCMD = assemblyOP + " " + assemblyDest + " " + assemblySrc;
		}
	}
	else if (opcode == "10") //JMP Addr | JPZ Addr | JPP Addr | JPN Addr
	{
		assemblyExt = Utilities::getAddress(extReg, validArgs, err);
		if (srcReg == "000")
		{
			assemblyOP = "JMP";
		}
		else if (srcReg == "001")
		{
			assemblyOP = "JPZ";
		}
		else if (srcReg == "010")
		{
			assemblyOP = "JPP";
		}
		else if (srcReg == "011")
		{
			assemblyOP = "JPN";
		}
		assemblyCMD = assemblyOP + " " + assemblyExt;
	}
	else
	{
		validArgs = false;
		err = "DECODING: Invalid opcode";
	}

	return assemblyCMD;
}

//A function to decode the destination register from binary to assembly
std::string FromHex::getDestReg(std::string& destReg, std::string& err, bool& flag, bool& validArgs)
{
	std::string destRegAssembly = "";

	if (destReg == "000")
	{
		destRegAssembly = "A";
	}
	else if (destReg == "001")
	{
		destRegAssembly = "B";
	}
	else if (destReg == "010")
	{
		destRegAssembly = "C";
	}
	else if (destReg == "011")
	{
		destRegAssembly = "D";
	}
	else if (destReg == "100")
	{
		destRegAssembly = "E";
	}
	else if (destReg == "110")
	{
		destRegAssembly = "EXT";
		flag = true; //Val is in extension register (is an address not a register)
	}
	else
	{
		validArgs = false;
		err = "DECODING: Invalid destination register";
	}
	return destRegAssembly;
}

//A function to decode the source register from binary to assembly
std::string FromHex::getSrcReg(std::string& srcReg, std::string& err, bool& flag, bool& validArgs)
{
	std::string srcRegAssembly = "";

	if (srcReg == "000")
	{
		srcRegAssembly = "A";
	}
	else if (srcReg == "001")
	{
		srcRegAssembly = "B";
	}
	else if (srcReg == "010")
	{
		srcRegAssembly = "C";
	}
	else if (srcReg == "011")
	{
		srcRegAssembly = "D";
	}
	else if (srcReg == "100")
	{
		srcRegAssembly = "E";
	}
	else if (srcReg == "101" || srcReg == "110")
	{
		srcRegAssembly = "EXT";
		flag = true; //Val is in extension register (is an address or value not a register)
	}
	else
	{
		validArgs = false;
		err = "DECODING: Invalid source register";
	}

	return srcRegAssembly;
}