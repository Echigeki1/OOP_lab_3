#include "Cell.h"
#include <cstdlib>

const size_t MaxStatusCount = 2;

Cell::Cell() {
	Passable = true;
	CurrentRobot = nullptr;
}

Cell::Cell(Robot* CurrentRobot, bool Passable) {
	this->Passable = Passable;
	this->CurrentRobot = Passable ? CurrentRobot : nullptr;
}


bool Cell::IsPassable() const {
	return Passable;
}


bool Cell::SetPassable(bool newPassable) {
	if (!newPassable && CurrentRobot != nullptr) {
		return false;
	}
	Passable = newPassable;
	if (!Passable) {
		StatusTypes.clear();
	}
	return true;
}


bool Cell::HasRobot() const {
	return CurrentRobot != nullptr;
}


Robot* Cell::GetRobot() const {
	return CurrentRobot;
}


bool Cell::SetRobot(Robot* newRobot) {
	if (newRobot == nullptr) {
		return false;
	}
	if (!Passable) {
		return false;
	}
	if (CurrentRobot != nullptr) {
		return false;
	}
	CurrentRobot = newRobot;
	return true;
}


void Cell::ClearRobot() {
	CurrentRobot = nullptr;
}


bool Cell::HasStatuses() const {
	return !StatusTypes.empty();
}


const std::vector<StatusFactory::StatusType>& Cell::GetStatusTypes() const {
	return StatusTypes;
}


bool Cell::AddStatusType(StatusFactory::StatusType type) {
	if (!Passable || StatusTypes.size() >= MaxStatusCount) {
		return false;
	}
	StatusTypes.push_back(type);
	return true;
}


void Cell::ApplyStatusesTo(Robot* robot, const StatusFactory& factory) {
	if (robot == nullptr || StatusTypes.empty()) {
		return;
	}

	int statusCount = 0;

	for (StatusFactory::StatusType type : StatusTypes) {
		robot->AddStatus(factory.Create(type));
		statusCount++;
	}

	StatusTypes.erase(StatusTypes.begin() + rand() % statusCount);
}