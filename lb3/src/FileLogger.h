#pragma once
#include <map>
#include <string>
#include <vector>

class FileLogger
{
public:
	enum class LogLevel
	{
		ProgramInfo,
		GameInfo,
		ProgramError,
		GameError
	};

private:
	bool SeparateFiles;
	std::map<LogLevel, bool> EnabledLevels;

	std::string GetFileName(LogLevel level) const;

public:
	explicit FileLogger(bool separateFiles);

	std::vector<LogLevel> GetAllLevels() const;
	std::string GetLevelName(LogLevel level) const;
	bool IsEnabled(LogLevel level) const;
	void SetEnabled(LogLevel level, bool enabled);

	void Write(LogLevel level, const std::string& text) const;
};