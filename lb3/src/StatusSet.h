#pragma once
#include <string>
#include <vector>
#include "Status.h"

class StatusSet
{
private:
	std::vector<Status*> Statuses;

	void RemoveExpired();

public:
	StatusSet() = default;
	StatusSet(const StatusSet& other) = delete;
	StatusSet& operator=(const StatusSet& other) = delete;
	~StatusSet();

	void Add(Status* newStatus);
	bool CanMove() const;
	bool TryBlockAbility();
	int AbsorbDamage(int damage);
	int OnTurnEnd();
	void Clear();
	std::vector<std::string> GetNames() const;
	std::vector<int> GetStrengths() const;
};