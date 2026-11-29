#pragma once
// The rules of one roguelite run: levels, HP, the level timer, hits, defeats and what the
// upgrades and challenges do. No drawing here, and no window needed.

#include "challenges.h"
#include "enemy.h"
#include "upgrades.h"

#include <string>
#include <vector>

constexpr int kLevelCount = 15; // the last one is the boss battle

constexpr int kStartHp = 10;
constexpr int kMissDamage = 1;    // HP lost per missed click
constexpr int kTimeoutDamage = 3; // HP lost when a level's timer runs out (it then restarts)

constexpr float kTauntSeconds = 1.5f;

constexpr int kAllOrNothingHp = 1;      // HP during the level after picking All or Nothing
constexpr int kFirstChallengeLevel = 5; // clearing this level or a later one also offers a challenge

// Boss battle.
constexpr int kBossHp = 30;
constexpr float kBossScale = 2.2f;     // boss size compared with a normal gorilla
constexpr float kSlenderWidth = 0.55f; // every gorilla's width on the boss level

constexpr float kSilverbackScale = 1.35f;
constexpr int kSilverbackHpFactor = 3;

constexpr bool IsBossLevel(int level) { return level == kLevelCount; }

// How many normal enemies a level has, before challenges (levels start at 1).
constexpr int EnemiesForLevel(int level) { return 3 + 2 * (level - 1); }

// Hits needed per enemy: 1 on levels 1-3, 2 on levels 4-6, 3 from level 7.
constexpr int EnemyHpForLevel(int level) { return level <= 3 ? 1 : (level <= 6 ? 2 : 3); }

// Seconds on a level's timer, before upgrades and challenges.
constexpr float BaseSecondsForLevel(int level)
{
	return 10.0f + 1.2f * (EnemiesForLevel(level) * EnemyHpForLevel(level) + (IsBossLevel(level) ? kBossHp : 0));
}

enum class RunState { Playing, LevelCleared, Dead };

// A defeated enemy flying across the screen (Wrecking Ball).
struct Flyer
{
	Vector2 position; // top-left, pixels
	Vector2 velocity; // pixels per second
	Vector2 size;     // pixels
	float spin = 0.0f; // degrees, for drawing
};

// Mud left behind by a defeated enemy (Mud Splat). It hides what is under it.
struct Splat
{
	Vector2 centre;
	float radius;
	float timeLeft;
};

// A short-lived visual: floating text, a lightning bolt, etc.
struct Effect
{
	enum class Type { Text, Lightning, Splash, Hunter };
	Type type;
	Vector2 from, to;
	float radius;     // Type::Splash only
	float timeLeft, duration;
	std::string text; // Type::Text only
	Color color;      // Type::Text only
};

class Run
{
public:
	// The window and base enemy size everything is measured against. Call before
	// StartLevel/Click/Update.
	void SetField(int screenWidth, int screenHeight, Vector2 enemySize);

	void Reset(); // a new run: full HP, nothing picked. Follow with StartLevel(1).
	void StartLevel(int number);
	void Take(Upgrade upgrade);
	void Take(Challenge challenge); // for the rest of the run

	// Switches a challenge on for the rest of the current level (what the Joker does).
	void Activate(Challenge challenge);

	// A left click at `point`. Returns true if it landed on a real enemy; a miss costs HP.
	bool Click(Vector2 point);

	void Update(float dt);        // advances the level while it is being played
	void UpdateEffects(float dt); // visuals; may keep running after the level ends

	RunState State() const;
	int Level() const { return level; }
	int Hp() const { return hp; }
	int MaxHp() const { return maxHp; } // starting HP plus Second Chance bonuses
	int TotalDefeated() const { return totalDefeated; }
	int Clicks() const { return clicks; }             // clicks made during levels
	int Misses() const { return misses; }             // ...of which hit nothing (or a decoy)
	float TimePlayed() const { return timePlayed; }   // seconds of level time, pauses excluded
	bool AllOrNothingLevel() const { return hpBeforeRisk > 0; } // playing the 1 HP level
	bool TakesAllOffers() const { return takeAllOffers; }       // ...and survived it: take every card
	float TimeLeft() const { return timeLeft; }
	float LevelSeconds() const;
	int LevelTotal() const { return levelTotal; } // enemies to defeat this level, in all
	int Remaining() const;                        // ...still standing (decoys don't count)
	bool Frozen() const { return freezeTimer > 0.0f; }
	bool Hidden() const;                          // Camouflage is hiding the enemies right now
	float TauntTimer() const { return tauntTimer; } // > 0 while the gorilla's text is showing
	const Enemy &TauntSpot() const { return tauntSpot; }
	const Upgrades &Owned() const { return upgrades; }
	const Challenges &Challenged() const { return challenges; }
	const std::vector<Enemy> &Enemies() const { return enemies; } // the ones still standing
	const Enemy *Boss() const;                    // nullptr if there is none (left)
	const std::vector<Flyer> &Flyers() const { return flyers; }
	const std::vector<Splat> &Splats() const { return splats; }
	const std::vector<Effect> &Effects() const { return effects; }
	Rectangle RectOf(const Enemy &enemy) const { return EnemyRect(enemy, size, width, height); }

private:
	void Spawn(EnemyKind kind);
	void ApplySize(Enemy &enemy) const;
	void TriggerJoker(Vector2 at);
	int FindTarget(Vector2 point) const; // index of the enemy a click lands on, or -1
	int IndexOf(int id) const;
	Vector2 CentreOf(const Enemy &enemy) const;
	void Damage(int id, int amount, bool fromPoison, Vector2 pushedFrom);
	void Defeat(int index, Vector2 pushedFrom);
	void Hurt(int amount);
	void MissPenalty(Vector2 at);
	void UpdateHunter(float dt);
	void UpdatePoison(float dt);
	void UpdateFlyers(float dt);
	void UpdateTraits(float dt);
	void AddText(const std::string &text, Vector2 at, Color color);
	void AddEffect(Effect::Type type, Vector2 from, Vector2 to, float radius, float seconds);

	int width = 1280, height = 720;
	Vector2 size{83, 108};

	int level = 1;
	int hp = kStartHp;
	int maxHp = kStartHp;
	int totalDefeated = 0;
	int clicks = 0, misses = 0;
	float timePlayed = 0.0f;
	bool riskNextLevel = false; // All or Nothing picked, not yet started
	int hpBeforeRisk = 0;       // HP to give back after the 1 HP level; 0 = not on it
	bool takeAllOffers = false;
	float timeLeft = 0.0f;
	float levelClock = 0.0f; // time spent on this level
	int levelTotal = 0;
	float freezeTimer = 0.0f;
	float hunterTimer = 0.0f;
	float tauntTimer = 0.0f;
	Enemy tauntSpot;
	int nextId = 1;

	Upgrades upgrades;
	Challenges challenges;
	std::vector<Enemy> enemies;
	std::vector<Flyer> flyers;
	std::vector<Splat> splats;
	std::vector<Effect> effects;
};
