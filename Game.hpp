#pragma once

#include <vector>
#include "Types.hpp"

void UpdateRobotState(
    Robot& robot,
    std::vector<Dust>& dusts,
    const std::vector<Obstacle>& obstacles,
    const int screenWidth,
    const int screenHeight,
    const float dt,
    const float launchScale,
    const float maxLaunchSpeed,
    int& remainingShots
);

GameState CheckGameResult(
	const Robot& robot,
	const std::vector<Dust>& dusts,
	const int remainingShots
);
