#include <vector>
#include <array>
#include <raylib.h>
#include <raymath.h>

#include "Types.hpp"
#include "Physics.hpp"
#include "Game.hpp"
#include "Stage.hpp"
#include "Render.hpp"

using namespace std;

//Main Process

int main() {
	
	//Definition
	const int screenWidth = 600;
	const int screenHeight = 800;
    InitWindow(screenWidth,screenHeight,"Cleaner");
    SetTargetFPS(60);

	bool debugMode=true;

	const float launchScale=1.0f;
	const float maxLaunchSpeed = 600;

	const Stage stage1 = {
		{
			{300.0f, 700.0f},
			{0.0f, 0.0f},
			60,
			15,
			RobotState::Idle
		},
		{
			{{525.0f, 475.0f}, 25, false},
			{{525.0f, 275.0f}, 25, false},
			{{525.0f, 150.0f}, 25, false}
		},
		{
			{{150.0f,300.0f},{300.0f,50.0f}}
		},
		2
	};

	Robot robot{};
	vector<Dust> dusts;
	int remainingShots{};
	GameState gameState = GameState::Playing;

	const vector<Obstacle>& obstacles = stage1.obstacles;

	ResetStage(
		stage1,
		robot,
		dusts,
		remainingShots,
		gameState
	);

    while (!WindowShouldClose()) {

        // Update
		float dt = GetFrameTime();

		if(IsKeyPressed(KEY_D)){
			debugMode=!debugMode;
		}
		if(IsKeyPressed(KEY_R) && gameState!=GameState::Playing){
			ResetStage(
				stage1,
				robot,
				dusts,
				remainingShots,
				gameState
			);
		}

		if(gameState==GameState::Playing){
			UpdateRobotState(
				robot,
				dusts,
				obstacles,
				screenWidth,
				screenHeight,
				dt,
				launchScale,
				maxLaunchSpeed,
				remainingShots
			);
			gameState = CheckGameResult(robot,dusts,remainingShots);
		}

        // Draw
        BeginDrawing();
        ClearBackground(BLACK);

		DrawUI();

		DrawGame(robot,dusts,obstacles,remainingShots);

		// Debug
		if (debugMode) {
			DrawDebug(robot);
		}

		if (gameState!=GameState::Playing){
			DrawGameResult(gameState);
		}
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
