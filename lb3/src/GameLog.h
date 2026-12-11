#pragma once
#include <string>
#include <vector>
#include "FileLogger.h"
#include "Robot.h"

class GameLog
{
private:
	FileLogger& Logger;
	std::vector<std::string> Messages;

	std::string DescribeRobot(const Robot& robot) const;
	void AddMessage(const std::string& text, FileLogger::LogLevel level);

public:
	explicit GameLog(FileLogger& logger);
	GameLog(const GameLog& other) = delete;
	GameLog& operator=(const GameLog& other) = delete;

	void LogAttack(const Robot& attacker, const Robot& target, int damage);
	void LogHeal(const Robot& healer, const Robot& target, int healedAmount);
	void LogHealFailed(const Robot& healer, const Robot& target);
	void LogDestroyed(const Robot& robot);
	void LogTeleport(const Robot& robot, int row, int column);
	void LogAbilityFailed(const Robot& robot);
	void LogMove(const Robot& robot, int row, int column);
	void LogSkip(const Robot& robot);
	void LogMoveRejected(const Robot& robot, const std::string& reason);
	void LogRankUp(const Robot& robot);
	void LogLevelStarted(int levelNumber);

	const std::vector<std::string>& GetMessages() const;
};