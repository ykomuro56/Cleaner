#pragma once

#include "Types.hpp"
#include <vector>

bool LaunchRobot(
    Robot& robot,
    const Vector2 mousePosition,
    const float launchScale,
    const float maxLaunchSpeed
);

bool UpdateRobotPhysics(
    Robot& robot,
    std::vector<Dust>& dusts,
    const std::vector<Obstacle>& obstacles,
    const int screenWidth,
    const int screenHeight,
    const float dt
);
