#include "AreaStrikeAbility.h"
#include "Field.h"
#include "GameLog.h"
#include "OverloadStatus.h"
#include "Robot.h"

using namespace std;

const int AreaStrikeDamage = 15;
const int AreaStrikeEnergyCost = 40;
const int AreaStrikeStartRadius = 1;


AreaStrikeAbility::AreaStrikeAbility() : Radius(AreaStrikeStartRadius)
{
}


vector<Robot*> AreaStrikeAbility::FindTargets(const Robot& user, const Field& field) const
{
	vector<Robot*> targets;

	for (Robot* robot : field.GetRobotsInRadius(user.Row, user.Column, Radius))
		if (robot != &user && robot->IsAlive())
			targets.push_back(robot);

	return targets;
}


string AreaStrikeAbility::GetName() const
{
	return "Удар вокруг";
}


string AreaStrikeAbility::GetDescription() const
{
	return GetName() + " (урон " + to_string(AreaStrikeDamage) + " всем вокруг и перегрузка, радиус "
		+ to_string(Radius) + ", энергия " + to_string(AreaStrikeEnergyCost) + ")";
}


string AreaStrikeAbility::GetUpgradeDescription() const
{
	return "радиус +1";
}


int AreaStrikeAbility::GetEnergyCost() const
{
	return AreaStrikeEnergyCost;
}


bool AreaStrikeAbility::NeedsTarget() const
{
	return false;
}


bool AreaStrikeAbility::CanUse(const Robot& user, const Field& field, int, int) const
{
	return !FindTargets(user, field).empty();
}


void AreaStrikeAbility::Use(Robot* user, Field& field, GameLog& log, int, int)
{
	for (Robot* target : FindTargets(*user, field))
	{
		int damage = user->DealDamage(target, AreaStrikeDamage);
		log.LogAttack(*user, *target, damage);

		if (target->IsAlive())
			target->AddStatus(new OverloadStatus());
	}
}


void AreaStrikeAbility::Upgrade()
{
	Radius++;
}