#pragma once
#include <vector>
#include "Robot.h"
#include "StatusFactory.h"

class Cell
{
private:
	bool Passable;
	Robot* CurrentRobot;
	std::vector<StatusFactory::StatusType> StatusTypes;

public:
	Cell();
	Cell(Robot* CurrentRobot, bool Passable);

	bool IsPassable() const;
	bool SetPassable(bool newPassable);

	bool HasRobot() const;
	Robot* GetRobot() const;

	bool SetRobot(Robot* newRobot);
	void ClearRobot();

	bool HasStatuses() const;
	const std::vector<StatusFactory::StatusType>& GetStatusTypes() const;
	bool AddStatusType(StatusFactory::StatusType type);
	void ApplyStatusesTo(Robot* robot, const StatusFactory& factory);
};