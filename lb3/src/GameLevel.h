#pragma once
#include <vector>
#include "Field.h"
#include "Robot.h"

class GameLevel
{
private:
	Field PlayField;
	std::vector<Robot*> Robots;

public:
	GameLevel(int rowCount, int columnCount);
	GameLevel(const GameLevel& other) = delete;
	GameLevel& operator=(const GameLevel& other) = delete;
	~GameLevel();

	Field& GetField();
	const Field& GetField() const;
	const std::vector<Robot*>& GetRobots() const;

	void AddRobotRandomly(Robot* robot);
	bool AddRobotAt(Robot* robot, int row, int column);
};