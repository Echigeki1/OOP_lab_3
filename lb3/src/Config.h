#pragma once
#include <string>

class Config
{
public:
	inline static int RowsCount = 10;
	inline static int ColumnCount = 17;
	inline static int EnemiesCount = 4;
	inline static int AlliesCount = 0;

	inline static const std::string ControlsFileName = "controls.txt";
	inline static const std::string DisplayFileName = "display.txt";
	inline static const std::string LevelsFileName = "levels.txt";
	inline static const std::string SaveFileName = "save.txt";
	inline static const std::string LogFileName = "game.log";
	inline static const std::string InfoLogFileName = "info.log";
	inline static const std::string ErrorLogFileName = "errors.log";
};