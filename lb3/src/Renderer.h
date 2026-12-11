#pragma once
#include <string>
#include <vector>
#include "AppearanceTable.h"
#include "Field.h"
#include "Game.h"
#include "GameLog.h"
#include "Robot.h"

class Renderer
{
private:
	using DisplayMode = AppearanceTable::DisplayMode;
	using Entity = AppearanceTable::Entity;

	DisplayMode CurrentMode;
	AppearanceTable Appearance;
	std::string ControlsHelp;
	std::string Notice;

	Entity GetCellEntity(const Field& field, int row, int column) const;
	std::string GetCellColor(const Field& field, int row, int column) const;
	std::string GetModeName() const;
	std::string DescribeEntity(const std::string& title, Entity entity) const;

	void DrawCell(const Field& field, int row, int column) const;
	void DrawBorder(int columnCount) const;
	void DrawColumnNumbers(int columnCount) const;
	void DrawField(const Field& field) const;
	void DrawLegend() const;
	void DrawNameList(const std::string& title, const std::vector<std::string>& names) const;
	void DrawPlayerStatus(const Robot& player) const;
	void DrawLog(const GameLog& log) const;

protected:
	void SetAppearance(const AppearanceTable& appearance);
	void SetNotice(const std::string& notice);

public:
	Renderer();
	virtual ~Renderer() = default;

	void SwitchMode();
	void SetControlsHelp(const std::string& controlsHelp);
	std::string GetNotice() const;

	void Clear() const;
	void Draw(const Game& game) const;
	void DrawOptions(const std::string& title, const std::vector<std::string>& options, bool canCancel) const;
	void DrawMessage(const std::string& text) const;
	void DrawGameResult(bool playerWon) const;
};