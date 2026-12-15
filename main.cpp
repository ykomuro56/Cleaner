#include <vector>
#include <array>
#include <raylib.h>
#include <raymath.h>

#include "Types.hpp"
#include "Physics.hpp"

using namespace std;

//Tools

void DrawTextCentered(const char* text,Vector2 center,int fontSize,Color color){
	int textWidth=MeasureText(text,fontSize);
	DrawText(
		text,
		center.x-textWidth/2.0f,
		center.y-fontSize/2.0f,
		fontSize,
		color
	);
}


void UpdateRobotState(
    Robot& robot,
    vector<Dust>& dusts,
    const vector<Obstacle>& obstacles,
    const int screenWidth,
    const int screenHeight,
    const float dt,
    const float launchScale,
    const float maxLaunchSpeed,
    int& remainingShots
){
    switch (robot.state) {

        case RobotState::Placing:{
            break;
        }

        case RobotState::Idle:{
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
                && Vector2Distance(robot.position,GetMousePosition()) <= robot.radius){
                robot.state=RobotState::Aiming;
            }
            break;
        }

        case RobotState::Aiming:{
            if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT)){
                bool launch=LaunchRobot(
                    robot,
                    GetMousePosition(),
                    launchScale,
                    maxLaunchSpeed
                );
                if(launch){
                    robot.state=RobotState::Moving;
                    remainingShots--;
                }else{
                    robot.state=RobotState::Idle;
                }
            }
            break;
        }

        case RobotState::Moving:{
            bool stopped=UpdateRobotPhysics(
                robot,
                dusts,
                obstacles,
                screenWidth,
                screenHeight,
                dt
            );
            if(stopped){
                robot.state=RobotState::Idle;
            }
            break;
        }
    }
}

GameState CheckGameResult(
	const Robot& robot,
	const vector<Dust>& dusts,
	const int remainingShots
){
	bool allCollected=true;
	for (size_t i=0;i<dusts.size();i++){
		if(!dusts[i].collected){
			allCollected=false;
			break;
		}
	}
	if(allCollected){
		return GameState::Clear;
	} else if (remainingShots==0 && robot.state==RobotState::Idle){
		return GameState::GameOver;
	}
	return GameState::Playing;
}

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

//Draw

void DrawRobot(const Robot& robot){
	DrawCircleV(robot.position,robot.radius,SKYBLUE);
}

void DrawDusts(const vector<Dust>& dusts){
	for(size_t i=0;i<dusts.size();i++){
		if(dusts[i].collected==false){
			DrawCircleV(dusts[i].position,dusts[i].radius,WHITE);
		}
	}
}

void DrawObstacles(const vector<Obstacle>& obstacles){
	for(size_t i=0;i<obstacles.size();i++){
		DrawRectangleV(obstacles[i].position,obstacles[i].size,GRAY);
	}
}

void DrawAim(const Robot& robot){
	Vector2 target=2*robot.position-GetMousePosition();
	DrawLineV(GetMousePosition(),target,YELLOW);
}

void DrawShots(const int remainingShots){
	DrawText(
		TextFormat("Shots: %d", remainingShots),
		20,60,20,WHITE
	);
}

void DrawGame(const Robot& robot,const vector<Dust>& dusts,const vector<Obstacle>& obstacles,const int remainingShots){
	DrawRobot(robot);
	DrawDusts(dusts);
	DrawObstacles(obstacles);
	if (robot.state==RobotState::Aiming){
		DrawAim(robot);
	}
	DrawShots(remainingShots);
}

void DrawUI(){
	DrawText("Cleaner",300,25,20,RED);
}

void DrawDebug(const Robot& robot){
	DrawFPS(20, 25);

	DrawText(
		TextFormat("Speed: %.2f", Vector2Length(robot.velocity)),
		20, 90, 20, WHITE
	);

	DrawText(
		TextFormat("Position: (%.1f, %.1f)",
				   robot.position.x, robot.position.y),
		20, 120, 20, WHITE
	);

	switch (robot.state) {
		case RobotState::Placing:
			DrawText("Placing", 20, 150, 20, WHITE);
			break;

		case RobotState::Idle:
			DrawText("Idle", 20, 150, 20, WHITE);
			break;

		case RobotState::Aiming:
			DrawText("Aiming", 20, 150, 20, YELLOW);
			break;

		case RobotState::Moving:
			DrawText("Moving", 20, 150, 20, SKYBLUE);
			break;
	}
}

void DrawGameResult(const GameState& gameState){
	if(gameState == GameState::Clear){
		DrawTextCentered("GAME CLEAR!",{300,400},40,GREEN);
		DrawTextCentered("Press R to Retry",{300,450},20,WHITE);
	}else if(gameState==GameState::GameOver){
		DrawTextCentered("GAME OVER",{300,400},40,RED);
		DrawTextCentered("Press R to Retry",{300,450},20,WHITE);
	}
}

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
