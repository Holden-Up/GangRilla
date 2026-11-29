#pragma once
// The enemies (gorillas): their weaving/faking movement and how they bounce off each other.

#include "raylib.h"

#include <vector>

struct Enemy
{
	// Position as a fraction (0..1) of the room it has to move in, so it behaves the same at every
	// resolution and is always fully inside the window.
	float x = 0.5f, y = 0.5f;

	// Motion state: a heading (radians) and a speed (screen-fractions per second) that wander
	// randomly, plus a basketball-style "fake" (lunge, plant, cut back the other way).
	float heading = 0.0f;
	float speed = 0.35f, targetSpeed = 0.35f;
	float speedTimer = 1.0f;  // time until the next random speed change
	float moveTime = 0.0f;    // drives the constant weaving
	float feintTimer = 1.5f;  // time until the next fake
	int feintStage = 0;       // 0 = normal, 1 = lunge, 2 = plant, 3 = burst away
	float stageTimer = 0.0f;
	float fakeHeading = 0.0f;
	float feintSide = 1.0f;

	// Combat state.
	int id = 0;              // stays the same while others are removed
	int hp = 1, maxHp = 1;
	bool poisoned = false;
	float poisonTimer = 0.0f; // time until the next poison damage
};

// Upgrades that change how enemies move.
struct MoveMods
{
	float speedScale = 1.0f;
	float fakeRateScale = 1.0f; // below 1 = fake-outs come less often
};

// The size every enemy is drawn at, for an image of the given width/height ratio.
Vector2 EnemySize(int screenHeight, float aspect);

// Where an enemy is drawn / clickable.
Rectangle EnemyRect(const Enemy &enemy, Vector2 size, int screenWidth, int screenHeight);

// `count` enemies at random spots, not overlapping each other where there is room.
std::vector<Enemy> SpawnEnemies(int count, Vector2 size, int screenWidth, int screenHeight);

// Advances every enemy by dt seconds, bouncing them off the window edges and each other.
void UpdateEnemies(std::vector<Enemy> &enemies, float dt, Vector2 size, int screenWidth, int screenHeight,
                   MoveMods mods = {});
