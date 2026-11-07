#include <iostream>
#include "Zombie.hpp"

int main(void)
{
	std::cout << "--- stack zombie ---" << std::endl;
	{
		Zombie onStack("Stacky");
		onStack.announce();
		std::cout << "(leaving scope)" << std::endl;
	}

	std::cout << "--- heap zombie ---" << std::endl;
	Zombie *onHeap = newZombie("Heapy");
	onHeap->announce();
	std::cout << "(still alive after newZombie returned)" << std::endl;
	onHeap->announce();
	delete onHeap;

	std::cout << "--- randomChump ---" << std::endl;
	randomChump("Chump");
	std::cout << "(randomChump returned, Chump is already gone)" << std::endl;

	return 0;
}
