#include "Game.hpp"
#include "Physics.hpp"
#include <vector>
#include <raymath.h>

using namespace std;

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
