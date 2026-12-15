#include <vector>
#include <raylib.h>
#include <raymath.h>

#include "Types.hpp"
#include "Stage.hpp"

using namespace std;

void ResetStage(
	const Stage& stage,
	Robot& robot,
	vector<Dust>& dusts,
	int& remainingShots,
	GameState& gameState
){
	robot=stage.initialRobot;
	dusts=stage.initialDusts;
	remainingShots=stage.maxShots;
	gameState=GameState::Playing;
}
