#include "HealAbility.h"
#include "GameLog.h"
#include "Robot.h"
#include "ShieldStatus.h"

using namespace std;

const int HealAbilityStartAmount = 30;
const int HealAbilityUpgrade = 10;
const int HealAbilityEnergyCost = 30;


HealAbility::HealAbility() : HealedAmount(HealAbilityStartAmount)
{
}


string HealAbility::GetName() const
{
	return "Лечение";
}


string HealAbility::GetDescription() const
{
	return GetName() + " (+" + to_string(HealedAmount)
		+ " здоровья себе, излишек становится щитом, энергия " + to_string(HealAbilityEnergyCost) + ")";
}


string HealAbility::GetUpgradeDescription() const
{
	return "лечение +" + to_string(HealAbilityUpgrade);
}


int HealAbility::GetEnergyCost() const
{
	return HealAbilityEnergyCost;
}


bool HealAbility::NeedsTarget() const
{
	return false;
}


bool HealAbility::CanUse(const Robot&, const Field&, int, int) const
{
	return true;
}


void HealAbility::Use(Robot* user, Field&, GameLog& log, int, int)
{
	int restoredAmount = user->RestoreHP(HealedAmount);
	log.LogHeal(*user, *user, restoredAmount);

	int excessAmount = HealedAmount - restoredAmount;

	if (excessAmount > 0)
		user->AddStatus(new ShieldStatus(excessAmount));
}


void HealAbility::Upgrade()
{
	HealedAmount += HealAbilityUpgrade;
}