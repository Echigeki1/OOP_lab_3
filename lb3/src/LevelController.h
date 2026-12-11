#pragma once
#include <string>
#include <vector>
#include "Command.h"
#include "Game.h"
#include "InputReader.h"
#include "Renderer.h"

class LevelController
{
public:
	enum class Result
	{
		TurnEnded,
		LevelFinished,
		SaveRequested,
		LoadRequested,
		ExitRequested
	};

private:
	Renderer& Visual;
	InputReader& Input;

	int AskChoice(const Game& game, const std::string& title,
		const std::vector<std::string>& options, bool canCancel) const;
	bool GetShift(Command command, int& rowShift, int& columnShift) const;
	void UseAbility(Game& game) const;
	void ProcessLevelUps(Game& game) const;
	Result PlayerTurn(Game& game) const;

public:
	LevelController(Renderer& visual, InputReader& input);

	void ChooseStartingAbility(Game& game) const;
	Result Play(Game& game) const;
};