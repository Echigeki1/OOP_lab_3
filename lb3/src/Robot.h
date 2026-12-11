#pragma once
#include <string>
#include <vector>
#include "Ability.h"
#include "Status.h"
#include "StatusSet.h"

class Field;
class GameLog;

class Robot
{
private:
	int HP;
	int MaxHP;

	int Attack;
	int Energy;
	int MaxEnergy;

	int Exp;
	int NextLevelExp;

	int Level;
	int PendingLevelUps;

	std::vector<Ability*> Abilities;
	std::vector<int> AbilityUpgradeCounts;
	StatusSet Statuses;

	void LevelUp();

public:
	bool FriendlyToPlayer;
	bool IsPlayer;
	int Row;
	int Column;


	Robot();
	Robot(int HP, int MaxHP, int Attack, int Energy, int MaxEnergy, int Exp, int NextLevelExp, int Level, int Row, int Column, bool FriendlyToPlayer, bool IsPlayer);
	Robot(const Robot& other) = delete;
	Robot& operator=(const Robot& other) = delete;


	bool IsAlive() const;
	bool IsEnemyTo(const Robot& otherRobot) const;

	int GetHP() const;
	int GetMaxHP() const;
	int GetAttack() const;
	int GetEnergy() const;
	int GetMaxEnergy() const;
	int GetExp() const;
	int GetNextLevelExp() const;
	int GetLevel() const;


	bool SetHP(int newHP);
	bool SetMaxHP(int newMaxHP);
	bool SetAttack(int newAttack);
	bool SetEnergy(int newEnergy);
	bool SetMaxEnergy(int newMaxEnergy);
	bool SetExp(int newExp);
	bool SetNextLevelExp(int newNextLevelExp);


	void RestoreEnergy();
	int RestoreHP(int amount);
	int TakeDamage(int damage);
	int DealDamage(Robot* target, int damage);
	int Interact(Robot* otherRobot);

	void EndTurn();

	void AddStatus(Status* status);
	bool CanMove() const;
	std::vector<std::string> GetStatusNames() const;
	std::vector<int> GetStatusStrengths() const;
	void PrepareForNextLevel();

	bool AddAbility(Ability* ability);
	bool HasAbility(const std::string& name) const;
	int GetAbilityCount() const;
	const Ability& GetAbility(int index) const;
	int GetAbilityUpgradeCount(int index) const;
	std::vector<std::string> GetAbilityDescriptions() const;
	bool UseAbility(int index, Field& field, GameLog& log, int targetRow, int targetColumn);
	bool UpgradeAbility(int index);

	bool HasPendingLevelUp() const;
	void ConsumeLevelUp();
};