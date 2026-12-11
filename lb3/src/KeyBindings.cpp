#include "KeyBindings.h"
#include <fstream>
#include <set>
#include <sstream>
#include <vector>

using namespace std;

const vector<Command> AllCommands = {
	Command::MoveUp,
	Command::MoveDown,
	Command::MoveLeft,
	Command::MoveRight,
	Command::SkipTurn,
	Command::UseAbility,
	Command::SwitchDisplayMode,
	Command::Save,
	Command::Load,
	Command::ExitToMenu
};

const vector<string> CommandNames = {
	"MoveUp", "MoveDown", "MoveLeft", "MoveRight", "SkipTurn",
	"UseAbility", "SwitchDisplayMode", "Save", "Load", "ExitToMenu"
};
const vector<string> CommandDescriptions = {
	"вверх", "вниз", "влево", "вправо", "пропуск хода",
	"способность", "режим отображения", "сохранить", "загрузить", "выход в меню"
};
const string DefaultKeys = "wsad qmkle";

const string SpaceKeyName = "Space";


KeyBindings::KeyBindings()
{
	SetDefaults();
}


void KeyBindings::SetDefaults()
{
	KeyByCommand.clear();

	for (size_t i = 0; i < AllCommands.size(); i++)
		KeyByCommand[AllCommands[i]] = DefaultKeys[i];
}


bool KeyBindings::FindCommand(const string& name, Command& command) const
{
	for (size_t i = 0; i < AllCommands.size(); i++)
		if (CommandNames[i] == name)
		{
			command = AllCommands[i];
			return true;
		}

	return false;
}


bool KeyBindings::ParseKey(const string& text, char& key) const
{
	if (text == SpaceKeyName)
	{
		key = ' ';
		return true;
	}

	if (text.size() != 1 || text[0] <= ' ' || text[0] >= 127)
		return false;

	key = tolower(text[0]);
	return true;
}


string KeyBindings::GetKeyName(char key) const
{
	if (key == ' ')
		return "Пробел";

	return string(1, key);
}


bool KeyBindings::LoadFromFile(const string& fileName, string& problem)
{
	ifstream file(fileName);

	if (!file)
	{
		problem = "файл не найден";
		return false;
	}

	map<Command, char> loadedKeys;
	set<char> usedKeys;
	string line;

	while (getline(file, line))
	{
		istringstream lineStream(line);
		string commandName;
		string keyText;
		Command command = Command::None;
		char key = ' ';

		if (!(lineStream >> commandName))
			continue;

		if (!(lineStream >> keyText))
		{
			problem = "для команды " + commandName + " не указана клавиша";
			return false;
		}

		if (!FindCommand(commandName, command))
		{
			problem = "неизвестная команда " + commandName;
			return false;
		}

		if (!ParseKey(keyText, key))
		{
			problem = "некорректная клавиша " + keyText;
			return false;
		}

		if (loadedKeys.count(command) > 0)
		{
			problem = "для команды " + commandName + " указано несколько клавиш";
			return false;
		}

		if (usedKeys.count(key) > 0)
		{
			problem = "клавиша " + GetKeyName(key) + " назначена нескольким командам";
			return false;
		}

		loadedKeys[command] = key;
		usedKeys.insert(key);
	}

	for (size_t i = 0; i < AllCommands.size(); i++)
		if (loadedKeys.count(AllCommands[i]) == 0)
		{
			problem = "не назначена клавиша для команды " + CommandNames[i];
			return false;
		}

	KeyByCommand = loadedKeys;
	return true;
}


Command KeyBindings::GetCommand(int key) const
{
	for (size_t i = 0; i < AllCommands.size(); i++)
		if (KeyByCommand.at(AllCommands[i]) == key)
			return AllCommands[i];

	return Command::None;
}


string KeyBindings::Describe() const
{
	string description = "Управление: ";

	for (size_t i = 0; i < AllCommands.size(); i++)
	{
		if (i > 0)
			description += ", ";

		description += GetKeyName(KeyByCommand.at(AllCommands[i])) + " - " + CommandDescriptions[i];
	}

	return description;
}