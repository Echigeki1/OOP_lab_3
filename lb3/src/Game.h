#pragma once
#include <string>
#include <vector>
#include "AbilityFactory.h"
#include "Field.h"
#include "GameLevel.h"
#include "GameLog.h"
#include "Robot.h"

class Game
{
private:
	int LevelIndex;
	Robot* Player;
	GameLevel* CurrentLevel;
	Field* PlayField;
	GameLog& Log;
	AbilityFactory& AbilityCreator;
	std::vector<Ability*> OfferedAbilities;

	int GetStepDirection(int from, int to) const;
	int CountAliveEnemies() const;
	Robot* FindNearestEnemy(const Robot& robot);

	void RemoveIfDestroyed(Robot* robot);
	void RemoveDeadRobots();

	bool InteractWith(Robot* actor, Robot* target);
	bool RejectStep(const Robot& robot, const std::string& reason);
	bool TryStep(Robot* robot, int rowShift, int columnShift);
	bool TryUseAbility(Robot* robot, int abilityIndex, int targetRow, int targetColumn);

	void UseTargetedAbilityNearTarget(Robot* robot, int abilityIndex, const Robot& target);
	void ComputerRobotUseAbilities(Robot* robot, const Robot& target);
	void ComputerRobotTurn(Robot* robot);
	void ComputerTurn();
	void EndTurn();

public:
	Game(Robot* player, GameLevel* level, int levelIndex, GameLog& log, AbilityFactory& abilities);
	Game(const Game& other) = delete;
	Game& operator=(const Game& other) = delete;
	~Game();

	int GetLevelIndex() const;
	const Field& GetField() const;
	const Robot& GetPlayer() const;
	const std::vector<Robot*>& GetRobots() const;
	const GameLog& GetLog() const;

	bool IsPlayerAlive() const;
	bool IsLevelActive() const;

	void PlacePlayerAtStart();
	void MoveToNextLevel(GameLevel* nextLevel);

	std::vector<std::string> GetStartingAbilityOptions();
	void ChooseStartingAbility(int choice);
	bool HasPendingLevelUp() const;
	std::vector<std::string> GetLevelUpOptions();
	void ChooseLevelUpReward(int choice);

	bool PlayerStep(int rowShift, int columnShift);
	bool PlayerUseAbility(int abilityIndex, int targetRow, int targetColumn);
	void PlayerSkipTurn();
	void FinishTurn();
};