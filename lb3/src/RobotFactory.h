#pragma once
#include "AbilityFactory.h"
#include "Robot.h"

class RobotFactory
{
private:
	AbilityFactory& Abilities;

public:
	explicit RobotFactory(AbilityFactory& abilities);

	Robot* CreatePlayer();
	Robot* CreateAlly();
	Robot* CreateEnemy(int rank);
};