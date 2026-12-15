#include <vector>
#include <raylib.h>
#include <raymath.h>

#include "Types.hpp"
#include "Render.hpp"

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
