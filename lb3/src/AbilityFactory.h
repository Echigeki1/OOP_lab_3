#pragma once
#include <string>
#include <vector>
#include "Ability.h"

class AbilityFactory
{
private:
	std::vector<Ability*> CreatedAbilities;

	Ability* Remember(Ability* ability);

public:
	AbilityFactory() = default;
	AbilityFactory(const AbilityFactory& other) = delete;
	AbilityFactory& operator=(const AbilityFactory& other) = delete;
	~AbilityFactory();

	std::vector<Ability*> CreateAllAbilities();
	Ability* CreateRandomEnemyAbility();
	Ability* CreateByName(const std::string& name);
};