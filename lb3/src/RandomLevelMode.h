#pragma once
#include "GeneratedLevelMode.h"

template <int LevelCount>
class RandomLevelMode : public GeneratedLevelMode
{
public:
	bool HasLevel(int levelIndex) const
	{
		return levelIndex >= 0 && levelIndex < LevelCount;
	}
};