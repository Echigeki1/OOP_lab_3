#pragma once
#include <vector>
#include "Cell.h"
#include "StatusFactory.h"

class Field
{
private:
	int RowCount;
	int ColumnCount;
	std::vector<std::vector<Cell>> Cells;
	StatusFactory StatusCreator;

	Cell CreateRandomCell(int statusChance) const;

public:
	Field(int RowCount, int ColumnCount);

	int GetRowCount() const;
	int GetColumnCount() const;

	void FillRandomly(int statusChance);

	bool IsInside(int row, int column) const;
	int GetDistance(int firstRow, int firstColumn, int secondRow, int secondColumn) const;
	Cell& GetCell(int row, int column);
	const Cell& GetCell(int row, int column) const;
	std::vector<Robot*> GetRobotsInRadius(int row, int column, int radius) const;

	bool PlaceRobot(Robot* robot, int row, int column);
	bool PlaceRobotRandomly(Robot* robot);
	bool MoveRobot(Robot* robot, int newRow, int newColumn);
	bool RemoveRobot(Robot* robot);
};