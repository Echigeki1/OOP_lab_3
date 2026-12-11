#include "FixedLevelMode.h"
#include <fstream>
#include "Config.h"
#include "Field.h"
#include "StatusFactory.h"

using namespace std;

const char PassableSymbol = '.';
const char WallSymbol = '*';
const char EnemySymbol = 'E';
const char AllySymbol = 'A';


const string StatusSymbols = "sobd";
const vector<StatusFactory::StatusType> StatusCellTypes = {
	StatusFactory::StatusType::Slow,
	StatusFactory::StatusType::Overload,
	StatusFactory::StatusType::Burning,
	StatusFactory::StatusType::Shield
};

const int FixedEnemyRank = 1;


FixedLevelMode::FixedLevelMode()
{
	ifstream file(Config::LevelsFileName);
	int levelCount = 0;

	if (!(file >> levelCount) || levelCount <= 0)
		return;

	for (int i = 0; i < levelCount; i++)
	{
		vector<string> rows;

		if (!ReadLevel(file, rows))
		{
			Levels.clear();
			return;
		}

		Levels.push_back(rows);
	}
}


bool FixedLevelMode::IsValidRow(const string& row, int columnCount) const
{
	int rowLength = static_cast<int>(row.size());

	if (rowLength != columnCount)
		return false;

	for (char symbol : row)
		if (symbol != PassableSymbol && symbol != WallSymbol && symbol != EnemySymbol && symbol != AllySymbol
			&& StatusSymbols.find(symbol) == string::npos)
			return false;

	return true;
}


bool FixedLevelMode::ReadLevel(istream& input, vector<string>& rows) const
{
	int rowCount = 0;
	int columnCount = 0;

	if (!(input >> rowCount >> columnCount))
		return false;

	Field sizeChecker(rowCount, columnCount);

	if (sizeChecker.GetRowCount() != rowCount || sizeChecker.GetColumnCount() != columnCount)
		return false;

	for (int i = 0; i < rowCount; i++)
	{
		string row;

		if (!(input >> row) || !IsValidRow(row, columnCount))
			return false;

		rows.push_back(row);
	}

	return true;
}


void FixedLevelMode::PlaceSymbol(GameLevel& level, RobotFactory& robots, char symbol, int row, int column) const
{
	size_t statusIndex = StatusSymbols.find(symbol);

	if (symbol == WallSymbol)
		level.GetField().GetCell(row, column).SetPassable(false);
	else if (symbol == EnemySymbol)
		level.AddRobotAt(robots.CreateEnemy(FixedEnemyRank), row, column);
	else if (symbol == AllySymbol)
		level.AddRobotAt(robots.CreateAlly(), row, column);
	else if (statusIndex != string::npos)
		level.GetField().GetCell(row, column).AddStatusType(StatusCellTypes[statusIndex]);
}


bool FixedLevelMode::HasLevel(int levelIndex) const
{
	int levelCount = static_cast<int>(Levels.size());

	return levelIndex >= 0 && levelIndex < levelCount;
}


GameLevel* FixedLevelMode::CreateLevel(int levelIndex, RobotFactory& robots) const
{
	const vector<string>& rows = Levels[levelIndex];
	int rowCount = static_cast<int>(rows.size());
	int columnCount = static_cast<int>(rows[0].size());
	GameLevel* level = new GameLevel(rowCount, columnCount);

	for (int i = 0; i < rowCount; i++)
		for (int j = 0; j < columnCount; j++)
			PlaceSymbol(*level, robots, rows[i][j], i, j);

	return level;
}