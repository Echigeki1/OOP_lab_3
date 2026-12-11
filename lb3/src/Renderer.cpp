#include "Renderer.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;


const string ResetColor = "\033[0m";

const int RowLabelWidth = 3;


Renderer::Renderer() : CurrentMode(DisplayMode::Standard)
{
	system("chcp 65001 > nul");
}


void Renderer::SetAppearance(const AppearanceTable& appearance)
{
	Appearance = appearance;
}


void Renderer::SetNotice(const string& notice)
{
	Notice = notice;
}


string Renderer::GetNotice() const
{
	return Notice;
}


void Renderer::SetControlsHelp(const string& controlsHelp)
{
	ControlsHelp = controlsHelp;
}


void Renderer::SwitchMode()
{
	switch (CurrentMode)
	{
	case DisplayMode::Standard:
		CurrentMode = DisplayMode::HighlightEnemies;
		break;
	case DisplayMode::HighlightEnemies:
		CurrentMode = DisplayMode::HighlightWalls;
		break;
	case DisplayMode::HighlightWalls:
		CurrentMode = DisplayMode::HighlightStatusCells;
		break;
	case DisplayMode::HighlightStatusCells:
		CurrentMode = DisplayMode::Standard;
		break;
	}
}


string Renderer::GetModeName() const
{
	switch (CurrentMode)
	{
	case DisplayMode::HighlightEnemies:
		return "подсветка врагов";
	case DisplayMode::HighlightWalls:
		return "подсветка непроходимых клеток";
	case DisplayMode::HighlightStatusCells:
		return "подсветка клеток со статусами";
	default:
		return "стандартный";
	}
}


Renderer::Entity Renderer::GetCellEntity(const Field& field, int row, int column) const
{
	const Cell& cell = field.GetCell(row, column);

	if (cell.HasRobot())
	{
		const Robot* robot = cell.GetRobot();

		if (robot->IsPlayer)
			return Entity::Player;
		if (robot->FriendlyToPlayer)
			return Entity::Ally;
		return Entity::Enemy;
	}

	if (!cell.IsPassable())
		return Entity::Wall;

	if (cell.HasStatuses())
		return Entity::StatusCell;

	return Entity::EmptyCell;
}


string Renderer::GetCellColor(const Field& field, int row, int column) const
{
	string color = Appearance.GetColor(CurrentMode, GetCellEntity(field, row, column));

	if (color.empty() && field.GetCell(row, column).HasStatuses())
		color = Appearance.GetColor(CurrentMode, Entity::StatusCell);

	return color;
}


string Renderer::DescribeEntity(const string& title, Entity entity) const
{
	return title + " - " + Appearance.GetSymbol(CurrentMode, entity);
}


void Renderer::DrawCell(const Field& field, int row, int column) const
{
	string color = GetCellColor(field, row, column);

	cout << color << Appearance.GetSymbol(CurrentMode, GetCellEntity(field, row, column));

	if (!color.empty())
		cout << ResetColor;
}


void Renderer::DrawBorder(int columnCount) const
{
	cout << string(RowLabelWidth, ' ') << string(columnCount + 2, '#') << endl;
}


void Renderer::DrawColumnNumbers(int columnCount) const
{
	cout << string(RowLabelWidth + 1, ' ');
	for (int j = 1; j <= columnCount; j++)
		cout << (j >= 10 ? to_string(j / 10) : " ");
	cout << endl;

	cout << string(RowLabelWidth + 1, ' ');
	for (int j = 1; j <= columnCount; j++)
		cout << j % 10;
	cout << endl;
}


void Renderer::DrawField(const Field& field) const
{
	DrawColumnNumbers(field.GetColumnCount());
	DrawBorder(field.GetColumnCount());

	for (int i = 0; i < field.GetRowCount(); i++)
	{
		cout << setw(2) << i + 1 << " #";
		for (int j = 0; j < field.GetColumnCount(); j++)
			DrawCell(field, i, j);
		cout << "#" << endl;
	}

	DrawBorder(field.GetColumnCount());
}


void Renderer::DrawLegend() const
{
	cout << DescribeEntity("игрок", Entity::Player) << ", " << DescribeEntity("союзник", Entity::Ally) << ", "
		<< DescribeEntity("враг", Entity::Enemy) << ", " << DescribeEntity("стена", Entity::Wall) << ", "
		<< DescribeEntity("клетка со статусом", Entity::StatusCell) << endl;
	cout << "Шаг в сторону робота - взаимодействие (атака врага, лечение союзника)" << endl;
	cout << ControlsHelp << endl;
	cout << "Режим отображения: " << GetModeName() << endl;
}


void Renderer::DrawNameList(const string& title, const vector<string>& names) const
{
	cout << title;

	if (names.empty())
		cout << "нет";

	for (size_t i = 0; i < names.size(); i++)
	{
		if (i > 0)
			cout << "; ";
		cout << names[i];
	}

	cout << endl;
}


void Renderer::DrawPlayerStatus(const Robot& player) const
{
	cout << "Игрок - здоровье: " << player.GetHP() << "/" << player.GetMaxHP()
		<< ", атака: " << player.GetAttack()
		<< ", энергия: " << player.GetEnergy() << "/" << player.GetMaxEnergy()
		<< ", опыт: " << player.GetExp() << "/" << player.GetNextLevelExp()
		<< ", ранг: " << player.GetLevel()
		<< ", позиция: строка " << player.Row + 1 << ", столбец " << player.Column + 1 << endl;

	DrawNameList("Статусы: ", player.GetStatusNames());
	DrawNameList("Способности: ", player.GetAbilityDescriptions());
}


void Renderer::DrawLog(const GameLog& log) const
{
	cout << endl << "Журнал событий:" << endl;

	for (const string& message : log.GetMessages())
		cout << message << endl;
}


void Renderer::Clear() const
{
	system("cls");
}


void Renderer::Draw(const Game& game) const
{
	Clear();

	cout << "Уровень: " << game.GetLevelIndex() + 1 << endl;
	DrawField(game.GetField());
	DrawLegend();
	DrawPlayerStatus(game.GetPlayer());
	DrawLog(game.GetLog());
}


void Renderer::DrawOptions(const string& title, const vector<string>& options, bool canCancel) const
{
	cout << endl << title << endl;

	for (size_t i = 0; i < options.size(); i++)
		cout << i + 1 << " - " << options[i] << endl;

	if (canCancel)
		cout << "0 - отмена" << endl;
}


void Renderer::DrawMessage(const string& text) const
{
	cout << text << endl;
}


void Renderer::DrawGameResult(bool playerWon) const
{
	cout << endl;

	if (playerWon)
		cout << "Победа! Игра пройдена." << endl;
	else
		cout << "Поражение! Ваш робот уничтожен." << endl;
}