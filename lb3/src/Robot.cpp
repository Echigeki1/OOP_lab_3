#include "Robot.h"
#include <algorithm>

using namespace std;

const int HealAmount = 20;
const int HealEnergyCost = 30;
const int EnergyRestoredPerTurn = 10;
const int ExpForKill = 40;

const int LevelUpHPBonus = 10;
const int LevelUpAttackBonus = 5;
const int LevelUpEnergyBonus = 10;


int Robot::GetHP() const {
	return HP;
}

int Robot::GetMaxHP() const {
	return MaxHP;
}

int Robot::GetAttack() const {
	return Attack;
}

int Robot::GetEnergy() const {
	return Energy;
}

int Robot::GetMaxEnergy() const {
	return MaxEnergy;
}

int Robot::GetExp() const {
	return Exp;
}

int Robot::GetNextLevelExp() const {
	return NextLevelExp;
}

int Robot::GetLevel() const {
	return Level;
}


bool Robot::SetHP(int newHP) {
	if (newHP < 0 || newHP > MaxHP) {
		return false;
	}
	HP = newHP;
	return true;
}


bool Robot::SetMaxHP(int newMaxHP) {
	if (newMaxHP <= 0) {
		return false;
	}
	MaxHP = newMaxHP;
	if (HP > MaxHP) {
		HP = MaxHP;
	}
	return true;
}


bool Robot::SetAttack(int newAttack) {
	if (newAttack < 0) {
		return false;
	}
	Attack = newAttack;
	return true;
}


bool Robot::SetEnergy(int newEnergy) {
	if (newEnergy < 0 || newEnergy > MaxEnergy) {
		return false;
	}
	Energy = newEnergy;
	return true;
}


bool Robot::SetMaxEnergy(int newMaxEnergy) {
	if (newMaxEnergy < 0) {
		return false;
	}
	MaxEnergy = newMaxEnergy;
	if (Energy > MaxEnergy) {
		Energy = MaxEnergy;
	}
	return true;
}


bool Robot::SetExp(int newExp) {
	if (newExp < 0) {
		return false;
	}
	Exp = newExp;

	while (Exp >= NextLevelExp)
	{
		LevelUp();
	}
	return true;
}


bool Robot::SetNextLevelExp(int newNextLevelExp) {
	if (newNextLevelExp <= 0) {
		return false;
	}
	NextLevelExp = newNextLevelExp;
	return true;
}


void Robot::LevelUp() {
	Exp -= NextLevelExp;
	NextLevelExp = NextLevelExp * 12 / 10;
	Level++;

	if (IsPlayer) {
		PendingLevelUps++;
	}

	MaxHP += LevelUpHPBonus;
	HP += LevelUpHPBonus;
	Attack += LevelUpAttackBonus;
	MaxEnergy += LevelUpEnergyBonus;
	Energy += LevelUpEnergyBonus;
}


void Robot::RestoreEnergy() {
	Energy = min(Energy + EnergyRestoredPerTurn, MaxEnergy);
}


int Robot::RestoreHP(int amount) {
	int restoredAmount = min(max(0, amount), MaxHP - HP);
	HP += restoredAmount;
	return restoredAmount;
}


int Robot::TakeDamage(int damage) {
	int healthDamage = min(Statuses.AbsorbDamage(max(0, damage)), HP);
	HP -= healthDamage;
	return healthDamage;
}


int Robot::DealDamage(Robot* target, int damage) {
	if (target == nullptr || target == this || !target->IsAlive()) {
		return 0;
	}

	int dealtDamage = target->TakeDamage(damage);

	if (!target->IsAlive()) {
		SetExp(Exp + ExpForKill);
	}
	return dealtDamage;
}


bool Robot::IsAlive() const {
	return HP > 0;
}


bool Robot::IsEnemyTo(const Robot& otherRobot) const {
	return FriendlyToPlayer != otherRobot.FriendlyToPlayer;
}


int Robot::Interact(Robot* otherRobot) {
	if (otherRobot == nullptr || otherRobot == this || !otherRobot->IsAlive()) {
		return 0;
	}

	if (IsEnemyTo(*otherRobot)) {
		return DealDamage(otherRobot, GetAttack());
	}

	if (Energy < HealEnergyCost) {
		return 0;
	}

	int healedAmount = otherRobot->RestoreHP(HealAmount);
	if (healedAmount > 0) {
		Energy -= HealEnergyCost;
	}
	return healedAmount;
}


void Robot::EndTurn() {
	RestoreEnergy();

	int statusDamage = Statuses.OnTurnEnd();
	if (statusDamage > 0) {
		TakeDamage(statusDamage);
	}
}


void Robot::AddStatus(Status* status) {
	Statuses.Add(status);
}


bool Robot::CanMove() const {
	return Statuses.CanMove();
}


vector<string> Robot::GetStatusNames() const {
	return Statuses.GetNames();
}


vector<int> Robot::GetStatusStrengths() const {
	return Statuses.GetStrengths();
}


void Robot::PrepareForNextLevel() {
	Energy = MaxEnergy;
	Statuses.Clear();
}


bool Robot::AddAbility(Ability* ability) {
	if (ability == nullptr || HasAbility(ability->GetName())) {
		return false;
	}
	Abilities.push_back(ability);
	AbilityUpgradeCounts.push_back(0);
	return true;
}


bool Robot::HasAbility(const string& name) const {
	for (const Ability* ability : Abilities) {
		if (ability->GetName() == name) {
			return true;
		}
	}
	return false;
}


int Robot::GetAbilityCount() const {
	return static_cast<int>(Abilities.size());
}


const Ability& Robot::GetAbility(int index) const {
	return *Abilities[index];
}


int Robot::GetAbilityUpgradeCount(int index) const {
	return AbilityUpgradeCounts[index];
}


vector<string> Robot::GetAbilityDescriptions() const {
	vector<string> descriptions;
	for (const Ability* ability : Abilities) {
		descriptions.push_back(ability->GetDescription());
	}
	return descriptions;
}


bool Robot::UseAbility(int index, Field& field, GameLog& log, int targetRow, int targetColumn) {
	if (index < 0 || index >= GetAbilityCount()) {
		return false;
	}

	Ability* ability = Abilities[index];
	int energyCost = ability->GetEnergyCost();

	if (Energy < energyCost || !ability->CanUse(*this, field, targetRow, targetColumn)) {
		return false;
	}
	if (Statuses.TryBlockAbility()) {
		return false;
	}

	ability->Use(this, field, log, targetRow, targetColumn);
	Energy -= energyCost;
	return true;
}


bool Robot::UpgradeAbility(int index) {
	if (index < 0 || index >= GetAbilityCount()) {
		return false;
	}
	Abilities[index]->Upgrade();
	AbilityUpgradeCounts[index]++;
	return true;
}


bool Robot::HasPendingLevelUp() const {
	return PendingLevelUps > 0;
}


void Robot::ConsumeLevelUp() {
	if (PendingLevelUps > 0) {
		PendingLevelUps--;
	}
}


Robot::Robot() : Robot(10, 10, 1, 10, 10, 0, 50, 1, 0, 0, false, false) {
}


Robot::Robot(int HP, int MaxHP, int Attack, int Energy, int MaxEnergy, int Exp, int NextLevelExp, int Level, int Row, int Column, bool FriendlyToPlayer, bool IsPlayer) {
	this->MaxHP = max(1, MaxHP);
	this->HP = max(0, min(HP, this->MaxHP));
	this->Attack = max(0, Attack);
	this->MaxEnergy = max(0, MaxEnergy);
	this->Energy = max(0, min(Energy, this->MaxEnergy));
	this->Exp = max(0, Exp);
	this->NextLevelExp = max(1, NextLevelExp);
	this->Level = max(1, Level);
	this->PendingLevelUps = 0;
	this->Row = Row;
	this->Column = Column;
	this->FriendlyToPlayer = FriendlyToPlayer;
	this->IsPlayer = IsPlayer;
}