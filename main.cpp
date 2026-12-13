#include <vector>
#include <array>
#include <raylib.h>
#include <raymath.h>

using namespace std;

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

bool DecelerateRobot(
	Vector2& velocity,
	const float dt,
	const float deceleration
){
	float speed=Vector2Length(velocity);
	float deltaV=deceleration*dt;
	if(speed<=deltaV){
		velocity={0.0f,0.0f};
		return true;
	}else{
		velocity -= deltaV*Vector2Normalize(velocity);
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

void DrawRobot(const Robot& robot){
	//関数
}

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

	const float corr=1.0f;
	float max = 600;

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
			robot=initialRobot;
			dusts=initialDusts;
			remainingShots=maxShots;
			gameState=GameState::Playing;
		}

		if(gameState==GameState::Playing){
			switch (robot.state) {
				
				case RobotState::Placing:{break;}

				case RobotState::Idle:{
					if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && Vector2Distance(robot.position,GetMousePosition()) <= robot.radius){
						robot.state=RobotState::Aiming;
					}
					break;
				}

				case RobotState::Aiming:{
					if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)){
						Vector2 diff=robot.position-GetMousePosition();
						if (Vector2Length(diff) > robot.radius){
							robot.velocity = corr*diff;
							if(Vector2Length(robot.velocity) > max){
								robot.velocity=max*Vector2Normalize(robot.velocity);
							}
							robot.state=RobotState::Moving;
							remainingShots--;
						} else {
							robot.state=RobotState::Idle;
						}
					}
					break;
				}

				case RobotState::Moving:{
					robot.position += robot.velocity*dt;
					
					CollectDust(robot,dusts);

					//Collision
					CheckWallCollision(robot,screenWidth,screenHeight);
					CheckObstacleCollision(robot,obstacles);

					bool stopped = DecelerateRobot(
						robot.velocity,
						dt,
						robot.deceleration
					);
					if(stopped){
						robot.state=RobotState::Idle;
					}
					break;
				}
			}
		}

		//Judge
		bool allCollected=true;
		for (size_t i=0;i<dusts.size();i++){
			if(!dusts[i].collected){
				allCollected=false;
				break;
			}
		}
		if(allCollected){
			gameState = GameState::Clear;
		} else if (remainingShots==0 && robot.state==RobotState::Idle){
			gameState=GameState::GameOver;
		}

        // Draw
        BeginDrawing();
        ClearBackground(BLACK);
		DrawText("Cleaner",300,25,20,RED);
		DrawText(
			TextFormat("Shots: %d", remainingShots),
			20,60,20,WHITE
		);
        DrawCircleV(robot.position,robot.radius,SKYBLUE);
		for(size_t i=0;i<dusts.size();i++){
			if(dusts[i].collected==false){
				DrawCircleV(dusts[i].position,dusts[i].radius,WHITE);
			}
		}
		for(size_t i=0;i<obstacles.size();i++){
			DrawRectangleV(obstacles[i].position,obstacles[i].size,GRAY);
		}
		if (robot.state==RobotState::Aiming){
			Vector2 target=2*robot.position-GetMousePosition();
			DrawLineV(GetMousePosition(),target,YELLOW);
		}

		// Debug
		if (debugMode) {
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

		if(gameState == GameState::Clear){
			DrawTextCentered("GAME CLEAR!",{300,400},40,GREEN);
			DrawTextCentered("Press R to Retry",{300,450},20,WHITE);
		}else if(gameState==GameState::GameOver){
			DrawTextCentered("GAME OVER",{300,400},40,RED);
			DrawTextCentered("Press R to Retry",{300,450},20,WHITE);
		}

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
