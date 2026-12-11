#pragma once
#include <string>
#include "AbilityFactory.h"
#include "Config.h"
#include "FileLogger.h"
#include "Game.h"
#include "GameLog.h"
#include "InputReader.h"
#include "LevelController.h"
#include "Menu.h"
#include "RobotFactory.h"
#include "SaveManager.h"

template <typename LevelMode, typename Visualizer, bool SeparateLogFiles>
class GameCycle
{
private:
	LevelMode Mode;
	Visualizer Visual;
	InputReader Input;
	FileLogger Logger;
	GameLog EventLog;
	AbilityFactory Abilities;
	RobotFactory Robots;
	SaveManager Saver;
	Menu MainMenu;
	LevelController Controller;
	Game* CurrentGame;

	void ShowMessage(const std::string& text)
	{
		Visual.Clear();
		Visual.DrawMessage(text);
		Visual.DrawMessage("Нажмите любую клавишу, чтобы продолжить");
		Input.ReadKey();
	}

	void Report(FileLogger::LogLevel level, const std::string& text)
	{
		Logger.Write(level, text);
		ShowMessage(text);
	}

	void ReportStartupNotice(const std::string& notice)
	{
		if (!notice.empty())
			Report(FileLogger::LogLevel::ProgramError, notice);
	}

	void ShowGameResult(bool playerWon)
	{
		Logger.Write(FileLogger::LogLevel::GameInfo, playerWon ? "Игра пройдена: победа" : "Игра окончена: поражение");

		Visual.Draw(*CurrentGame);
		Visual.DrawGameResult(playerWon);
		Input.ReadKey();
	}

	void SaveGame()
	{
		if (Saver.Save(Config::SaveFileName, *CurrentGame))
			Report(FileLogger::LogLevel::ProgramInfo, "Игра сохранена");
		else
			Report(FileLogger::LogLevel::ProgramError, "Не удалось сохранить игру в файл " + Config::SaveFileName);
	}

	bool TryLoadGame()
	{
		Logger.Write(FileLogger::LogLevel::ProgramInfo, "Попытка загрузки игры");

		Game* loadedGame = Saver.Load(Config::SaveFileName, EventLog);
		std::string problem = Saver.GetLastError();

		if (loadedGame != nullptr && !Mode.HasLevel(loadedGame->GetLevelIndex()))
		{
			delete loadedGame;
			loadedGame = nullptr;
			problem = "уровень из сохранения недоступен в текущем режиме игры";
		}

		if (loadedGame == nullptr)
		{
			Report(FileLogger::LogLevel::ProgramError, "Не удалось загрузить игру: " + problem);
			return false;
		}

		delete CurrentGame;
		CurrentGame = loadedGame;
		Report(FileLogger::LogLevel::ProgramInfo, "Игра загружена");
		return true;
	}

	LevelController::Result PlayLevel()
	{
		while (true)
		{
			LevelController::Result result = Controller.Play(*CurrentGame);

			if (result == LevelController::Result::SaveRequested)
				SaveGame();
			else if (result == LevelController::Result::LoadRequested)
				TryLoadGame();
			else
				return result;
		}
	}

	bool FinishLevel(LevelController::Result result)
	{
		if (result == LevelController::Result::ExitRequested)
		{
			Logger.Write(FileLogger::LogLevel::ProgramInfo, "Выход в меню");
			return false;
		}

		if (!CurrentGame->IsPlayerAlive())
		{
			ShowGameResult(false);
			return false;
		}

		int nextLevelIndex = CurrentGame->GetLevelIndex() + 1;

		if (!Mode.HasLevel(nextLevelIndex))
		{
			ShowGameResult(true);
			return false;
		}

		ShowMessage("Уровень пройден! Переход на следующий уровень");
		CurrentGame->MoveToNextLevel(Mode.CreateLevel(nextLevelIndex, Robots));
		return true;
	}

	void PlayGame()
	{
		bool continuePlaying = true;

		while (continuePlaying)
			continuePlaying = FinishLevel(PlayLevel());

		delete CurrentGame;
		CurrentGame = nullptr;
	}

	void StartNewGame()
	{
		if (!Mode.HasLevel(0))
		{
			Report(FileLogger::LogLevel::ProgramError, "Не удалось начать игру: нет доступных уровней");
			return;
		}

		Logger.Write(FileLogger::LogLevel::ProgramInfo, "Старт новой игры");

		CurrentGame = new Game(Robots.CreatePlayer(), Mode.CreateLevel(0, Robots), 0, EventLog, Abilities);
		CurrentGame->PlacePlayerAtStart();
		Controller.ChooseStartingAbility(*CurrentGame);
		PlayGame();
	}

public:
	GameCycle()
		: Mode(), Visual(), Input(), Logger(SeparateLogFiles), EventLog(Logger), Abilities(), Robots(Abilities),
		Saver(Abilities), MainMenu(Visual, Input), Controller(Visual, Input), CurrentGame(nullptr)
	{
	}

	GameCycle(const GameCycle& other) = delete;
	GameCycle& operator=(const GameCycle& other) = delete;

	~GameCycle()
	{
		delete CurrentGame;
	}

	void Run()
	{
		Visual.SetControlsHelp(Input.DescribeControls());
		Logger.Write(FileLogger::LogLevel::ProgramInfo, "Программа запущена");
		ReportStartupNotice(Input.GetNotice());
		ReportStartupNotice(Visual.GetNotice());

		bool running = true;

		while (running)
		{
			switch (MainMenu.Choose())
			{
			case Menu::Choice::NewGame:
				StartNewGame();
				break;
			case Menu::Choice::LoadGame:
				if (TryLoadGame())
					PlayGame();
				break;
			case Menu::Choice::LogSettings:
				MainMenu.ChangeLogSettings(Logger);
				break;
			case Menu::Choice::Exit:
				running = false;
				break;
			}
		}

		Logger.Write(FileLogger::LogLevel::ProgramInfo, "Программа завершена");
	}
};