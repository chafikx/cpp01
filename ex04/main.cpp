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

	if (s1.empty())
		return fail("s1 must not be empty");

	std::ifstream in(filename.c_str(), std::ios::in | std::ios::binary);
	if (!in.is_open())
		return fail("cannot open '" + filename + "' for reading");

	// A directory opens fine but fails on the first read (badbit),
	// whereas an empty file only reaches eof.
	in.peek();
	if (in.bad())
		return fail("cannot read '" + filename + "'");

	std::ostringstream buffer;
	buffer << in.rdbuf();
	if (in.bad())
		return fail("error while reading '" + filename + "'");

	const std::string outName = filename + ".replace";
	std::ofstream out(outName.c_str(), std::ios::out | std::ios::binary | std::ios::trunc);
	if (!out.is_open())
		return fail("cannot open '" + outName + "' for writing");

	out << replaceAll(buffer.str(), s1, s2);
	out.flush();
	if (out.fail())
		return fail("error while writing '" + outName + "'");
	return 0;
}
