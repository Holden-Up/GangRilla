#include "run.h"

#include <algorithm>
#include <cmath>

static const float kMaxFlyerStep = 0.02f;
static const float kFlyerSpeed = 1.5f; // window heights per second

static bool Contains(Rectangle r, Vector2 p)
{
	return p.x >= r.x && p.x < r.x + r.width && p.y >= r.y && p.y < r.y + r.height;
}

static float Distance(Vector2 a, Vector2 b) { return std::hypot(a.x - b.x, a.y - b.y); }

// Distance from a point to the nearest part of a rectangle (0 inside it).
static float DistanceToRect(Vector2 p, Rectangle r)
{
	const Vector2 nearest = {std::max(r.x, std::min(p.x, r.x + r.width)), std::max(r.y, std::min(p.y, r.y + r.height))};
	return Distance(p, nearest);
}

static bool Chance(int percent) { return GetRandomValue(1, 100) <= percent; }

void Run::SetField(int screenWidth, int screenHeight, Vector2 enemySize)
{
	width = screenWidth;
	height = screenHeight;
	size = enemySize;
}

void Run::Reset()
{
	level = 1;
	hp = maxHp = kStartHp;
	totalDefeated = 0;
	clicks = misses = 0;
	timePlayed = 0.0f;
	tauntTimer = 0.0f;
	upgrades = Upgrades{};
	enemies.clear();
	flyers.clear();
	effects.clear();
}

float Run::LevelSeconds() const { return BaseSecondsForLevel(level) + upgrades.ExtraSeconds(); }

void Run::StartLevel(int number)
{
	level = number;

	// Head Start removes some, but there is always at least one left to beat.
	const int total = EnemiesForLevel(level);
	const int count = std::max(1, total - upgrades.HeadStartCount());
	enemies = SpawnEnemies(count, size, width, height);
	for (Enemy &e : enemies)
	{
		e.id = nextId++;
		e.hp = e.maxHp = EnemyHpForLevel(level);
	}

	timeLeft = LevelSeconds();
	freezeTimer = 0.0f;
	hunterTimer = upgrades.HunterInterval();
	flyers.clear();
	effects.clear();
}

void Run::Take(Upgrade upgrade)
{
	upgrades.stacks[(int)upgrade]++;
	if (upgrade == Upgrade::SecondChance)
	{
		hp += kSecondChanceHp;
		maxHp += kSecondChanceHp;
	}
}

RunState Run::State() const
{
	if (hp <= 0) return RunState::Dead;
	if (enemies.empty()) return RunState::LevelCleared;
	return RunState::Playing;
}

Vector2 Run::CentreOf(const Enemy &enemy) const
{
	const Rectangle r = RectOf(enemy);
	return {r.x + r.width / 2, r.y + r.height / 2};
}

int Run::IndexOf(int id) const
{
	for (size_t i = 0; i < enemies.size(); i++)
	{
		if (enemies[i].id == id) return (int)i;
	}
	return -1;
}

int Run::FindTarget(Vector2 point) const
{
	// Directly on an image: later enemies are drawn on top, so test them first.
	for (int i = (int)enemies.size() - 1; i >= 0; i--)
	{
		if (Contains(RectOf(enemies[i]), point)) return i;
	}

	// Fat Finger: otherwise the closest one whose enlarged area contains the point.
	const float grow = std::sqrt(upgrades.HitAreaScale()); // area scale -> side scale
	if (grow <= 1.0f) return -1;

	int best = -1;
	float bestDistance = 0.0f;
	for (int i = 0; i < (int)enemies.size(); i++)
	{
		const Rectangle r = RectOf(enemies[i]);
		const float extraX = r.width * (grow - 1) / 2, extraY = r.height * (grow - 1) / 2;
		if (!Contains({r.x - extraX, r.y - extraY, r.width + 2 * extraX, r.height + 2 * extraY}, point)) continue;
		const float d = DistanceToRect(point, r);
		if (best < 0 || d < bestDistance)
		{
			best = i;
			bestDistance = d;
		}
	}
	return best;
}

bool Run::Click(Vector2 point)
{
	if (State() != RunState::Playing) return false;

	clicks++;
	const int index = FindTarget(point);
	if (index < 0)
	{
		misses++;
		Hurt(kMissDamage);
		AddText("-1 HP", point);
		return false;
	}

	int damage = upgrades.ClickDamage();
	if (Chance(upgrades.CritPercent()))
	{
		damage *= kCritMultiplier;
		AddText("CRIT!", point);
	}

	// Decide everyone who gets hit before anyone is removed.
	const int targetId = enemies[index].id;
	const Vector2 targetCentre = CentreOf(enemies[index]);

	std::vector<int> splashed;
	const float radius = upgrades.SplashRadius() * size.y;
	if (radius > 0.0f)
	{
		for (const Enemy &e : enemies)
		{
			if (e.id != targetId && DistanceToRect(point, RectOf(e)) <= radius) splashed.push_back(e.id);
		}
		effects.push_back({Effect::Type::Splash, point, point, nullptr, radius, 0.25f, 0.25f});
	}

	int chainId = 0;
	if (Chance(upgrades.ChainPercent()))
	{
		float nearest = 0.0f;
		for (const Enemy &e : enemies)
		{
			if (e.id == targetId) continue;
			const float d = Distance(targetCentre, CentreOf(e));
			if (chainId == 0 || d < nearest)
			{
				chainId = e.id;
				nearest = d;
			}
		}
		if (chainId != 0)
		{
			effects.push_back({Effect::Type::Lightning, targetCentre, CentreOf(enemies[IndexOf(chainId)]), nullptr, 0, 0.25f, 0.25f});
		}
	}

	Damage(targetId, damage, false, point);
	for (int id : splashed) Damage(id, damage, false, point);
	if (chainId != 0) Damage(chainId, damage, false, targetCentre);
	return true;
}

// Does nothing if that enemy is already gone.
void Run::Damage(int id, int amount, bool fromPoison, Vector2 pushedFrom)
{
	const int index = IndexOf(id);
	if (index < 0) return;

	Enemy &e = enemies[index];
	e.hp -= amount;
	if (!fromPoison && !e.poisoned && upgrades.PoisonInterval() > 0.0f)
	{
		e.poisoned = true;
		e.poisonTimer = upgrades.PoisonInterval();
	}
	if (e.hp <= 0) Defeat(index, pushedFrom);
}

void Run::Defeat(int index, Vector2 pushedFrom)
{
	const Enemy dead = enemies[index];
	enemies.erase(enemies.begin() + index);

	totalDefeated++;
	timeLeft += upgrades.SecondsPerDefeat();
	if (totalDefeated % 10 == 0) // every 10th defeat
	{
		tauntTimer = kTauntSeconds;
		tauntSpot = dead;
		freezeTimer = std::max(freezeTimer, upgrades.FreezeSeconds());
	}

	if (upgrades.WreckDamage() > 0 && !enemies.empty())
	{
		// Flung away from whatever hit it.
		const Vector2 centre = CentreOf(dead);
		float dx = centre.x - pushedFrom.x, dy = centre.y - pushedFrom.y;
		float length = std::hypot(dx, dy);
		if (length < 1.0f)
		{
			const float angle = GetRandomValue(0, 359) * DEG2RAD;
			dx = std::cos(angle);
			dy = std::sin(angle);
			length = 1.0f;
		}
		const float speed = kFlyerSpeed * height;
		const Rectangle r = RectOf(dead);
		flyers.push_back({{r.x, r.y}, {dx / length * speed, dy / length * speed}});
	}
}

void Run::Hurt(int amount) { hp = std::max(0, hp - amount); }

void Run::AddText(const char *text, Vector2 at)
{
	effects.push_back({Effect::Type::Text, at, at, text, 0, 0.7f, 0.7f});
}

void Run::UpdateHunter(float dt)
{
	const float interval = upgrades.HunterInterval();
	if (interval <= 0.0f || enemies.empty()) return;

	hunterTimer -= dt;
	if (hunterTimer > 0.0f) return;
	hunterTimer += interval;

	const Enemy &prey = enemies[GetRandomValue(0, (int)enemies.size() - 1)];
	const Vector2 at = CentreOf(prey);
	effects.push_back({Effect::Type::Hunter, at, at, nullptr, 0, 0.5f, 0.5f});
	Damage(prey.id, 1, false, at);
}

void Run::UpdatePoison(float dt)
{
	const float interval = upgrades.PoisonInterval();
	if (interval <= 0.0f) return;

	std::vector<int> due;
	for (Enemy &e : enemies)
	{
		if (!e.poisoned) continue;
		e.poisonTimer -= dt;
		if (e.poisonTimer <= 0.0f)
		{
			e.poisonTimer += interval;
			due.push_back(e.id);
		}
	}
	for (int id : due)
	{
		const int index = IndexOf(id);
		if (index >= 0) Damage(id, 1, true, CentreOf(enemies[index]));
	}
}

void Run::UpdateFlyers(float dt)
{
	const int steps = std::max(1, (int)std::ceil(dt / kMaxFlyerStep));
	const float step = dt / steps;

	// A hit can launch another flyer; it is appended and starts moving right away.
	for (size_t i = 0; i < flyers.size();)
	{
		bool done = false;
		for (int s = 0; s < steps && !done; s++)
		{
			Flyer &f = flyers[i];
			f.position.x += f.velocity.x * step;
			f.position.y += f.velocity.y * step;
			f.spin += 900.0f * step;
			const Rectangle r = {f.position.x, f.position.y, size.x, size.y};

			if (r.x + r.width < 0 || r.y + r.height < 0 || r.x > width || r.y > height) done = true;

			for (const Enemy &e : enemies)
			{
				if (done || !CheckCollisionRecs(r, RectOf(e))) continue;
				done = true;
				const Vector2 centre = {r.x + r.width / 2, r.y + r.height / 2};
				Damage(e.id, upgrades.WreckDamage(), false, centre); // may grow `flyers`
				break;
			}
		}
		if (done) flyers.erase(flyers.begin() + i);
		else i++;
	}
}

void Run::Update(float dt)
{
	if (State() != RunState::Playing) return;

	timePlayed += dt;
	freezeTimer = std::max(0.0f, freezeTimer - dt);
	UpdateHunter(dt);
	UpdatePoison(dt);
	UpdateFlyers(dt);
	if (State() != RunState::Playing) return; // the last one fell: the clock no longer matters

	timeLeft -= dt;
	if (timeLeft <= 0.0f)
	{
		Hurt(kTimeoutDamage);
		timeLeft = LevelSeconds();
		AddText("TIME UP  -3 HP", {width / 2.0f, height / 2.0f});
	}

	if (!Frozen())
	{
		UpdateEnemies(enemies, dt, size, width, height, {upgrades.SpeedScale(), upgrades.FakeRateScale()});
	}
}

void Run::UpdateEffects(float dt)
{
	tauntTimer = std::max(0.0f, tauntTimer - dt);
	for (Effect &e : effects) e.timeLeft -= dt;
	effects.erase(std::remove_if(effects.begin(), effects.end(), [](const Effect &e) { return e.timeLeft <= 0.0f; }), effects.end());
}
