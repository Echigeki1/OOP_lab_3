#include "GameLevel.h"

using namespace std;


GameLevel::GameLevel(int rowCount, int columnCount) : PlayField(rowCount, columnCount)
{
}


GameLevel::~GameLevel()
{
	for (Robot* robot : Robots)
		delete robot;
}


Field& GameLevel::GetField()
{
	return PlayField;
}


const Field& GameLevel::GetField() const
{
	return PlayField;
}


const vector<Robot*>& GameLevel::GetRobots() const
{
	return Robots;
}


void GameLevel::AddRobotRandomly(Robot* robot)
{
	Robots.push_back(robot);

	if (!PlayField.PlaceRobotRandomly(robot))
		robot->SetHP(0);
}


bool GameLevel::AddRobotAt(Robot* robot, int row, int column)
{
	Robots.push_back(robot);
	return PlayField.PlaceRobot(robot, row, column);
}