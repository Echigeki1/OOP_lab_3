#include "SlowStatus.h"
#include <algorithm>

using namespace std;


SlowStatus::SlowStatus(int turns) : RemainingTurns(max(1, turns)), AppliedThisTurn(true)
{
}


string SlowStatus::GetName() const
{
	return "Замедление";
}


int SlowStatus::GetStrength() const
{
	return RemainingTurns;
}


void SlowStatus::Merge(const Status& other)
{
	RemainingTurns += other.GetStrength();
}


int SlowStatus::OnTurnEnd()
{
	if (AppliedThisTurn)
		AppliedThisTurn = false;
	else
		RemainingTurns--;

	return 0;
}


bool SlowStatus::IsExpired() const
{
	return RemainingTurns <= 0;
}


bool SlowStatus::BlocksMovement() const
{
	return true;
}


bool SlowStatus::TryBlockAbility()
{
	return false;
}


int SlowStatus::AbsorbDamage(int damage)
{
	return damage;
}