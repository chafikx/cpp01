#include "Zombie.hpp"

// Stack on purpose: the zombie is only used inside this function,
// so it is destroyed automatically at the closing brace, no delete needed.
void randomChump(std::string name)
{
	Zombie chump(name);

	chump.announce();
}
