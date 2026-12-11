#pragma once
#include <istream>
#include <string>
#include <vector>
#include "GameLevel.h"
#include "RobotFactory.h"

class FixedLevelMode
{
private:
	std::vector<std::vector<std::string>> Levels;

	bool IsValidRow(const std::string& row, int columnCount) const;
	bool ReadLevel(std::istream& input, std::vector<std::string>& rows) const;
	void PlaceSymbol(GameLevel& level, RobotFactory& robots, char symbol, int row, int column) const;

public:
	FixedLevelMode();

	bool HasLevel(int levelIndex) const;
	GameLevel* CreateLevel(int levelIndex, RobotFactory& robots) const;
};