#include "LevelController.h"

using namespace std;


LevelController::LevelController(Renderer& visual, InputReader& input) : Visual(visual), Input(input)
{
}


int LevelController::AskChoice(const Game& game, const string& title,
	const vector<string>& options, bool canCancel) const
{
	while (true)
	{
		Visual.Draw(game);
		Visual.DrawOptions(title, options, canCancel);

		int choice = Input.ReadChoice(options.size());

		if (choice >= 0 || canCancel)
			return choice;
	}
}


bool LevelController::GetShift(Command command, int& rowShift, int& columnShift) const
{
	rowShift = 0;
	columnShift = 0;

	if (command == Command::MoveUp)
		rowShift = -1;
	else if (command == Command::MoveDown)
		rowShift = 1;
	else if (command == Command::MoveLeft)
		columnShift = -1;
	else if (command == Command::MoveRight)
		columnShift = 1;
	else
		return false;

	return true;
}


void LevelController::UseAbility(Game& game) const
{
	vector<string> descriptions = game.GetPlayer().GetAbilityDescriptions();
	int abilityIndex = AskChoice(game, "Выберите способность", descriptions, true);

	if (abilityIndex < 0)
		return;

	int targetRow = 0;
	int targetColumn = 0;

	if (game.GetPlayer().GetAbility(abilityIndex).NeedsTarget())
	{
		Visual.DrawMessage("Введите номер строки и номер столбца цели через пробел "
			"(например: 3 7):");

		if (!Input.ReadCoordinates(targetRow, targetColumn))
		{
			targetRow = -1;
			targetColumn = -1;
		}
	}

	game.PlayerUseAbility(abilityIndex, targetRow, targetColumn);
}


void LevelController::ProcessLevelUps(Game& game) const
{
	while (game.HasPendingLevelUp())
	{
		vector<string> options = game.GetLevelUpOptions();
		int choice = AskChoice(game, "Новый ранг! Выберите награду", options, false);
		game.ChooseLevelUpReward(choice);
	}
}


LevelController::Result LevelController::PlayerTurn(Game& game) const
{
	while (true)
	{
		Visual.Draw(game);

		Command command = Input.ReadCommand();
		int rowShift = 0;
		int columnShift = 0;

		if (command == Command::SkipTurn)
		{
			game.PlayerSkipTurn();
			return Result::TurnEnded;
		}
		else if (command == Command::SwitchDisplayMode)
			Visual.SwitchMode();
		else if (command == Command::UseAbility)
			UseAbility(game);
		else if (command == Command::Save)
			return Result::SaveRequested;
		else if (command == Command::Load)
			return Result::LoadRequested;
		else if (command == Command::ExitToMenu)
			return Result::ExitRequested;
		else if (GetShift(command, rowShift, columnShift) && game.PlayerStep(rowShift, columnShift))
			return Result::TurnEnded;
	}
}


void LevelController::ChooseStartingAbility(Game& game) const
{
	vector<string> options = game.GetStartingAbilityOptions();
	int choice = AskChoice(game, "Выберите начальную способность", options, false);
	game.ChooseStartingAbility(choice);
}


LevelController::Result LevelController::Play(Game& game) const
{
	while (game.IsLevelActive())
	{
		Result result = PlayerTurn(game);

		if (result != Result::TurnEnded)
			return result;

		ProcessLevelUps(game);
		game.FinishTurn();
	}

	return Result::LevelFinished;
}