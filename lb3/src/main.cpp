#include <cstdlib>
#include <ctime>
#include "ConfigurableRenderer.h"
#include "FixedLevelMode.h"
#include "RandomLevelMode.h"
#include "EndlessLevelMode.h"
#include "GameCycle.h"

int main()
{
	srand(static_cast<unsigned int>(time(0)));

	GameCycle<FixedLevelMode, Renderer, true> gameCycle;
	gameCycle.Run();
}