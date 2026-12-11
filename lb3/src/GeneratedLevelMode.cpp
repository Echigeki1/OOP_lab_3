#include "GeneratedLevelMode.h"
#include "Config.h"

const int StartStatusChance = 6;


GameLevel* GeneratedLevelMode::CreateLevel(int levelIndex, RobotFactory& robots) const
{
	GameLevel* level = new GameLevel(Config::RowsCount, Config::ColumnCount);
	level->GetField().FillRandomly(StartStatusChance - levelIndex);

	for (int i = 0; i < Config::EnemiesCount; i++)
		level->AddRobotRandomly(robots.CreateEnemy(levelIndex + 1));

	for (int i = 0; i < Config::AlliesCount; i++)
		level->AddRobotRandomly(robots.CreateAlly());

	return level;
}