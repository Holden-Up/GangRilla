#pragma once
// The rules of one roguelite run: levels, HP, the level timer, hits, defeats and what the
// upgrades do. No drawing here, and no window needed.

#include "enemy.h"
#include "upgrades.h"

#include <vector>

constexpr int kLevelCount = 10;

constexpr int kStartHp = 10;
constexpr int kMissDamage = 1;    // HP lost per missed click
constexpr int kTimeoutDamage = 3; // HP lost when a level's timer runs out (it then restarts)

constexpr float kTauntSeconds = 1.5f;

// How many enemies a level has (levels start at 1).
constexpr int EnemiesForLevel(int level) { return 3 + 2 * (level - 1); }

// Hits needed per enemy: 1 on levels 1-3, 2 on levels 4-6, 3 from level 7.
constexpr int EnemyHpForLevel(int level) { return level <= 3 ? 1 : (level <= 6 ? 2 : 3); }

// Seconds on a level's timer, before upgrades.
constexpr float BaseSecondsForLevel(int level)
{
	return 10.0f + 1.2f * EnemiesForLevel(level) * EnemyHpForLevel(level);
}

enum class RunState { Playing, LevelCleared, Dead };

// A defeated enemy flying across the screen (Wrecking Ball).
struct Flyer
{
	Vector2 position; // top-left, pixels
	Vector2 velocity; // pixels per second
	float spin = 0.0f; // degrees, for drawing
};

// A short-lived visual: floating text, a lightning bolt, etc.
struct Effect
{
	enum class Type { Text, Lightning, Splash, Hunter };
	Type type;
	Vector2 from, to;
	const char *text; // Type::Text only
	float radius;     // Type::Splash only
	float timeLeft, duration;
};

class Run
{
public:
	// The window and enemy size everything is measured against. Call before StartLevel/Click/Update.
	void SetField(int screenWidth, int screenHeight, Vector2 enemySize);

	void Reset(); // a new run: full HP, no upgrades. Follow with StartLevel(1).
	void StartLevel(int number);
	void Take(Upgrade upgrade);

	// A left click at `point`. Returns true if it hit an enemy; a miss costs HP.
	bool Click(Vector2 point);

	void Update(float dt);        // advances the level while it is being played
	void UpdateEffects(float dt); // visuals; may keep running after the level ends

	RunState State() const;
	int Level() const { return level; }
	int Hp() const { return hp; }
	int MaxHp() const { return maxHp; } // starting HP plus Second Chance bonuses
	int TotalDefeated() const { return totalDefeated; }
	int Clicks() const { return clicks; }             // clicks made during levels
	int Misses() const { return misses; }             // ...of which hit nothing
	float TimePlayed() const { return timePlayed; }   // seconds of level time, pauses excluded
	float TimeLeft() const { return timeLeft; }
	float LevelSeconds() const;
	bool Frozen() const { return freezeTimer > 0.0f; }
	float TauntTimer() const { return tauntTimer; } // > 0 while the gorilla's text is showing
	const Enemy &TauntSpot() const { return tauntSpot; }
	const Upgrades &Owned() const { return upgrades; }
	const std::vector<Enemy> &Enemies() const { return enemies; } // the ones still standing
	const std::vector<Flyer> &Flyers() const { return flyers; }
	const std::vector<Effect> &Effects() const { return effects; }
	Vector2 EnemyPixelSize() const { return size; }
	Rectangle RectOf(const Enemy &enemy) const { return EnemyRect(enemy, size, width, height); }

private:
	int FindTarget(Vector2 point) const; // index of the enemy a click lands on, or -1
	int IndexOf(int id) const;
	Vector2 CentreOf(const Enemy &enemy) const;
	void Damage(int id, int amount, bool fromPoison, Vector2 pushedFrom);
	void Defeat(int index, Vector2 pushedFrom);
	void Hurt(int amount);
	void UpdateHunter(float dt);
	void UpdatePoison(float dt);
	void UpdateFlyers(float dt);
	void AddText(const char *text, Vector2 at);

	int width = 1280, height = 720;
	Vector2 size{83, 108};

	int level = 1;
	int hp = kStartHp;
	int maxHp = kStartHp;
	int totalDefeated = 0;
	int clicks = 0, misses = 0;
	float timePlayed = 0.0f;
	float timeLeft = 0.0f;
	float freezeTimer = 0.0f;
	float hunterTimer = 0.0f;
	float tauntTimer = 0.0f;
	Enemy tauntSpot;
	int nextId = 1;

	Upgrades upgrades;
	std::vector<Enemy> enemies;
	std::vector<Flyer> flyers;
	std::vector<Effect> effects;
};
