#include "AppearanceTable.h"
#include <fstream>
#include <sstream>

using namespace std;

const vector<AppearanceTable::DisplayMode> AllModes = {
	AppearanceTable::DisplayMode::Standard,
	AppearanceTable::DisplayMode::HighlightEnemies,
	AppearanceTable::DisplayMode::HighlightWalls,
	AppearanceTable::DisplayMode::HighlightStatusCells
};
const vector<string> ModeNames = { "Standard", "HighlightEnemies", "HighlightWalls", "HighlightStatusCells" };

const vector<AppearanceTable::Entity> AllEntities = {
	AppearanceTable::Entity::Player,
	AppearanceTable::Entity::Ally,
	AppearanceTable::Entity::Enemy,
	AppearanceTable::Entity::Wall,
	AppearanceTable::Entity::StatusCell,
	AppearanceTable::Entity::EmptyCell
};
const vector<string> EntityNames = { "Player", "Ally", "Enemy", "Wall", "StatusCell", "EmptyCell" };

const string DefaultSymbols = "PAE*. ";
const string SpaceSymbolName = "Space";

const vector<string> ColorNames = { "None", "Black", "Red", "Green", "Yellow", "Blue", "Magenta", "Cyan", "White" };
const vector<string> ColorCodes = {
	"", "\033[30m", "\033[31m", "\033[32m", "\033[33m", "\033[34m", "\033[35m", "\033[36m", "\033[37m"
};

const string EnemyHighlightColor = "\033[41;97m";
const string WallHighlightColor = "\033[43;30m";
const string StatusCellHighlightColor = "\033[46;30m";


AppearanceTable::AppearanceTable()
{
	SetDefaults();
}


void AppearanceTable::SetDefaults()
{
	for (DisplayMode mode : AllModes)
		for (size_t i = 0; i < AllEntities.size(); i++)
		{
			Symbols[make_pair(mode, AllEntities[i])] = DefaultSymbols[i];
			Colors[make_pair(mode, AllEntities[i])] = "";
		}

	Colors[make_pair(DisplayMode::HighlightEnemies, Entity::Enemy)] = EnemyHighlightColor;
	Colors[make_pair(DisplayMode::HighlightWalls, Entity::Wall)] = WallHighlightColor;
	Colors[make_pair(DisplayMode::HighlightStatusCells, Entity::StatusCell)] = StatusCellHighlightColor;
}


int AppearanceTable::FindIndex(const vector<string>& names, const string& name) const
{
	for (size_t i = 0; i < names.size(); i++)
		if (names[i] == name)
			return static_cast<int>(i);

	return -1;
}


bool AppearanceTable::ApplyLine(const string& modeName, const string& entityName, const string& symbolText, const string& colorName)
{
	int modeIndex = FindIndex(ModeNames, modeName);
	int entityIndex = FindIndex(EntityNames, entityName);
	int colorIndex = FindIndex(ColorNames, colorName);
	char symbol = ' ';

	if (modeIndex < 0 || entityIndex < 0 || colorIndex < 0)
		return false;

	if (symbolText.size() == 1 && symbolText[0] > ' ' && symbolText[0] < 127)
		symbol = symbolText[0];
	else if (symbolText != SpaceSymbolName)
		return false;

	CellKey key = make_pair(AllModes[modeIndex], AllEntities[entityIndex]);
	Symbols[key] = symbol;
	Colors[key] = ColorCodes[colorIndex];
	return true;
}


bool AppearanceTable::LoadFromFile(const string& fileName, string& problem)
{
	ifstream file(fileName);

	if (!file)
	{
		problem = "файл не найден";
		return false;
	}

	AppearanceTable loadedTable;
	string line;

	while (getline(file, line))
	{
		istringstream lineStream(line);
		string modeName;
		string entityName;
		string symbolText;
		string colorName;

		if (!(lineStream >> modeName))
			continue;

		if (!(lineStream >> entityName >> symbolText >> colorName))
		{
			problem = "неполная строка \"" + line + "\"";
			return false;
		}

		if (!loadedTable.ApplyLine(modeName, entityName, symbolText, colorName))
		{
			problem = "некорректная строка \"" + line + "\"";
			return false;
		}
	}

	*this = loadedTable;
	return true;
}


char AppearanceTable::GetSymbol(DisplayMode mode, Entity entity) const
{
	return Symbols.at(make_pair(mode, entity));
}


string AppearanceTable::GetColor(DisplayMode mode, Entity entity) const
{
	return Colors.at(make_pair(mode, entity));
}