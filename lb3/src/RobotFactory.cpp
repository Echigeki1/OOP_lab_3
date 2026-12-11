#include "RobotFactory.h"
#include <algorithm>

using namespace std;

const int PlayerHP = 2000;
const int PlayerAttack = 25;
const int PlayerEnergy = 100;

const int AllyHP = 80;
const int AllyAttack = 15;
const int AllyEnergy = 100;

const int EnemyHP = 60;
const int EnemyAttack = 10;
const int EnemyEnergy = 60;

const int FirstLevelExp = 50;
const int MaxEnemyRank = 40;


RobotFactory::RobotFactory(AbilityFactory& abilities) : Abilities(abilities)
{
}


Robot* RobotFactory::CreatePlayer()
{
	return new Robot(PlayerHP, PlayerHP, PlayerAttack, PlayerEnergy, PlayerEnergy, 0, FirstLevelExp, 1, 0, 0, true, true);
}


Robot* RobotFactory::CreateAlly()
{
	return new Robot(AllyHP, AllyHP, AllyAttack, AllyEnergy, AllyEnergy, 0, FirstLevelExp, 1, 0, 0, true, false);
}


Robot* RobotFactory::CreateEnemy(int rank)
{
	Robot* enemy = new Robot(EnemyHP, EnemyHP, EnemyAttack, EnemyEnergy, EnemyEnergy, 0, FirstLevelExp, 1, 0, 0, false, false);
	enemy->AddAbility(Abilities.CreateRandomEnemyAbility());

	for (int i = 1; i < min(rank, MaxEnemyRank); i++)
		enemy->SetExp(enemy->GetNextLevelExp());

	return enemy;
}