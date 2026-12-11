#include "Menu.h"
#include <string>
#include <vector>

using namespace std;


Menu::Menu(Renderer& visual, InputReader& input) : Visual(visual), Input(input)
{
}


Menu::Choice Menu::Choose() const
{
	vector<string> options = {
		"Новая игра", "Загрузить игру", "Настройки логирования", "Выход"
	};

	while (true)
	{
		Visual.Clear();
		Visual.DrawOptions("Битва роботов!", options, false);

		switch (Input.ReadChoice(options.size()))
		{
		case 0:
			return Choice::NewGame;
		case 1:
			return Choice::LoadGame;
		case 2:
			return Choice::LogSettings;
		case 3:
			return Choice::Exit;
		}
	}
}


void Menu::ChangeLogSettings(FileLogger& logger) const
{
	vector<FileLogger::LogLevel> levels = logger.GetAllLevels();

	while (true)
	{
		vector<string> options;

		for (FileLogger::LogLevel level : levels)
		{
			string state = logger.IsEnabled(level) ? "включено" : "выключено";
			options.push_back(logger.GetLevelName(level) + ": " + state);
		}

		Visual.Clear();
		Visual.DrawOptions("Уровни логирования (выберите пункт, чтобы включить или выключить)",
			options, true);

		int choice = Input.ReadChoice(options.size());

		if (choice < 0)
			return;

		logger.SetEnabled(levels[choice], !logger.IsEnabled(levels[choice]));
	}
}