#pragma once
#include <istream>
#include <ostream>
#include <string>
#include "AbilityFactory.h"
#include "Field.h"
#include "Game.h"
#include "GameLevel.h"
#include "GameLog.h"
#include "RobotSerializer.h"
#include "StatusFactory.h"

class SaveManager
{
private:
	AbilityFactory& Abilities;
	RobotSerializer Serializer;
	StatusFactory StatusConverter;
	std::string LastError;

	GameLevel* LoadedLevel;
	Robot* LoadedPlayer;

	void ClearLoaded();

	void WriteField(std::ostream& output, const Field& field) const;
	bool ReadCell(std::istream& input, Cell& cell) const;
	bool ReadCells(std::istream& input, Field& field) const;
	bool ReadLevel(std::istream& input);
	bool AttachRobot(Robot* robot);
	bool ReadRobots(std::istream& input);
	bool ReadState(std::istream& input, int& levelIndex);

public:
	explicit SaveManager(AbilityFactory& abilities);
	SaveManager(const SaveManager& other) = delete;
	SaveManager& operator=(const SaveManager& other) = delete;
	~SaveManager();

	bool Save(const std::string& fileName, const Game& game) const;
	Game* Load(const std::string& fileName, GameLog& log);
	std::string GetLastError() const;
};