#include "FileLogger.h"
#include <fstream>
#include "Config.h"

using namespace std;


FileLogger::FileLogger(bool separateFiles) : SeparateFiles(separateFiles)
{
	for (LogLevel level : GetAllLevels())
		EnabledLevels[level] = true;
}


vector<FileLogger::LogLevel> FileLogger::GetAllLevels() const
{
	return { LogLevel::ProgramInfo, LogLevel::GameInfo, LogLevel::ProgramError, LogLevel::GameError };
}


string FileLogger::GetLevelName(LogLevel level) const
{
	switch (level)
	{
	case LogLevel::ProgramInfo:
		return "Информация о программе";
	case LogLevel::GameInfo:
		return "Информация об игре";
	case LogLevel::ProgramError:
		return "Ошибка программы";
	default:
		return "Ошибка в игре";
	}
}


string FileLogger::GetFileName(LogLevel level) const
{
	if (!SeparateFiles)
		return Config::LogFileName;

	if (level == LogLevel::ProgramInfo || level == LogLevel::GameInfo)
		return Config::InfoLogFileName;

	return Config::ErrorLogFileName;
}


bool FileLogger::IsEnabled(LogLevel level) const
{
	return EnabledLevels.at(level);
}


void FileLogger::SetEnabled(LogLevel level, bool enabled)
{
	EnabledLevels[level] = enabled;
}


void FileLogger::Write(LogLevel level, const string& text) const
{
	if (!IsEnabled(level))
		return;

	ofstream file(GetFileName(level), ios::app);

	if (file)
		file << "[" << GetLevelName(level) << "] " << text << endl;
}