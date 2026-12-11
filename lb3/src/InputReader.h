#pragma once
#include <cstddef>
#include <string>
#include "Command.h"
#include "KeyBindings.h"

class InputReader
{
private:
	KeyBindings Bindings;
	std::string Notice;

public:
	InputReader();

	std::string GetNotice() const;
	std::string DescribeControls() const;

	int ReadKey() const;
	Command ReadCommand() const;
	int ReadChoice(std::size_t optionCount) const;
	bool ReadCoordinates(int& row, int& column) const;
};