#include <vector>
#include <array>
#include <raylib.h>
#include <raymath.h>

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

//State

enum class RobotState {
	Placing,
	Idle,
	Aiming,
	Moving
};

enum class GameState {
	Playing,
	Clear,
	GameOver
};

//Object

struct Robot {
	Vector2 position;
	Vector2 velocity;
	float deceleration;
	float radius;
	RobotState state;
};

struct Dust {
	Vector2 position;
	float radius;
	bool collected;
};

struct Obstacle {
	Vector2 position;
	Vector2 size;
	float Left() const {
		return position.x;
	}
	float Right() const {
		return position.x + size.x;
	}
	float Top() const {
		return position.y;
	}
	float Bottom() const {
		return position.y + size.y;
	}
	array<Vector2, 4> GetCorners() const {
		array<Vector2, 4> corners;
		corners[0] = {Left(),Top()};
		corners[1] = {Right(),Top()};
		corners[2] = {Right(),Bottom()};
		corners[3] = {Left(),Bottom()};

		return corners;
	}; 
};

//Process

bool LaunchRobot(
	Robot& robot,
	const Vector2 mousePosition,
	const float launchScale,
	const float maxLaunchSpeed
){
	Vector2 diff=robot.position-mousePosition;
	if (Vector2Length(diff) > robot.radius){
		robot.velocity = launchScale*diff;
		if(Vector2Length(robot.velocity) > maxLaunchSpeed){
			robot.velocity=maxLaunchSpeed*Vector2Normalize(robot.velocity);
		}
		return true;
	} else {
		return false;
	}
}

void MoveRobot(
	Robot& robot,
	const float dt
){
	robot.position += robot.velocity*dt;
}

bool DecelerateRobot(
	Robot& robot,
	const float dt
){
	float speed=Vector2Length(robot.velocity);
	float deltaV=robot.deceleration*dt;
	if(speed<=deltaV){
		robot.velocity={0.0f,0.0f};
		return true;
	}else{
		robot.velocity -= deltaV*Vector2Normalize(robot.velocity);
		return false;
	}
}

void CollectDust(
	const Robot& robot,
	vector<Dust>& dusts
){
	for(size_t i=0;i<dusts.size();i++){
		if(!dusts[i].collected){
			float distance = Vector2Distance(robot.position,dusts[i].position);
			float sum = robot.radius + dusts[i].radius;
			if(distance<=sum){
				dusts[i].collected=true;
			}
		}
	}
}

void CheckWallCollision(
	Robot& robot,
	const int screenWidth,
	const int screenHeight
){
	if(robot.position.x>= screenWidth - robot.radius && robot.velocity.x > 0){
		robot.velocity.x = -robot.velocity.x;
		robot.position.x = 2*screenWidth - 2*robot.radius -robot.position.x;
	}
	if(robot.position.x <= robot.radius && robot.velocity.x < 0){
		robot.velocity.x = -robot.velocity.x;
		robot.position.x = 2*robot.radius-robot.position.x;
	}
	if(robot.position.y>= screenHeight - robot.radius && robot.velocity.y > 0){
		robot.velocity.y = -robot.velocity.y;
		robot.position.y = 2*screenHeight - 2*robot.radius -robot.position.y;
	}
	if(robot.position.y <= robot.radius && robot.velocity.y < 0){
		robot.velocity.y = -robot.velocity.y;
		robot.position.y = 2*robot.radius-robot.position.y;
	}

}

void CheckObstacleCollision(
	Robot& robot,
	const vector<Obstacle>& obstacles
){
	static constexpr array<Vector2,4>cornerSigns={
		Vector2{-1,-1},
		Vector2{1,-1},
		Vector2{1,1},
		Vector2{-1,1}
	};
	for(size_t i=0;i<obstacles.size();i++){
		float left=obstacles[i].Left();
		float right=obstacles[i].Right();
		float top=obstacles[i].Top();
		float bottom=obstacles[i].Bottom();
		array<Vector2,4> corners=obstacles[i].GetCorners();
		bool cornerhit=false;
		for(size_t j=0;j<corners.size();j++){
			Vector2 diff=robot.position-corners[j];
			float distance=Vector2Distance(robot.position,corners[j]);
			Vector2 normal=Vector2Normalize(diff);
			float direction=Vector2DotProduct(robot.velocity,normal);
			if(direction<0 && distance<=robot.radius && diff.x*cornerSigns[j].x>0 && diff.y*cornerSigns[j].y > 0){
				robot.velocity=robot.velocity-2*direction*normal;
				cornerhit=true;
				break;
			}
		}
		if(!cornerhit){
			if(robot.position.x>=left && robot.position.x<=right && robot.position.y>=top-robot.radius && robot.position.y<=top && robot.velocity.y>=0){
				robot.velocity.y = -robot.velocity.y;
			}
			if(robot.position.x>=left && robot.position.x<=right && robot.position.y<=bottom+robot.radius && robot.position.y>=bottom && robot.velocity.y<=0){
				robot.velocity.y = -robot.velocity.y;
			}
			if(robot.position.y>=top && robot.position.y<=bottom && robot.position.x<=right+robot.radius && robot.position.x>=right && robot.velocity.x<=0){
				robot.velocity.x = -robot.velocity.x;
			}
			if(robot.position.y>=top && robot.position.y<=bottom && robot.position.x>=left-robot.radius && robot.position.x<=left && robot.velocity.x>=0){
				robot.velocity.x = -robot.velocity.x;
			}
		}
	}
}

bool UpdateRobotPhysics(
	Robot& robot,
	vector<Dust>& dusts,
	const vector<Obstacle>& obstacles,
	const int screenWidth,
	const int screenHeight,
	const float dt
){
	MoveRobot(robot,dt);
	CollectDust(robot,dusts);
	CheckWallCollision(robot,screenWidth,screenHeight);
	CheckObstacleCollision(robot,obstacles);
	return DecelerateRobot(robot,dt);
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
		
		case RobotState::Placing:{break;}

		case RobotState::Idle:{
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && Vector2Distance(robot.position,GetMousePosition()) <= robot.radius){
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
			bool stopped = UpdateRobotPhysics(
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
	Robot& robot,
	const Robot& initialRobot,
	vector<Dust>& dusts,
	const vector<Dust>& initialDusts,
	int& remainingShots,
	const int maxShots,
	GameState& gameState
){
	robot=initialRobot;
	dusts=initialDusts;
	remainingShots=maxShots;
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

	GameState gameState=GameState::Playing;

	const int maxShots=2;
	int remainingShots=maxShots;

	const Robot initialRobot = {
		{300.0f, 700.0f},
		{0.0f, 0.0f},
		60,
		15,
		RobotState::Idle
	};
	Robot robot = initialRobot;

	const float launchScale=1.0f;
	const float maxLaunchSpeed = 600;

	const vector<Dust> initialDusts = {
		{{525.0f, 475.0f}, 25, false},
		{{525.0f, 275.0f}, 25, false},
		{{525.0f, 150.0f}, 25, false}
	};

	vector<Dust> dusts = initialDusts;

	vector<Obstacle> obstacles;
	obstacles.push_back({{150.0f,300.0f},{300.0f,50.0f}});

    while (!WindowShouldClose()) {

        // Update
		float dt = GetFrameTime();

		if(IsKeyPressed(KEY_D)){
			debugMode=!debugMode;
		}
		if(IsKeyPressed(KEY_R) && gameState!=GameState::Playing){
			ResetStage(
				robot,
				initialRobot,
				dusts,
				initialDusts,
				remainingShots,
				maxShots,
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
