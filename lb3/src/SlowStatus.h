#pragma once
#include <string>
#include "Status.h"

class SlowStatus : public Status
{
private:
	int RemainingTurns;
	bool AppliedThisTurn;

public:
	explicit SlowStatus(int turns);

	std::string GetName() const override;
	int GetStrength() const override;
	void Merge(const Status& other) override;
	int OnTurnEnd() override;
	bool IsExpired() const override;
	bool BlocksMovement() const override;
	bool TryBlockAbility() override;
	int AbsorbDamage(int damage) override;
};