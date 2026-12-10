#include <vector>
#include <raylib.h>
#include <raymath.h>

using namespace std;

int main() {
	const int screenWidth = 600;
	const int screenHeight = 800;
    InitWindow(screenWidth,screenHeight,"Cleaner");
    SetTargetFPS(60);
	
	struct Robot {
		Vector2 position;
		Vector2 velosity;
		float radius;
	};
	Robot robot={{300.0f,700.0f},{100.0f,-200.0f},25};

	struct Dust {
		Vector2 position;
		float radius;
		bool collected;
	};
	vector<Dust> dusts;
	dusts.push_back({{525.0f,475.0f},25,false});
	dusts.push_back({{525.0f,275.0f},25,false});
	dusts.push_back({{525.0f,150.0f},25,false});

	struct Obstacle {
		Vector2 position;
		Vector2 size;
	};
	vector<Obstacle> obstacles;
	obstacles.push_back({{150.0f,300.0f},{300.0f,50.0f}});

    while (!WindowShouldClose()) {

        // Update
		float dt = GetFrameTime();
		robot.position += robot.velosity*dt;

		for(size_t i=0;i<dusts.size();i++){
			if(dusts[i].collected==false){
				float distance = Vector2Distance(robot.position,dusts[i].position);
				float sum = robot.radius + dusts[i].radius;
				if(distance<=sum){
					dusts[i].collected=true;
				}
			}
		}

		if(robot.position.x>= screenWidth - robot.radius || robot.position.x<= robot.radius){
			robot.velosity.x = -robot.velosity.x;
		}
		if(robot.position.y>= screenHeight - robot.radius || robot.position.y<= robot.radius){
			robot.velosity.y = -robot.velosity.y;
		}

        // Draw
        BeginDrawing();
        ClearBackground(BLACK);
		DrawText("Cleaner",300,25,20,RED);
		DrawFPS(50,25);
        DrawCircleV(robot.position,robot.radius,SKYBLUE);
		for(size_t i=0;i<dusts.size();i++){
			if(dusts[i].collected==false){
				DrawCircleV(dusts[i].position,dusts[i].radius,WHITE);
			}
		}
		for(size_t i=0;i<obstacles.size();i++){
			DrawRectangleV(obstacles[i].position,obstacles[i].size,GRAY);
		}
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
