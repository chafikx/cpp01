#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "replaceAll.hpp"

static int fail(const std::string &message)
{
	std::cerr << "Error: " << message << std::endl;
	return 1;
}

int main(int argc, char **argv)
{
	if (argc != 4)
	{
		std::cerr << "Usage: " << argv[0] << " <filename> <s1> <s2>" << std::endl;
		return 1;
	}

	const std::string filename = argv[1];
	const std::string s1 = argv[2];
	const std::string s2 = argv[3];

	std::ifstream in(filename.c_str(), std::ios::in | std::ios::binary);
	if (!in.is_open())
		return fail("cannot open '" + filename + "' for reading");

	std::ostringstream buffer;
	buffer << in.rdbuf();

	const std::string outName = filename + ".replace";
	std::ofstream out(outName.c_str(), std::ios::out | std::ios::binary | std::ios::trunc);
	if (!out.is_open())
		return fail("cannot open '" + outName + "' for writing");

	out << replaceAll(buffer.str(), s1, s2);
	return 0;
}
