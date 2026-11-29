#pragma once
// The "pick 1 of 3" upgrades: their card text, how often each can be taken, and what a given
// number of copies is worth. All balance numbers for upgrades live here. No window needed.

#include <array>
#include <vector>

enum class Upgrade
{
	FatFinger,
	Tranquilizer,
	SplashClick,
	ChainLightning,
	PokerFace,
	FreezeFrame,
	HiredHunter,
	HeadStart,
	WreckingBall,
	HeavyHands,
	CriticalSmack,
	RottenBanana,
	ExtraTime,
	TimeThief,
	SecondChance,
	AllOrNothing,
	Count
};

constexpr int kUpgradeCount = (int)Upgrade::Count;

struct UpgradeInfo
{
	const char *name;
	const char *description; // what one copy does
	int maxStacks;           // no longer offered after this many
};

const UpgradeInfo &GetUpgradeInfo(Upgrade upgrade);

// How many copies of each upgrade the player owns, and the resulting stats.
struct Upgrades
{
	std::array<int, kUpgradeCount> stacks{};

	int Count(Upgrade u) const { return stacks[(int)u]; }

	float HitAreaScale() const;     // clickable area multiplier
	float SpeedScale() const;       // enemy speed multiplier
	float FakeRateScale() const;    // how fast the next fake-out approaches
	float SplashRadius() const;     // in enemy heights; 0 = no splash
	int ChainPercent() const;
	int CritPercent() const;
	int ClickDamage() const;        // before criticals
	float FreezeSeconds() const;    // 0 = never
	float HunterInterval() const;   // seconds; 0 = no hunter
	int HeadStartCount() const;
	int WreckDamage() const;        // 0 = no wrecking ball
	float PoisonInterval() const;   // seconds; 0 = no poison
	float ExtraSeconds() const;     // added to every level's timer
	float SecondsPerDefeat() const;
};

constexpr int kCritMultiplier = 3;
constexpr int kSecondChanceHp = 2;

// Up to `count` different upgrades, picked at random from those not yet maxed out.
// All or Nothing is left out unless `allowAllOrNothing`.
std::vector<Upgrade> RollUpgradeOffers(const Upgrades &owned, int count, bool allowAllOrNothing = true);
