#pragma once
#include <string>

class Status
{
public:
	virtual ~Status() = default;

	virtual std::string GetName() const = 0;
	virtual int GetStrength() const = 0;
	virtual void Merge(const Status& other) = 0;
	virtual int OnTurnEnd() = 0;
	virtual bool IsExpired() const = 0;
	virtual bool BlocksMovement() const = 0;
	virtual bool TryBlockAbility() = 0;
	virtual int AbsorbDamage(int damage) = 0;
};