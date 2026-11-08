#ifndef ZOMBIE_HPP
# define ZOMBIE_HPP

# include <string>

class Zombie
{
public:
	Zombie(void);
	~Zombie();

	void setName(std::string name);
	void announce(void);

private:
	std::string _name;
};

// Allocates N zombies in a single allocation, all named "name".
// The caller must free them with delete[]. Returns NULL if N <= 0.
Zombie*	zombieHorde(int N, std::string name);

#endif
