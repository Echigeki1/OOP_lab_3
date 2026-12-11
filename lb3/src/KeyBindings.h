#pragma once
#include <map>
#include <string>
#include "Command.h"

class KeyBindings
{
private:
	std::map<Command, char> KeyByCommand;

	void SetDefaults();
	bool FindCommand(const std::string& name, Command& command) const;
	bool ParseKey(const std::string& text, char& key) const;
	std::string GetKeyName(char key) const;

public:
	KeyBindings();

	bool LoadFromFile(const std::string& fileName, std::string& problem);
	Command GetCommand(int key) const;
	std::string Describe() const;
};