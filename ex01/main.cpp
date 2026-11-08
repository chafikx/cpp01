#include <iostream>
#include <new>
#include "Zombie.hpp"

static void testHorde(int N, std::string name)
{
	std::cout << "--- horde of " << N << " \"" << name << "\" ---" << std::endl;

	Zombie *horde = zombieHorde(N, name);

	if (horde == NULL)
	{
		std::cout << "zombieHorde returned NULL" << std::endl;
		return ;
	}
	for (int i = 0; i < N; i++)
		horde[i].announce();
	delete [] horde;
}

int main(void)
{
	try
	{
		testHorde(5, "Walker");
		testHorde(1, "Loner");
		testHorde(0, "Nobody");
		testHorde(-3, "Negative");
		testHorde(2, "");
	}
	catch (const std::bad_alloc &e)
	{
		std::cout << "allocation failed" << std::endl;
		return 1;
	}
	return 0;
}
