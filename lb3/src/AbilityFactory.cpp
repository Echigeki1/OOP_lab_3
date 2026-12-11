#include "AbilityFactory.h"
#include <cstdlib>
#include "AreaStrikeAbility.h"
#include "HealAbility.h"
#include "LongStrikeAbility.h"
#include "TeleportAbility.h"

using namespace std;


AbilityFactory::~AbilityFactory()
{
	for (Ability* ability : CreatedAbilities)
		delete ability;
}


Ability* AbilityFactory::Remember(Ability* ability)
{
	CreatedAbilities.push_back(ability);
	return ability;
}


vector<Ability*> AbilityFactory::CreateAllAbilities()
{
	vector<Ability*> abilities;

	abilities.push_back(Remember(new AreaStrikeAbility()));
	abilities.push_back(Remember(new LongStrikeAbility()));
	abilities.push_back(Remember(new HealAbility()));
	abilities.push_back(Remember(new TeleportAbility()));

	return abilities;
}


Ability* AbilityFactory::CreateRandomEnemyAbility()
{
	if (rand() % 2 == 0)
		return Remember(new HealAbility());

	return Remember(new TeleportAbility());
}


Ability* AbilityFactory::CreateByName(const string& name)
{
	for (Ability* ability : CreateAllAbilities())
		if (ability->GetName() == name)
			return ability;

	return nullptr;
}