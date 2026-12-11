#include "Field.h"
#include <algorithm>
#include <cstdlib>
#include <utility>
#include <vector>

using namespace std;

const int MinFieldSize = 5;
const int MaxFieldSize = 30;

const int WallChance = 8;
const int MinStatusChance = 2;


Field::Field(int RowCount, int ColumnCount)
{
	this->RowCount = max(MinFieldSize, min(RowCount, MaxFieldSize));
	this->ColumnCount = max(MinFieldSize, min(ColumnCount, MaxFieldSize));

	Cells.assign(this->RowCount, vector<Cell>(this->ColumnCount));
}


Cell Field::CreateRandomCell(int statusChance) const
{
	bool passable = rand() % WallChance != 0;
	Cell cell(nullptr, passable);

	bool statusAdded = passable;

	while (statusAdded && rand() % statusChance == 0)
		statusAdded = cell.AddStatusType(StatusCreator.GetRandomType());

	return cell;
}


void Field::FillRandomly(int statusChance)
{
	int safeStatusChance = max(MinStatusChance, statusChance);

	for (int i = 0; i < RowCount; i++)
		for (int j = 0; j < ColumnCount; j++)
			if (!Cells[i][j].HasRobot())
				Cells[i][j] = CreateRandomCell(safeStatusChance);
}


int Field::GetRowCount() const
{
	return RowCount;
}


int Field::GetColumnCount() const
{
	return ColumnCount;
}


bool Field::IsInside(int row, int column) const
{
	return row >= 0 && row < RowCount && column >= 0 && column < ColumnCount;
}


int Field::GetDistance(int firstRow, int firstColumn, int secondRow, int secondColumn) const
{
	return max(abs(firstRow - secondRow), abs(firstColumn - secondColumn));
}


Cell& Field::GetCell(int row, int column)
{
	return Cells[row][column];
}


const Cell& Field::GetCell(int row, int column) const
{
	return Cells[row][column];
}


vector<Robot*> Field::GetRobotsInRadius(int row, int column, int radius) const
{
	vector<Robot*> robots;

	for (int i = max(0, row - radius); i <= min(RowCount - 1, row + radius); i++)
		for (int j = max(0, column - radius); j <= min(ColumnCount - 1, column + radius); j++)
			if (Cells[i][j].HasRobot())
				robots.push_back(Cells[i][j].GetRobot());

	return robots;
}


bool Field::PlaceRobot(Robot* robot, int row, int column)
{
	if (!IsInside(row, column))
		return false;

	if (!Cells[row][column].SetRobot(robot))
		return false;

	robot->Row = row;
	robot->Column = column;
	return true;
}


bool Field::PlaceRobotRandomly(Robot* robot)
{
	vector<pair<int, int>> freeCells;

	for (int i = 0; i < RowCount; i++)
		for (int j = 0; j < ColumnCount; j++)
			if (Cells[i][j].IsPassable() && !Cells[i][j].HasRobot())
				freeCells.push_back(make_pair(i, j));

	if (freeCells.empty())
		return false;

	pair<int, int> chosenCell = freeCells[rand() % freeCells.size()];
	return PlaceRobot(robot, chosenCell.first, chosenCell.second);
}


bool Field::MoveRobot(Robot* robot, int newRow, int newColumn)
{
	int oldRow = robot->Row;
	int oldColumn = robot->Column;

	if (!PlaceRobot(robot, newRow, newColumn))
		return false;

	Cells[oldRow][oldColumn].ClearRobot();
	Cells[newRow][newColumn].ApplyStatusesTo(robot, StatusCreator);
	return true;
}


bool Field::RemoveRobot(Robot* robot)
{
	if (!IsInside(robot->Row, robot->Column))
		return false;

	if (Cells[robot->Row][robot->Column].GetRobot() != robot)
		return false;

	Cells[robot->Row][robot->Column].ClearRobot();
	return true;
}