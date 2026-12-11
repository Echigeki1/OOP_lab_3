#include "BurningStatus.h"
#include <algorithm>

using namespace std;

const int BurnDamagePerTurn = 10;


BurningStatus::BurningStatus(int turns) : RemainingTurns(max(1, turns))
{
}


string BurningStatus::GetName() const
{
	return "Горение";
}


int BurningStatus::GetStrength() const
{
	return RemainingTurns;
}


void BurningStatus::Merge(const Status& other)
{
	RemainingTurns += other.GetStrength();
}


int BurningStatus::OnTurnEnd()
{
	RemainingTurns--;
	return BurnDamagePerTurn;
}


bool BurningStatus::IsExpired() const
{
	return RemainingTurns <= 0;
}


bool BurningStatus::BlocksMovement() const
{
	return false;
}


bool BurningStatus::TryBlockAbility()
{
	return false;
}


int BurningStatus::AbsorbDamage(int damage)
{
	return damage;
}