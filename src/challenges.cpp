#include "challenges.h"

#include "raylib.h"

#include <cmath>

const ChallengeInfo &GetChallengeInfo(Challenge challenge)
{
	// Same order as the enum.
	static const ChallengeInfo info[kChallengeCount] = {
		{"Thick Hide", "Gorillas need 1 more hit.", 2},
		{"Adrenaline", "Gorillas move 15% faster.", 4},
		{"Trickster", "Gorillas fake you out more often.", 4},
		{"Pint-Sized", "Gorillas are 12% smaller.", 3},
		{"Reinforcements", "3 more gorillas per level.", 3},
		{"Short Fuse", "The level timer is 15% shorter.", 3},
		{"Costly Miss", "Each miss costs 1 more HP.", 2},
		{"Second Wind", "A hurt gorilla heals 1 hit if left alone for 4s.", 3},
		{"Camouflage", "Gorillas nearly vanish for 1s every 6s.", 3},
		{"Decoys", "2 mirrored fakes per level. Clicking one costs HP.", 3},
		{"Enraged", "A hit gorilla speeds up for 2s.", 3},
		{"Mud Splat", "A defeated gorilla leaves mud that hides the area for 2s.", 3},
		{"Slippery", "10% chance a gorilla dodges your hit.", 3},
		{"Silverback", "A big gorilla with triple health joins each level.", 3},
		{"Last Stand", "The final 3 gorillas move 40% faster.", 3},
		{"Joker Gorilla", "Im just the Joker Baby!", 3},
		{"Size Roulette", "Gorillas keep changing size.", 3},
	};
	return info[(int)challenge];
}

int Challenges::ExtraHits() const { return Count(Challenge::ThickHide); }
float Challenges::SpeedScale() const { return std::pow(1.15f, (float)Count(Challenge::Adrenaline)); }
float Challenges::FakeRateScale() const { return 1.0f + 0.5f * Count(Challenge::Trickster); }
float Challenges::SizeScale() const { return std::pow(0.88f, (float)Count(Challenge::PintSized)); }
int Challenges::ExtraGorillas() const { return kReinforcementsPerStack * Count(Challenge::Reinforcements); }
float Challenges::TimerScale() const { return std::pow(0.85f, (float)Count(Challenge::ShortFuse)); }
int Challenges::ExtraMissDamage() const { return Count(Challenge::CostlyMiss); }

float Challenges::HealDelay() const
{
	const int n = Count(Challenge::SecondWind);
	return n == 0 ? 0.0f : 4.0f / n;
}

float Challenges::HiddenSeconds() const { return 1.0f * Count(Challenge::Camouflage); }
int Challenges::DecoyCount() const { return kDecoysPerStack * Count(Challenge::Decoys); }
float Challenges::EnragedBoost() const { return 1.0f + 0.5f * Count(Challenge::Enraged); }

float Challenges::MudSizeScale() const
{
	const int n = Count(Challenge::MudSplat);
	return n == 0 ? 0.0f : 1.0f + 0.25f * (n - 1);
}

int Challenges::DodgePercent() const { return 10 * Count(Challenge::Slippery); }
int Challenges::SilverbackCount() const { return Count(Challenge::Silverback); }
float Challenges::LastStandBoost() const { return 1.0f + 0.4f * Count(Challenge::LastStand); }
int Challenges::JokerCount() const { return Count(Challenge::Joker); }

float Challenges::SizeRange() const
{
	const int n = Count(Challenge::SizeRoulette);
	return n == 0 ? 0.0f : 0.2f + 0.1f * (n - 1);
}

std::vector<Challenge> RollChallengeOffers(const Challenges &current, int count)
{
	std::vector<Challenge> pool;
	for (int i = 0; i < kChallengeCount; i++)
	{
		const Challenge c = (Challenge)i;
		if (current.Count(c) < GetChallengeInfo(c).maxStacks) pool.push_back(c);
	}

	std::vector<Challenge> offers;
	while ((int)offers.size() < count && !pool.empty())
	{
		const int pick = GetRandomValue(0, (int)pool.size() - 1);
		offers.push_back(pool[pick]);
		pool.erase(pool.begin() + pick);
	}
	return offers;
}
