#include "Game.h"
#include <algorithm>
#include <cstdlib>

using namespace std;


Game::Game(Robot* player, GameLevel* level, int levelIndex, GameLog& log, AbilityFactory& abilities)
	: LevelIndex(max(0, levelIndex)), Player(player), CurrentLevel(level), PlayField(&level->GetField()),
	Log(log), AbilityCreator(abilities)
{
}


Game::~Game()
{
	delete CurrentLevel;
	delete Player;
}


int Game::GetLevelIndex() const
{
	return LevelIndex;
}


const Field& Game::GetField() const
{
	return *PlayField;
}


const Robot& Game::GetPlayer() const
{
	return *Player;
}


const vector<Robot*>& Game::GetRobots() const
{
	return CurrentLevel->GetRobots();
}


const GameLog& Game::GetLog() const
{
	return Log;
}


bool Game::IsPlayerAlive() const
{
	return Player->IsAlive();
}


bool Game::IsLevelActive() const
{
	return Player->IsAlive() && CountAliveEnemies() > 0;
}


void Game::PlacePlayerAtStart()
{
	int startRow = PlayField->GetRowCount() - 1;
	int startColumn = PlayField->GetColumnCount() / 2;

	PlayField->GetCell(startRow, startColumn).SetPassable(true);

	if (!PlayField->PlaceRobot(Player, startRow, startColumn))
		PlayField->PlaceRobotRandomly(Player);
}


void Game::MoveToNextLevel(GameLevel* nextLevel)
{
	delete CurrentLevel;
	CurrentLevel = nextLevel;
	PlayField = &CurrentLevel->GetField();
	LevelIndex++;

	Player->PrepareForNextLevel();
	PlacePlayerAtStart();
	Log.LogLevelStarted(LevelIndex + 1);
}


int Game::GetStepDirection(int from, int to) const
{
	if (to > from)
		return 1;
	if (to < from)
		return -1;
	return 0;
}


int Game::CountAliveEnemies() const
{
	int enemyCount = 0;

	for (const Robot* robot : CurrentLevel->GetRobots())
		if (!robot->FriendlyToPlayer && robot->IsAlive())
			enemyCount++;

	return enemyCount;
}


Robot* Game::FindNearestEnemy(const Robot& robot)
{
	Robot* nearestEnemy = nullptr;
	int nearestDistance = 0;

	for (int i = 0; i < PlayField->GetRowCount(); i++)
		for (int j = 0; j < PlayField->GetColumnCount(); j++)
		{
			const Cell& cell = PlayField->GetCell(i, j);

			if (!cell.HasRobot() || !robot.IsEnemyTo(*cell.GetRobot()))
				continue;

			int distance = abs(robot.Row - i) + abs(robot.Column - j);

			if (nearestEnemy == nullptr || distance < nearestDistance)
			{
				nearestEnemy = cell.GetRobot();
				nearestDistance = distance;
			}
		}

	return nearestEnemy;
}


void Game::RemoveIfDestroyed(Robot* robot)
{
	if (!robot->IsAlive() && PlayField->RemoveRobot(robot))
		Log.LogDestroyed(*robot);
}


void Game::RemoveDeadRobots()
{
	RemoveIfDestroyed(Player);

	for (Robot* robot : CurrentLevel->GetRobots())
		RemoveIfDestroyed(robot);
}


bool Game::InteractWith(Robot* actor, Robot* target)
{
	bool isAttack = actor->IsEnemyTo(*target);
	int amount = actor->Interact(target);

	if (isAttack)
	{
		Log.LogAttack(*actor, *target, amount);
		RemoveDeadRobots();
		return true;
	}

	if (amount == 0)
	{
		if (actor->IsPlayer)
			Log.LogHealFailed(*actor, *target);
		return false;
	}

	Log.LogHeal(*actor, *target, amount);
	return true;
}


bool Game::RejectStep(const Robot& robot, const string& reason)
{
	if (robot.IsPlayer)
		Log.LogMoveRejected(robot, reason);

	return false;
}


bool Game::TryStep(Robot* robot, int rowShift, int columnShift)
{
	int newRow = robot->Row + rowShift;
	int newColumn = robot->Column + columnShift;

	if (!PlayField->IsInside(newRow, newColumn))
		return RejectStep(*robot, "выход за границу поля");

	Cell& targetCell = PlayField->GetCell(newRow, newColumn);

	if (!targetCell.IsPassable())
		return RejectStep(*robot, "клетка непроходима");

	if (targetCell.HasRobot())
		return InteractWith(robot, targetCell.GetRobot());

	if (!robot->CanMove())
		return RejectStep(*robot, "замедление");

	if (!PlayField->MoveRobot(robot, newRow, newColumn))
		return false;

	Log.LogMove(*robot, newRow, newColumn);
	return true;
}


bool Game::TryUseAbility(Robot* robot, int abilityIndex, int targetRow, int targetColumn)
{
	bool abilityUsed = robot->UseAbility(abilityIndex, *PlayField, Log, targetRow, targetColumn);
	RemoveDeadRobots();
	return abilityUsed;
}


vector<string> Game::GetStartingAbilityOptions()
{
	OfferedAbilities = AbilityCreator.CreateAllAbilities();
	vector<string> options;

	for (const Ability* ability : OfferedAbilities)
		options.push_back(ability->GetDescription());

	return options;
}


void Game::ChooseStartingAbility(int choice)
{
	int offeredCount = static_cast<int>(OfferedAbilities.size());

	if (choice >= 0 && choice < offeredCount)
		Player->AddAbility(OfferedAbilities[choice]);
}


bool Game::HasPendingLevelUp() const
{
	return Player->IsAlive() && Player->HasPendingLevelUp();
}


vector<string> Game::GetLevelUpOptions()
{
	OfferedAbilities.clear();
	vector<string> options;

	for (Ability* ability : AbilityCreator.CreateAllAbilities())
	{
		if (Player->HasAbility(ability->GetName()))
			continue;

		options.push_back("Новая способность: " + ability->GetDescription());
		OfferedAbilities.push_back(ability);
	}

	for (int i = 0; i < Player->GetAbilityCount(); i++)
		options.push_back("Улучшить: " + Player->GetAbility(i).GetName()
			+ " (" + Player->GetAbility(i).GetUpgradeDescription() + ")");

	return options;
}


void Game::ChooseLevelUpReward(int choice)
{
	int newAbilityCount = static_cast<int>(OfferedAbilities.size());

	if (choice < 0)
		return;

	if (choice < newAbilityCount)
		Player->AddAbility(OfferedAbilities[choice]);
	else
		Player->UpgradeAbility(choice - newAbilityCount);

	Player->ConsumeLevelUp();
	Log.LogRankUp(*Player);
}


bool Game::PlayerStep(int rowShift, int columnShift)
{
	return TryStep(Player, rowShift, columnShift);
}


bool Game::PlayerUseAbility(int abilityIndex, int targetRow, int targetColumn)
{
	if (TryUseAbility(Player, abilityIndex, targetRow, targetColumn))
		return true;

	Log.LogAbilityFailed(*Player);
	return false;
}


void Game::PlayerSkipTurn()
{
	Log.LogSkip(*Player);
}


void Game::UseTargetedAbilityNearTarget(Robot* robot, int abilityIndex, const Robot& target)
{
	if (PlayField->GetDistance(robot->Row, robot->Column, target.Row, target.Column) <= 1)
		return;

	for (int rowShift = -1; rowShift <= 1; rowShift++)
		for (int columnShift = -1; columnShift <= 1; columnShift++)
		{
			int cellRow = target.Row + rowShift;
			int cellColumn = target.Column + columnShift;

			if (robot->GetAbility(abilityIndex).CanUse(*robot, *PlayField, cellRow, cellColumn))
			{
				TryUseAbility(robot, abilityIndex, cellRow, cellColumn);
				return;
			}
		}
}


void Game::ComputerRobotUseAbilities(Robot* robot, const Robot& target)
{
	for (int i = 0; i < robot->GetAbilityCount(); i++)
	{
		if (robot->GetAbility(i).NeedsTarget())
			UseTargetedAbilityNearTarget(robot, i, target);
		else if (robot->GetHP() < robot->GetMaxHP())
			TryUseAbility(robot, i, robot->Row, robot->Column);
	}
}


void Game::ComputerRobotTurn(Robot* robot)
{
	Robot* target = FindNearestEnemy(*robot);

	if (target == nullptr)
		return;

	ComputerRobotUseAbilities(robot, *target);

	int rowShift = GetStepDirection(robot->Row, target->Row);
	int columnShift = GetStepDirection(robot->Column, target->Column);
	bool stepMade = false;

	if (rowShift != 0)
		stepMade = TryStep(robot, rowShift, 0);

	if (!stepMade && columnShift != 0)
		TryStep(robot, 0, columnShift);
}


void Game::ComputerTurn()
{
	for (Robot* robot : CurrentLevel->GetRobots())
	{
		if (!Player->IsAlive())
			return;

		if (robot->IsAlive())
			ComputerRobotTurn(robot);
	}
}


void Game::EndTurn()
{
	Player->EndTurn();

	for (Robot* robot : CurrentLevel->GetRobots())
		robot->EndTurn();

	RemoveDeadRobots();
}


void Game::FinishTurn()
{
	ComputerTurn();
	EndTurn();
}