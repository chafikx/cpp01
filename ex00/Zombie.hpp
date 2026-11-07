#ifndef ZOMBIE_HPP
# define ZOMBIE_HPP

# include <string>

class Zombie
{
public:
	Zombie(std::string name);
	~Zombie();

	void announce(void);

private:
	std::string _name;
};

// Heap: the caller owns the zombie and must delete it.
Zombie*	newZombie(std::string name);
// Stack: the zombie lives and dies inside the function.
void	randomChump(std::string name);

#endif
