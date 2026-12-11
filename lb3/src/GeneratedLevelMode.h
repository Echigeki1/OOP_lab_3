#pragma once
#include "GameLevel.h"
#include "RobotFactory.h"

class GeneratedLevelMode
{
public:
	GameLevel* CreateLevel(int levelIndex, RobotFactory& robots) const;
};