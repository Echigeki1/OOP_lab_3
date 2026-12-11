#include "LongStrikeAbility.h"
#include "BurningStatus.h"
#include "Field.h"
#include "GameLog.h"
#include "Robot.h"

using namespace std;

const int LongStrikeStartDamage = 25;
const int LongStrikeDamageUpgrade = 10;
const int LongStrikeRange = 3;
const int LongStrikeEnergyCost = 30;
const int LongStrikeBurningTurns = 3;


LongStrikeAbility::LongStrikeAbility() : Damage(LongStrikeStartDamage)
{
}


string LongStrikeAbility::GetName() const
{
	return "Дальний удар";
}


string LongStrikeAbility::GetDescription() const
{
	return GetName() + " (урон " + to_string(Damage) + " выбранному роботу и горение на "
		+ to_string(LongStrikeBurningTurns) + " хода, дальность " + to_string(LongStrikeRange)
		+ ", энергия " + to_string(LongStrikeEnergyCost) + ")";
}


string LongStrikeAbility::GetUpgradeDescription() const
{
	return "урон +" + to_string(LongStrikeDamageUpgrade);
}


int LongStrikeAbility::GetEnergyCost() const
{
	return LongStrikeEnergyCost;
}


bool LongStrikeAbility::NeedsTarget() const
{
	return true;
}


bool LongStrikeAbility::CanUse(const Robot& user, const Field& field, int targetRow, int targetColumn) const
{
	if (!field.IsInside(targetRow, targetColumn))
		return false;

	const Cell& targetCell = field.GetCell(targetRow, targetColumn);

	if (!targetCell.HasRobot() || targetCell.GetRobot() == &user)
		return false;

	return field.GetDistance(user.Row, user.Column, targetRow, targetColumn) <= LongStrikeRange;
}


void LongStrikeAbility::Use(Robot* user, Field& field, GameLog& log, int targetRow, int targetColumn)
{
	Robot* target = field.GetCell(targetRow, targetColumn).GetRobot();
	int damage = user->DealDamage(target, Damage);
	log.LogAttack(*user, *target, damage);

	if (target->IsAlive())
		target->AddStatus(new BurningStatus(LongStrikeBurningTurns));
}


void LongStrikeAbility::Upgrade()
{
	Damage += LongStrikeDamageUpgrade;
}