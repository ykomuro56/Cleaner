#pragma once

#include <vector>
#include <raylib.h>
#include <raymath.h>

#include "Types.hpp"

//Draw

void DrawRobot(const Robot& robot);

void DrawDusts(const std::vector<Dust>& dusts);

void DrawObstacles(const std::vector<Obstacle>& obstacles);

void DrawAim(const Robot& robot);

void DrawShots(const int remainingShots);

void DrawGame(const Robot& robot,const std::vector<Dust>& dusts,const std::vector<Obstacle>& obstacles,const int remainingShots);

void DrawUI();

void DrawDebug(const Robot& robot);

void DrawGameResult(const GameState& gameState);
