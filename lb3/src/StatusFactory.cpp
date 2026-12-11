#include "StatusFactory.h"
#include <cstdlib>
#include <string>
#include "BurningStatus.h"
#include "OverloadStatus.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"

const int StatusTypeCount = 4;

const int SlowTurns = 1;
const int BurningTurns = 3;
const int ShieldBlockedDamage = 15;


StatusFactory::StatusType StatusFactory::GetRandomType() const
{
	switch (rand() % StatusTypeCount)
	{
	case 0:
		return StatusType::Slow;
	case 1:
		return StatusType::Overload;
	case 2:
		return StatusType::Burning;
	default:
		return StatusType::Shield;
	}
}


Status* StatusFactory::Create(StatusType type) const
{
	switch (type)
	{
	case StatusType::Slow:
		return new SlowStatus(SlowTurns);
	case StatusType::Overload:
		return new OverloadStatus();
	case StatusType::Burning:
		return new BurningStatus(BurningTurns);
	case StatusType::Shield:
		return new ShieldStatus(ShieldBlockedDamage);
	}

	return nullptr;
}


Status* StatusFactory::CreateByName(const std::string& name, int strength) const
{
	if (name == SlowStatus(1).GetName())
		return new SlowStatus(strength);
	if (name == OverloadStatus().GetName())
		return new OverloadStatus();
	if (name == BurningStatus(1).GetName())
		return new BurningStatus(strength);
	if (name == ShieldStatus(1).GetName())
		return new ShieldStatus(strength);

	return nullptr;
}


int StatusFactory::GetTypeNumber(StatusType type) const
{
	return static_cast<int>(type);
}


bool StatusFactory::TryGetType(int number, StatusType& type) const
{
	if (number < 0 || number >= StatusTypeCount)
		return false;

	type = static_cast<StatusType>(number);
	return true;
}