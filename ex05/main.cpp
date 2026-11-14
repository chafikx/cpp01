#include <iostream>
#include "Harl.hpp"

int main(void)
{
	Harl harl;

	std::cout << "--- every level ---" << std::endl;
	harl.complain("DEBUG");
	harl.complain("INFO");
	harl.complain("WARNING");
	harl.complain("ERROR");

	std::cout << "--- unknown levels ---" << std::endl;
	harl.complain("debug");
	harl.complain("");
	harl.complain("CRITICAL");
	harl.complain("ERROR ");

	std::cout << "--- Harl complains a lot ---" << std::endl;
	const char *levels[] = {"ERROR", "DEBUG", "WARNING", "INFO", "ERROR", "ERROR"};
	for (int i = 0; i < 6; i++)
		harl.complain(levels[i]);
	return 0;
}
