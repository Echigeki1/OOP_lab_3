#pragma once
#include <string>

class Robot;
class Field;
class GameLog;

class Ability
{
public:
	virtual ~Ability() = default;

	virtual std::string GetName() const = 0;
	virtual std::string GetDescription() const = 0;
	virtual std::string GetUpgradeDescription() const = 0;
	virtual int GetEnergyCost() const = 0;
	virtual bool NeedsTarget() const = 0;
	virtual bool CanUse(const Robot& user, const Field& field, int targetRow, int targetColumn) const = 0;
	virtual void Use(Robot* user, Field& field, GameLog& log, int targetRow, int targetColumn) = 0;
	virtual void Upgrade() = 0;
};