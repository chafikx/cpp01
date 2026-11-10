#include <iostream>
#include "Weapon.hpp"
#include "HumanA.hpp"
#include "HumanB.hpp"

int main(void)
{
	std::cout << "--- subject test ---" << std::endl;
	{
		Weapon club = Weapon("crude spiked club");
		HumanA bob("Bob", club);
		bob.attack();
		club.setType("some other type of club");
		bob.attack();
	}
	{
		Weapon club = Weapon("crude spiked club");
		HumanB jim("Jim");
		jim.setWeapon(club);
		jim.attack();
		club.setType("some other type of club");
		jim.attack();
	}

	std::cout << "--- HumanB unarmed, then armed ---" << std::endl;
	{
		Weapon axe("rusty axe");
		HumanB sam("Sam");
		sam.attack();
		sam.setWeapon(axe);
		sam.attack();
		axe.setType("sharpened axe");
		sam.attack();
	}

	std::cout << "--- one weapon shared by A and B ---" << std::endl;
	{
		Weapon bat("wooden bat");
		HumanA ann("Ann", bat);
		HumanB ben("Ben");
		ben.setWeapon(bat);
		ann.attack();
		ben.attack();
		bat.setType("nailed bat");
		ann.attack();
		ben.attack();
	}
	return 0;
}
