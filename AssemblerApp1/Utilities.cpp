#include "Utilities.h"

//check if a string is numeric.
bool Utilities::isNum(const std::string& cmd)
{
	for (char const& c : cmd) //loop through each character 
	{
		if (std::isdigit(c) == 0) return false; //check if it is a digit, if it isn't return false
	}
	return true;
}

//function to split a string | used to seperate the users command input | returns a vector
std::vector<std::string> Utilities::split(const std::string& cmd, char delim) {
	std::vector<std::string> elements; //vector to store the elements of the string
	std::size_t start = 0, end = 0; //size_t to count the parts of the string
	while ((end = cmd.find(delim, start)) != std::string::npos) { //loop through each word in the command and add them to the vector (seperated by the provided deliminator)
		elements.push_back(cmd.substr(start, end - start));//add the elements to the vector
		start = end + 1;
	}
	elements.push_back(cmd.substr(start)); //add the elements to the vector
	return elements; //return the result
}