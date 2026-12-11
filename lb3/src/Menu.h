#pragma once
#include "FileLogger.h"
#include "InputReader.h"
#include "Renderer.h"

class Menu
{
public:
	enum class Choice
	{
		NewGame,
		LoadGame,
		LogSettings,
		Exit
	};

private:
	Renderer& Visual;
	InputReader& Input;

public:
	Menu(Renderer& visual, InputReader& input);

	Choice Choose() const;
	void ChangeLogSettings(FileLogger& logger) const;
};