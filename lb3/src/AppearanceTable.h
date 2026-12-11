#pragma once
#include <map>
#include <string>
#include <utility>
#include <vector>

class AppearanceTable
{
public:
	enum class DisplayMode
	{
		Standard,
		HighlightEnemies,
		HighlightWalls,
		HighlightStatusCells
	};

	enum class Entity
	{
		Player,
		Ally,
		Enemy,
		Wall,
		StatusCell,
		EmptyCell
	};

private:
	using CellKey = std::pair<DisplayMode, Entity>;

	std::map<CellKey, char> Symbols;
	std::map<CellKey, std::string> Colors;

	void SetDefaults();
	int FindIndex(const std::vector<std::string>& names, const std::string& name) const;
	bool ApplyLine(const std::string& modeName, const std::string& entityName, const std::string& symbolText, const std::string& colorName);

public:
	AppearanceTable();

	bool LoadFromFile(const std::string& fileName, std::string& problem);
	char GetSymbol(DisplayMode mode, Entity entity) const;
	std::string GetColor(DisplayMode mode, Entity entity) const;
};