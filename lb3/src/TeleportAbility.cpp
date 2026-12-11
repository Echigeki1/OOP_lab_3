#include "TeleportAbility.h"
#include <algorithm>
#include "Field.h"
#include "GameLog.h"
#include "Robot.h"

using namespace std;

const int TeleportRange = 5;
const int TeleportStartEnergyCost = 40;
const int TeleportEnergyCostUpgrade = 10;
const int TeleportMinEnergyCost = 10;


TeleportAbility::TeleportAbility() : EnergyCost(TeleportStartEnergyCost)
{
}


string TeleportAbility::GetName() const
{
	return "Телепортация";
}


string TeleportAbility::GetDescription() const
{
	return GetName() + " (на выбранную клетку, дальность " + to_string(TeleportRange)
		+ ", энергия " + to_string(EnergyCost) + ")";
}


string TeleportAbility::GetUpgradeDescription() const
{
	return "энергия -" + to_string(TeleportEnergyCostUpgrade);
}


int TeleportAbility::GetEnergyCost() const
{
	return EnergyCost;
}


bool TeleportAbility::NeedsTarget() const
{
	return true;
}


bool TeleportAbility::CanUse(const Robot& user, const Field& field, int targetRow, int targetColumn) const
{
	if (!field.IsInside(targetRow, targetColumn))
		return false;

	const Cell& targetCell = field.GetCell(targetRow, targetColumn);

	if (!targetCell.IsPassable() || targetCell.HasRobot())
		return false;

	return field.GetDistance(user.Row, user.Column, targetRow, targetColumn) <= TeleportRange;
}


void TeleportAbility::Use(Robot* user, Field& field, GameLog& log, int targetRow, int targetColumn)
{
	field.MoveRobot(user, targetRow, targetColumn);
	log.LogTeleport(*user, targetRow, targetColumn);
}


void TeleportAbility::Upgrade()
{
	EnergyCost = max(TeleportMinEnergyCost, EnergyCost - TeleportEnergyCostUpgrade);
}