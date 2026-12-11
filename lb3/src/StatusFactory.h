#pragma once
#include <string>
#include "Status.h"

class StatusFactory
{
public:
	enum class StatusType
	{
		Slow,
		Overload,
		Burning,
		Shield
	};

	StatusType GetRandomType() const;
	Status* Create(StatusType type) const;

	Status* CreateByName(const std::string& name, int strength) const;
	int GetTypeNumber(StatusType type) const;
	bool TryGetType(int number, StatusType& type) const;
};