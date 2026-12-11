#pragma once
#include <istream>
#include <ostream>
#include <string>
#include "AbilityFactory.h"
#include "Robot.h"
#include "StatusFactory.h"

class RobotSerializer
{
private:
	AbilityFactory& Abilities;
	StatusFactory Statuses;

	std::string EncodeName(const std::string& name) const;
	std::string DecodeName(const std::string& name) const;
	bool ReadAbilities(std::istream& input, Robot& robot) const;
	bool ReadStatuses(std::istream& input, Robot& robot) const;

public:
	explicit RobotSerializer(AbilityFactory& abilities);

	void Write(std::ostream& output, const Robot& robot) const;
	Robot* Read(std::istream& input) const;
};