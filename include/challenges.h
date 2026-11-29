#pragma once
// The challenges picked from level 5 on: buffs for the gorillas. Their card text, stacking limits
// and what a given number of copies does. All balance numbers for challenges live here.

#include <array>
#include <vector>

enum class Challenge
{
	ThickHide,
	Adrenaline,
	Trickster,
	PintSized,
	Reinforcements,
	ShortFuse,
	CostlyMiss,
	SecondWind,
	Camouflage,
	Decoys,
	Enraged,
	MudSplat,
	Slippery,
	Silverback,
	LastStand,
	Joker,
	SizeRoulette,
	Count
};

constexpr int kChallengeCount = (int)Challenge::Count;

struct ChallengeInfo
{
	const char *name;
	const char *description;
	int maxStacks; // no longer offered or triggered after this many
};

const ChallengeInfo &GetChallengeInfo(Challenge challenge);

// Challenges in force: those picked for the run, plus any the Joker switched on for this level.
struct Challenges
{
	std::array<int, kChallengeCount> picked{};
	std::array<int, kChallengeCount> thisLevel{};

	int Count(Challenge c) const { return picked[(int)c] + thisLevel[(int)c]; }

	int ExtraHits() const;
	float SpeedScale() const;
	float FakeRateScale() const;
	float SizeScale() const;
	int ExtraGorillas() const;
	float TimerScale() const;
	int ExtraMissDamage() const;
	float HealDelay() const;       // seconds untouched before healing 1 hit; 0 = never
	float HiddenSeconds() const;   // out of every kCamouflagePeriod; 0 = never
	int DecoyCount() const;
	float EnragedBoost() const;    // speed multiplier just after being hit
	float MudSizeScale() const;    // 0 = no mud
	int DodgePercent() const;
	int SilverbackCount() const;
	float LastStandBoost() const;  // speed multiplier for the final few
	int JokerCount() const;
	float SizeRange() const;       // sizes drift between 1 - range and 1 + range; 0 = fixed
};

constexpr int kDecoysPerStack = 2;
constexpr int kReinforcementsPerStack = 3;
constexpr float kCamouflagePeriod = 6.0f;
constexpr float kEnragedSeconds = 2.0f;
constexpr float kMudSeconds = 2.0f;
constexpr int kLastStandSize = 3; // "the final 3"

// Up to `count` different challenges, picked at random from those not yet maxed out.
std::vector<Challenge> RollChallengeOffers(const Challenges &current, int count);
