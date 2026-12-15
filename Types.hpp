#pragma once

#include <vector>
#include <array>
#include <raylib.h>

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
	std::array<Vector2, 4> GetCorners() const {
		std::array<Vector2, 4> corners;
		corners[0] = {Left(),Top()};
		corners[1] = {Right(),Top()};
		corners[2] = {Right(),Bottom()};
		corners[3] = {Left(),Bottom()};

		return corners;
	}; 
};

struct Stage {
	Robot initialRobot;
	std::vector<Dust> initialDusts;
	std::vector<Obstacle> obstacles;
	int maxShots;
};

