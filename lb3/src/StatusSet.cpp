#include "StatusSet.h"

using namespace std;


StatusSet::~StatusSet()
{
	Clear();
}


void StatusSet::RemoveExpired()
{
	size_t index = 0;

	while (index < Statuses.size())
	{
		if (Statuses[index]->IsExpired())
		{
			delete Statuses[index];
			Statuses.erase(Statuses.begin() + index);
		}
		else
			index++;
	}
}


void StatusSet::Add(Status* newStatus)
{
	if (newStatus == nullptr)
		return;

	for (Status* status : Statuses)
		if (status->GetName() == newStatus->GetName())
		{
			status->Merge(*newStatus);
			delete newStatus;
			return;
		}

	Statuses.push_back(newStatus);
}


bool StatusSet::CanMove() const
{
	for (const Status* status : Statuses)
		if (status->BlocksMovement())
			return false;

	return true;
}


bool StatusSet::TryBlockAbility()
{
	bool blocked = false;

	for (Status* status : Statuses)
		if (status->TryBlockAbility())
		{
			blocked = true;
			break;
		}

	RemoveExpired();
	return blocked;
}


int StatusSet::AbsorbDamage(int damage)
{
	int remainingDamage = damage;

	for (Status* status : Statuses)
		remainingDamage = status->AbsorbDamage(remainingDamage);

	RemoveExpired();
	return remainingDamage;
}


int StatusSet::OnTurnEnd()
{
	int totalDamage = 0;

	for (Status* status : Statuses)
		totalDamage += status->OnTurnEnd();

	RemoveExpired();
	return totalDamage;
}


void StatusSet::Clear()
{
	for (Status* status : Statuses)
		delete status;

	Statuses.clear();
}


vector<string> StatusSet::GetNames() const
{
	vector<string> names;

	for (const Status* status : Statuses)
		names.push_back(status->GetName());

	return names;
}


vector<int> StatusSet::GetStrengths() const
{
	vector<int> strengths;

	for (const Status* status : Statuses)
		strengths.push_back(status->GetStrength());

	return strengths;
}