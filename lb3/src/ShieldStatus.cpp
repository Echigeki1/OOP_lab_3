#include "ShieldStatus.h"
#include <algorithm>

using namespace std;


ShieldStatus::ShieldStatus(int blockedDamage) : BlockedDamage(max(1, blockedDamage)), Broken(false)
{
}


string ShieldStatus::GetName() const
{
	return "Щит";
}


int ShieldStatus::GetStrength() const
{
	return BlockedDamage;
}


void ShieldStatus::Merge(const Status& other)
{
	BlockedDamage += other.GetStrength();
}


int ShieldStatus::OnTurnEnd()
{
	return 0;
}


bool ShieldStatus::IsExpired() const
{
	return Broken;
}


bool ShieldStatus::BlocksMovement() const
{
	return false;
}


bool ShieldStatus::TryBlockAbility()
{
	return false;
}


int ShieldStatus::AbsorbDamage(int damage)
{
	if (damage < BlockedDamage)
	{
		BlockedDamage -= damage;
		return 0;
	}

	int passedDamage = damage - BlockedDamage;
	BlockedDamage = 0;
	Broken = true;
	return passedDamage;
}