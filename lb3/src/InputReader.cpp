#include "InputReader.h"
#include <cctype>
#include <conio.h>
#include <iostream>
#include <string>
#include "Config.h"

using namespace std;

const int CancelChoice = -1;


InputReader::InputReader()
{
	string problem;

	if (!Bindings.LoadFromFile(Config::ControlsFileName, problem))
		Notice = "Управление из файла " + Config::ControlsFileName + " не загружено (" + problem
		+ "), используется управление по умолчанию";
}


string InputReader::GetNotice() const
{
	return Notice;
}


string InputReader::DescribeControls() const
{
	return Bindings.Describe();
}


int InputReader::ReadKey() const
{
	return tolower(_getch());
}


Command InputReader::ReadCommand() const
{
	return Bindings.GetCommand(ReadKey());
}


int InputReader::ReadChoice(size_t optionCount) const
{
	int count = static_cast<int>(optionCount);

	while (true)
	{
		int key = ReadKey();

		if (key == '0')
			return CancelChoice;

		int choice = key - '1';

		if (choice >= 0 && choice < count)
			return choice;
	}
}


bool InputReader::ReadCoordinates(int& row, int& column) const
{
	if (!(cin >> row >> column))
	{
		string unreadInput;

		cin.clear();
		getline(cin, unreadInput);
		return false;
	}

	row--;
	column--;
	return true;
}