#pragma once
#include <string>
#include "Ability.h"

class LongStrikeAbility : public Ability
{
private:
	int Damage;

public:
	LongStrikeAbility();

	std::string GetName() const override;
	std::string GetDescription() const override;
	std::string GetUpgradeDescription() const override;
	int GetEnergyCost() const override;
	bool NeedsTarget() const override;
	bool CanUse(const Robot& user, const Field& field, int targetRow, int targetColumn) const override;
	void Use(Robot* user, Field& field, GameLog& log, int targetRow, int targetColumn) override;
	void Upgrade() override;
};