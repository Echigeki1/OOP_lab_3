#pragma once
#include <string>
#include "Status.h"

class OverloadStatus : public Status
{
private:
	bool Used;

public:
	OverloadStatus();

	std::string GetName() const override;
	int GetStrength() const override;
	void Merge(const Status& other) override;
	int OnTurnEnd() override;
	bool IsExpired() const override;
	bool BlocksMovement() const override;
	bool TryBlockAbility() override;
	int AbsorbDamage(int damage) override;
};