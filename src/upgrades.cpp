#include "upgrades.h"

#include "raylib.h"

#include <cmath>

const UpgradeInfo &GetUpgradeInfo(Upgrade upgrade)
{
	// Same order as the enum.
	static const UpgradeInfo info[kUpgradeCount] = {
		{"Fat Finger", "Clickable area is 15% bigger.", 9},
		{"Tranquilizer", "Gorillas move 10% slower.", 9},
		{"Splash Click", "Hitting a gorilla also hits those close to the cursor.", 9},
		{"Chain Lightning", "20% chance a click hit jumps to the nearest gorilla.", 5},
		{"Poker Face", "Gorillas fake you out less often.", 9},
		{"Freeze Frame", "Every 10th defeat freezes all gorillas for 1.5s.", 9},
		{"Hired Hunter", "Automatically hits a random gorilla every 8s.", 9},
		{"Head Start", "Each level begins with 1 gorilla already defeated.", 9},
		{"Wrecking Ball", "A defeated gorilla is flung and hits the first one it touches.", 9},
		{"Heavy Hands", "+1 damage per click.", 2}, // 3 damage already one-shots everything
		{"Critical Smack", "15% chance a click does triple damage.", 6},
		{"Rotten Banana", "Hit gorillas take 1 damage every 3s.", 9},
		{"Extra Time", "+5 seconds on each level's timer.", 9},
		{"Time Thief", "Each defeat adds 0.5 seconds.", 9},
		{"Second Chance", "+2 HP right now.", 9},
		{"All or Nothing", "Next level at 1 HP. Survive to get all 3 next pick.", 9},
	};
	return info[(int)upgrade];
}

float Upgrades::HitAreaScale() const { return 1.0f + 0.15f * Count(Upgrade::FatFinger); }
float Upgrades::SpeedScale() const { return std::pow(0.9f, (float)Count(Upgrade::Tranquilizer)); }
float Upgrades::FakeRateScale() const { return 1.0f / (1.0f + 0.5f * Count(Upgrade::PokerFace)); }

float Upgrades::SplashRadius() const
{
	const int n = Count(Upgrade::SplashClick);
	return n == 0 ? 0.0f : 0.5f + 0.25f * (n - 1);
}

int Upgrades::ChainPercent() const { return 20 * Count(Upgrade::ChainLightning); }
int Upgrades::CritPercent() const { return 15 * Count(Upgrade::CriticalSmack); }
int Upgrades::ClickDamage() const { return 1 + Count(Upgrade::HeavyHands); }
float Upgrades::FreezeSeconds() const { return 1.5f * Count(Upgrade::FreezeFrame); }

float Upgrades::HunterInterval() const
{
	const int n = Count(Upgrade::HiredHunter);
	return n == 0 ? 0.0f : 8.0f / n;
}

int Upgrades::HeadStartCount() const { return Count(Upgrade::HeadStart); }
int Upgrades::WreckDamage() const { return Count(Upgrade::WreckingBall); }

float Upgrades::PoisonInterval() const
{
	const int n = Count(Upgrade::RottenBanana);
	return n == 0 ? 0.0f : 3.0f / n;
}

float Upgrades::ExtraSeconds() const { return 5.0f * Count(Upgrade::ExtraTime); }
float Upgrades::SecondsPerDefeat() const { return 0.5f * Count(Upgrade::TimeThief); }

std::vector<Upgrade> RollUpgradeOffers(const Upgrades &owned, int count, bool allowAllOrNothing)
{
	std::vector<Upgrade> pool;
	for (int i = 0; i < kUpgradeCount; i++)
	{
		const Upgrade u = (Upgrade)i;
		if (u == Upgrade::AllOrNothing && !allowAllOrNothing) continue;
		if (owned.Count(u) < GetUpgradeInfo(u).maxStacks) pool.push_back(u);
	}

	std::vector<Upgrade> offers;
	while ((int)offers.size() < count && !pool.empty())
	{
		const int pick = GetRandomValue(0, (int)pool.size() - 1);
		offers.push_back(pool[pick]);
		pool.erase(pool.begin() + pick);
	}
	return offers;
}
