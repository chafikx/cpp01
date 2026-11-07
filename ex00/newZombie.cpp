#include "Zombie.hpp"

// Heap on purpose: the zombie must outlive this function.
// A stack zombie would be destroyed on return and the pointer would dangle.
Zombie* newZombie(std::string name)
{
	return new Zombie(name);
}
