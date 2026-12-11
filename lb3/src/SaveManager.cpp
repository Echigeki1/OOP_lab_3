#include "SaveManager.h"
#include <fstream>
#include <vector>

using namespace std;

const string SaveHeader = "ROBOT_GAME_SAVE";
const int SaveVersion = 1;


SaveManager::SaveManager(AbilityFactory& abilities)
	: Abilities(abilities), Serializer(abilities), LoadedLevel(nullptr), LoadedPlayer(nullptr)
{
}


SaveManager::~SaveManager()
{
	ClearLoaded();
}


void SaveManager::ClearLoaded()
{
	delete LoadedLevel;
	delete LoadedPlayer;
	LoadedLevel = nullptr;
	LoadedPlayer = nullptr;
}


string SaveManager::GetLastError() const
{
	return LastError;
}


void SaveManager::WriteField(ostream& output, const Field& field) const
{
	output << field.GetRowCount() << " " << field.GetColumnCount() << endl;

	for (int i = 0; i < field.GetRowCount(); i++)
		for (int j = 0; j < field.GetColumnCount(); j++)
		{
			const Cell& cell = field.GetCell(i, j);

			output << (cell.IsPassable() ? 1 : 0) << " " << cell.GetStatusTypes().size();

			for (StatusFactory::StatusType type : cell.GetStatusTypes())
				output << " " << StatusConverter.GetTypeNumber(type);

			output << endl;
		}
}


bool SaveManager::Save(const string& fileName, const Game& game) const
{
	ofstream file(fileName);

	if (!file)
		return false;

	vector<const Robot*> savedRobots;
	savedRobots.push_back(&game.GetPlayer());

	for (const Robot* robot : game.GetRobots())
		if (robot->IsAlive())
			savedRobots.push_back(robot);

	file << SaveHeader << " " << SaveVersion << " " << game.GetLevelIndex() << endl;
	WriteField(file, game.GetField());
	file << savedRobots.size() << endl;

	for (const Robot* robot : savedRobots)
		Serializer.Write(file, *robot);

	file.flush();
	return file.good();
}


bool SaveManager::ReadCell(istream& input, Cell& cell) const
{
	int passable = 0;
	int statusCount = 0;

	if (!(input >> passable >> statusCount) || (passable != 0 && passable != 1) || statusCount < 0)
		return false;

	if (passable == 0)
		return statusCount == 0 && cell.SetPassable(false);

	for (int i = 0; i < statusCount; i++)
	{
		int number = 0;
		StatusFactory::StatusType type = StatusFactory::StatusType::Slow;

		if (!(input >> number) || !StatusConverter.TryGetType(number, type) || !cell.AddStatusType(type))
			return false;
	}

	return true;
}


bool SaveManager::ReadCells(istream& input, Field& field) const
{
	for (int i = 0; i < field.GetRowCount(); i++)
		for (int j = 0; j < field.GetColumnCount(); j++)
			if (!ReadCell(input, field.GetCell(i, j)))
				return false;

	return true;
}


bool SaveManager::ReadLevel(istream& input)
{
	int rowCount = 0;
	int columnCount = 0;

	if (!(input >> rowCount >> columnCount))
		return false;

	LoadedLevel = new GameLevel(rowCount, columnCount);
	Field& field = LoadedLevel->GetField();

	if (field.GetRowCount() != rowCount || field.GetColumnCount() != columnCount)
		return false;

	return ReadCells(input, field);
}


bool SaveManager::AttachRobot(Robot* robot)
{
	if (!robot->IsPlayer)
		return LoadedLevel->AddRobotAt(robot, robot->Row, robot->Column);

	if (LoadedPlayer != nullptr)
	{
		delete robot;
		return false;
	}

	LoadedPlayer = robot;
	return LoadedLevel->GetField().PlaceRobot(LoadedPlayer, LoadedPlayer->Row, LoadedPlayer->Column);
}


bool SaveManager::ReadRobots(istream& input)
{
	int robotCount = 0;
	int cellCount = LoadedLevel->GetField().GetRowCount() * LoadedLevel->GetField().GetColumnCount();

	if (!(input >> robotCount) || robotCount < 1 || robotCount > cellCount)
		return false;

	for (int i = 0; i < robotCount; i++)
	{
		Robot* robot = Serializer.Read(input);

		if (robot == nullptr || !AttachRobot(robot))
			return false;
	}

	return true;
}


bool SaveManager::ReadState(istream& input, int& levelIndex)
{
	string header;
	int version = 0;

	if (!(input >> header >> version >> levelIndex))
		return false;

	if (header != SaveHeader || version != SaveVersion || levelIndex < 0)
		return false;

	return ReadLevel(input) && ReadRobots(input) && LoadedPlayer != nullptr;
}


Game* SaveManager::Load(const string& fileName, GameLog& log)
{
	LastError.clear();
	ClearLoaded();

	ifstream file(fileName);

	if (!file)
	{
		LastError = "файл сохранения не найден";
		return nullptr;
	}

	int levelIndex = 0;

	if (!ReadState(file, levelIndex))
	{
		ClearLoaded();
		LastError = "файл сохранения повреждён или содержит некорректные данные";
		return nullptr;
	}

	Game* loadedGame = new Game(LoadedPlayer, LoadedLevel, levelIndex, log, Abilities);

	LoadedPlayer = nullptr;
	LoadedLevel = nullptr;
	return loadedGame;
}