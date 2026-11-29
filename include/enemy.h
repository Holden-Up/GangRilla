#pragma once
// The enemies (gorillas): their weaving/faking movement and how they bounce off each other.

#include "raylib.h"

#include <vector>

enum class EnemyKind
{
	Normal,
	Decoy,      // a fake: costs HP to click and doesn't count toward the level
	Silverback, // bigger and tougher
	Joker,      // switches on another challenge when clicked
	Boss
};

struct Enemy
{
	EnemyKind kind = EnemyKind::Normal;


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
	float healTimer = 0.0f;   // time left untouched (Second Wind)
	float rageTimer = 0.0f;   // > 0 while sped up by being hit (Enraged)

	// Size, as multiples of the base enemy size. `width`/`height` are what is used; the rest is
	// how they are worked out.
	float width = 1.0f, height = 1.0f;
	float drift = 1.0f, driftTarget = 1.0f, driftTimer = 0.0f; // Size Roulette

	float speedBoost = 1.0f; // this enemy's own speed multiplier
};

// Upgrades that change how enemies move.
struct MoveMods
{
	float speedScale = 1.0f;
	float fakeRateScale = 1.0f; // below 1 = fake-outs come less often
};

// The size every enemy is drawn at, for an image of the given width/height ratio.
Vector2 EnemySize(int screenHeight, float aspect);

// This enemy's own size in pixels, given the base size.
inline Vector2 SizeOf(const Enemy &enemy, Vector2 base) { return {base.x * enemy.width, base.y * enemy.height}; }

// Where an enemy is drawn / clickable. `size` is the base size.
Rectangle EnemyRect(const Enemy &enemy, Vector2 size, int screenWidth, int screenHeight);

// Adds `enemy` (kind and size already set) at a random spot with random movement, away from the
// others where there is room.
void AddEnemy(std::vector<Enemy> &enemies, Enemy enemy, Vector2 size, int screenWidth, int screenHeight);

// Advances every enemy by dt seconds, bouncing them off the window edges and each other.
void UpdateEnemies(std::vector<Enemy> &enemies, float dt, Vector2 size, int screenWidth, int screenHeight,
                   MoveMods mods = {});
