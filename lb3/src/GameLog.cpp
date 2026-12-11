#include "GameLog.h"

using namespace std;

const size_t MaxMessageCount = 8;


GameLog::GameLog(FileLogger& logger) : Logger(logger)
{
}


string GameLog::DescribeRobot(const Robot& robot) const
{
	if (robot.IsPlayer)
		return "игрок";
	if (robot.FriendlyToPlayer)
		return "союзник";
	return "враг";
}


void GameLog::AddMessage(const string& text, FileLogger::LogLevel level)
{
	Messages.push_back(text);

	if (Messages.size() > MaxMessageCount)
		Messages.erase(Messages.begin());

	Logger.Write(level, text);
}


void GameLog::LogAttack(const Robot& attacker, const Robot& target, int damage)
{
	AddMessage("Робот (" + DescribeRobot(attacker) + ") атаковал робота (" + DescribeRobot(target)
		+ "): урон " + to_string(damage)
		+ ", здоровье цели " + to_string(target.GetHP()) + "/" + to_string(target.GetMaxHP()),
		FileLogger::LogLevel::GameInfo);
}


void GameLog::LogHeal(const Robot& healer, const Robot& target, int healedAmount)
{
	AddMessage("Робот (" + DescribeRobot(healer) + ") вылечил робота (" + DescribeRobot(target)
		+ "): +" + to_string(healedAmount)
		+ ", здоровье цели " + to_string(target.GetHP()) + "/" + to_string(target.GetMaxHP()),
		FileLogger::LogLevel::GameInfo);
}


void GameLog::LogHealFailed(const Robot& healer, const Robot& target)
{
	AddMessage("Робот (" + DescribeRobot(healer) + ") не смог вылечить робота (" + DescribeRobot(target)
		+ "): не хватает энергии или здоровье цели полное",
		FileLogger::LogLevel::GameError);
}


void GameLog::LogDestroyed(const Robot& robot)
{
	AddMessage("Робот (" + DescribeRobot(robot) + ") уничтожен", FileLogger::LogLevel::GameInfo);
}


void GameLog::LogTeleport(const Robot& robot, int row, int column)
{
	AddMessage("Робот (" + DescribeRobot(robot) + ") телепортировался в клетку: строка " + to_string(row + 1)
		+ ", столбец " + to_string(column + 1),
		FileLogger::LogLevel::GameInfo);
}


void GameLog::LogAbilityFailed(const Robot& robot)
{
	AddMessage("Робот (" + DescribeRobot(robot)
		+ ") не смог применить способность: не хватает энергии, неверная цель или перегрузка",
		FileLogger::LogLevel::GameError);
}


void GameLog::LogMove(const Robot& robot, int row, int column)
{
	Logger.Write(FileLogger::LogLevel::GameInfo,
		"Робот (" + DescribeRobot(robot) + ") переместился в клетку: строка "
		+ to_string(row + 1) + ", столбец " + to_string(column + 1));
}


void GameLog::LogSkip(const Robot& robot)
{
	Logger.Write(FileLogger::LogLevel::GameInfo, "Робот (" + DescribeRobot(robot) + ") пропустил ход");
}


void GameLog::LogMoveRejected(const Robot& robot, const string& reason)
{
	AddMessage("Робот (" + DescribeRobot(robot) + ") не может переместиться: " + reason,
		FileLogger::LogLevel::GameError);
}


void GameLog::LogRankUp(const Robot& robot)
{
	AddMessage("Ранг робота (" + DescribeRobot(robot) + ") повышен до " + to_string(robot.GetLevel()),
		FileLogger::LogLevel::GameInfo);
}


void GameLog::LogLevelStarted(int levelNumber)
{
	AddMessage("Начат уровень " + to_string(levelNumber), FileLogger::LogLevel::GameInfo);
}


const vector<string>& GameLog::GetMessages() const
{
	return Messages;
}