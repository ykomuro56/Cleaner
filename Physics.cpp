#include "Physics.hpp"
#include <raymath.h>

using namespace std;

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

