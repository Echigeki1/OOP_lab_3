#include "RobotSerializer.h"
#include <algorithm>
#include <vector>

using namespace std;

const int MaxAbilityCount = 10;
const int MaxUpgradeCount = 100;
const int MaxStatusCount = 10;


RobotSerializer::RobotSerializer(AbilityFactory& abilities) : Abilities(abilities)
{
}


string RobotSerializer::EncodeName(const string& name) const
{
	string encodedName = name;
	replace(encodedName.begin(), encodedName.end(), ' ', '_');
	return encodedName;
}


string RobotSerializer::DecodeName(const string& name) const
{
	string decodedName = name;
	replace(decodedName.begin(), decodedName.end(), '_', ' ');
	return decodedName;
}


void RobotSerializer::Write(ostream& output, const Robot& robot) const
{
	output << (robot.IsPlayer ? 1 : 0) << " " << (robot.FriendlyToPlayer ? 1 : 0) << " "
		<< robot.Row << " " << robot.Column << " "
		<< robot.GetHP() << " " << robot.GetMaxHP() << " " << robot.GetAttack() << " "
		<< robot.GetEnergy() << " " << robot.GetMaxEnergy() << " "
		<< robot.GetExp() << " " << robot.GetNextLevelExp() << " " << robot.GetLevel() << endl;

	output << robot.GetAbilityCount();

	for (int i = 0; i < robot.GetAbilityCount(); i++)
		output << " " << EncodeName(robot.GetAbility(i).GetName()) << " " << robot.GetAbilityUpgradeCount(i);

	output << endl;

	vector<string> statusNames = robot.GetStatusNames();
	vector<int> statusStrengths = robot.GetStatusStrengths();

	output << statusNames.size();

	for (size_t i = 0; i < statusNames.size(); i++)
		output << " " << EncodeName(statusNames[i]) << " " << statusStrengths[i];

	output << endl;
}


bool RobotSerializer::ReadAbilities(istream& input, Robot& robot) const
{
	int abilityCount = 0;

	if (!(input >> abilityCount) || abilityCount < 0 || abilityCount > MaxAbilityCount)
		return false;

	for (int i = 0; i < abilityCount; i++)
	{
		string name;
		int upgradeCount = 0;

		if (!(input >> name >> upgradeCount) || upgradeCount < 0 || upgradeCount > MaxUpgradeCount)
			return false;

		Ability* ability = Abilities.CreateByName(DecodeName(name));

		if (ability == nullptr || !robot.AddAbility(ability))
			return false;

		for (int j = 0; j < upgradeCount; j++)
			robot.UpgradeAbility(i);
	}

	return true;
}


bool RobotSerializer::ReadStatuses(istream& input, Robot& robot) const
{
	int statusCount = 0;

	if (!(input >> statusCount) || statusCount < 0 || statusCount > MaxStatusCount)
		return false;

	for (int i = 0; i < statusCount; i++)
	{
		string name;
		int strength = 0;

		if (!(input >> name >> strength) || strength < 0)
			return false;

		Status* status = Statuses.CreateByName(DecodeName(name), strength);

		if (status == nullptr)
			return false;

		robot.AddStatus(status);
	}

	return true;
}


Robot* RobotSerializer::Read(istream& input) const
{
	int isPlayer = 0;
	int friendly = 0;
	int row = 0;
	int column = 0;
	int hp = 0;
	int maxHP = 0;
	int attack = 0;
	int energy = 0;
	int maxEnergy = 0;
	int exp = 0;
	int nextLevelExp = 0;
	int level = 0;

	if (!(input >> isPlayer >> friendly >> row >> column >> hp >> maxHP >> attack >> energy >> maxEnergy
		>> exp >> nextLevelExp >> level))
		return nullptr;

	bool flagsValid = (isPlayer == 0 || isPlayer == 1) && (friendly == 0 || friendly == 1) && (isPlayer == 0 || friendly == 1);
	bool healthValid = maxHP > 0 && hp > 0 && hp <= maxHP;
	bool energyValid = maxEnergy >= 0 && energy >= 0 && energy <= maxEnergy;
	bool progressValid = attack >= 0 && exp >= 0 && nextLevelExp > 0 && exp < nextLevelExp && level >= 1;

	if (!flagsValid || !healthValid || !energyValid || !progressValid)
		return nullptr;

	Robot* robot = new Robot(hp, maxHP, attack, energy, maxEnergy, exp, nextLevelExp, level, row, column,
		friendly == 1, isPlayer == 1);

	if (!ReadAbilities(input, *robot) || !ReadStatuses(input, *robot))
	{
		delete robot;
		return nullptr;
	}

	return robot;
}