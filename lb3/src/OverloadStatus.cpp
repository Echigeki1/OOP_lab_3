#include "OverloadStatus.h"

using namespace std;


OverloadStatus::OverloadStatus() : Used(false)
{
}


string OverloadStatus::GetName() const
{
	return "Перегрузка";
}


int OverloadStatus::GetStrength() const
{
	return 0;
}


void OverloadStatus::Merge(const Status&)
{
}


int OverloadStatus::OnTurnEnd()
{
	return 0;
}


bool OverloadStatus::IsExpired() const
{
	return Used;
}


bool OverloadStatus::BlocksMovement() const
{
	return false;
}


bool OverloadStatus::TryBlockAbility()
{
	Used = true;
	return true;
}


int OverloadStatus::AbsorbDamage(int damage)
{
	return damage;
}