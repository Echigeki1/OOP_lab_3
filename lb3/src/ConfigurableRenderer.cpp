#include "ConfigurableRenderer.h"
#include <string>
#include "AppearanceTable.h"
#include "Config.h"

using namespace std;


ConfigurableRenderer::ConfigurableRenderer()
{
	AppearanceTable loadedAppearance;
	string problem;

	if (loadedAppearance.LoadFromFile(Config::DisplayFileName, problem))
		SetAppearance(loadedAppearance);
	else
		SetNotice("Отображение из файла " + Config::DisplayFileName + " не загружено (" + problem
			+ "), используется стандартное отображение");
}