#pragma once

#include <vector>
#include <raymath.h>

#include "Types.hpp"

void ResetStage(
	const Stage& stage,
	Robot& robot,
	std::vector<Dust>& dusts,
	int& remainingShots,
	GameState& gameState
);
