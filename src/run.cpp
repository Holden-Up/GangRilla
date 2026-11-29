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

static float Rnd(float lo, float hi) { return lo + (hi - lo) * (GetRandomValue(0, 10000) / 10000.0f); }

static bool Real(const Enemy &e) { return e.kind != EnemyKind::Decoy; }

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
	riskNextLevel = takeAllOffers = false;
	hpBeforeRisk = 0;
	tauntTimer = 0.0f;
	upgrades = Upgrades{};
	challenges = Challenges{};
	enemies.clear();
	flyers.clear();
	splats.clear();
	effects.clear();
}

float Run::LevelSeconds() const
{
	return (BaseSecondsForLevel(level) + upgrades.ExtraSeconds()) * challenges.TimerScale();
}

void Run::StartLevel(int number)
{
	level = number;

	takeAllOffers = false;
	if (riskNextLevel)
	{
		riskNextLevel = false;
		hpBeforeRisk = hp;
		hp = kAllOrNothingHp;
	}

	challenges.thisLevel = {};
	enemies.clear();
	flyers.clear();
	splats.clear();
	effects.clear();

	const int normal = EnemiesForLevel(level) + challenges.ExtraGorillas();
	const int bosses = IsBossLevel(level) ? 1 : 0;
	levelTotal = normal + challenges.SilverbackCount() + challenges.JokerCount() + bosses;

	// Biggest first, while there is still room for them.
	if (bosses) Spawn(EnemyKind::Boss);
	for (int i = 0; i < challenges.SilverbackCount(); i++) Spawn(EnemyKind::Silverback);
	for (int i = 0; i < challenges.JokerCount(); i++) Spawn(EnemyKind::Joker);
	// Head Start removes some normal ones, but there is always at least one left.
	const int count = std::max(1, normal - upgrades.HeadStartCount());
	for (int i = 0; i < count; i++) Spawn(EnemyKind::Normal);
	for (int i = 0; i < challenges.DecoyCount(); i++) Spawn(EnemyKind::Decoy);

	timeLeft = LevelSeconds();
	levelClock = 0.0f;
	freezeTimer = 0.0f;
	hunterTimer = upgrades.HunterInterval();
}

void Run::ApplySize(Enemy &e) const
{
	float scale = challenges.SizeScale() * e.drift;
	if (e.kind == EnemyKind::Boss) scale *= kBossScale;
	if (e.kind == EnemyKind::Silverback) scale *= kSilverbackScale;
	e.height = scale;
	e.width = IsBossLevel(level) ? scale * kSlenderWidth : scale;
}

void Run::Spawn(EnemyKind kind)
{
	Enemy e;
	e.kind = kind;
	e.id = nextId++;

	int health = EnemyHpForLevel(level);
	if (kind == EnemyKind::Silverback) health *= kSilverbackHpFactor;
	if (kind == EnemyKind::Boss) health = kBossHp;
	e.hp = e.maxHp = health + challenges.ExtraHits();

	const float range = challenges.SizeRange();
	if (range > 0.0f)
	{
		e.drift = e.driftTarget = Rnd(1.0f - range, 1.0f + range);
		e.driftTimer = Rnd(1.5f, 3.5f);
	}
	ApplySize(e);
	AddEnemy(enemies, e, size, width, height);
}

void Run::Take(Upgrade upgrade)
{
	upgrades.stacks[(int)upgrade]++;
	if (upgrade == Upgrade::SecondChance)
	{
		hp += kSecondChanceHp;
		maxHp += kSecondChanceHp;
	}
	if (upgrade == Upgrade::AllOrNothing) riskNextLevel = true;
}

void Run::Take(Challenge challenge) { challenges.picked[(int)challenge]++; }

void Run::Activate(Challenge challenge)
{
	challenges.thisLevel[(int)challenge]++;

	// Most challenges are read as the level runs; these change what is already there.
	switch (challenge)
	{
		case Challenge::ThickHide:
			for (Enemy &e : enemies)
			{
				e.hp++;
				e.maxHp++;
			}
			break;
		case Challenge::Reinforcements:
			for (int i = 0; i < kReinforcementsPerStack; i++) Spawn(EnemyKind::Normal);
			levelTotal += kReinforcementsPerStack;
			break;
		case Challenge::Decoys:
			for (int i = 0; i < kDecoysPerStack; i++) Spawn(EnemyKind::Decoy);
			break;
		case Challenge::Silverback:
			Spawn(EnemyKind::Silverback);
			levelTotal++;
			break;
		case Challenge::Joker:
			Spawn(EnemyKind::Joker);
			levelTotal++;
			break;
		case Challenge::ShortFuse:
			timeLeft *= 0.85f;
			break;
		case Challenge::SizeRoulette:
			for (Enemy &e : enemies) e.driftTimer = 0.0f;
			break;
		default: break;
	}
	for (Enemy &e : enemies) ApplySize(e);
}

// A random challenge for the rest of the level, preferring ones not yet in force.
void Run::TriggerJoker(Vector2 at)
{
	std::vector<Challenge> fresh, stackable;
	for (int i = 0; i < kChallengeCount; i++)
	{
		const Challenge c = (Challenge)i;
		if (c == Challenge::Joker) continue;
		if (challenges.Count(c) == 0) fresh.push_back(c);
		else if (challenges.Count(c) < GetChallengeInfo(c).maxStacks) stackable.push_back(c);
	}
	const std::vector<Challenge> &pool = fresh.empty() ? stackable : fresh;
	if (pool.empty()) return;

	const Challenge pick = pool[GetRandomValue(0, (int)pool.size() - 1)];
	Activate(pick);
	AddText(std::string("Joker: ") + GetChallengeInfo(pick).name + "!", at, Color{210, 130, 255, 255});
}

int Run::Remaining() const { return (int)std::count_if(enemies.begin(), enemies.end(), Real); }

RunState Run::State() const
{
	if (hp <= 0) return RunState::Dead;
	if (Remaining() == 0) return RunState::LevelCleared;
	return RunState::Playing;
}

bool Run::Hidden() const
{
	const float hidden = challenges.HiddenSeconds();
	return hidden > 0.0f && std::fmod(levelClock, kCamouflagePeriod) >= kCamouflagePeriod - hidden;
}

const Enemy *Run::Boss() const
{
	for (const Enemy &e : enemies)
	{
		if (e.kind == EnemyKind::Boss) return &e;
	}
	return nullptr;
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

	// Fat Finger: otherwise the closest real one whose enlarged area contains the point.
	const float grow = std::sqrt(upgrades.HitAreaScale()); // area scale -> side scale
	if (grow <= 1.0f) return -1;

	int best = -1;
	float bestDistance = 0.0f;
	for (int i = 0; i < (int)enemies.size(); i++)
	{
		if (!Real(enemies[i])) continue; // the upgrade never catches a decoy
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

void Run::MissPenalty(Vector2 at)
{
	const int cost = kMissDamage + challenges.ExtraMissDamage();
	misses++;
	Hurt(cost);
	AddText("-" + std::to_string(cost) + " HP", at, Color{255, 90, 90, 255});
}

bool Run::Click(Vector2 point)
{
	if (State() != RunState::Playing) return false;

	clicks++;
	const int index = FindTarget(point);
	if (index < 0)
	{
		MissPenalty(point);
		return false;
	}
	if (!Real(enemies[index]))
	{
		enemies.erase(enemies.begin() + index);
		MissPenalty(point);
		AddText("DECOY!", {point.x, point.y + 30}, Color{255, 90, 90, 255});
		return false;
	}

	// Decide everyone who gets hit before anyone is removed.
	const int targetId = enemies[index].id;
	const bool joker = enemies[index].kind == EnemyKind::Joker;
	const Vector2 targetCentre = CentreOf(enemies[index]);

	if (Chance(challenges.DodgePercent()))
	{
		AddText("DODGED!", point, SKYBLUE);
		if (joker) TriggerJoker(point);
		return true;
	}

	int damage = upgrades.ClickDamage();
	if (Chance(upgrades.CritPercent()))
	{
		damage *= kCritMultiplier;
		AddText("CRIT!", point, GOLD);
	}

	std::vector<int> splashed;
	const float radius = upgrades.SplashRadius() * size.y;
	if (radius > 0.0f)
	{
		for (const Enemy &e : enemies)
		{
			if (Real(e) && e.id != targetId && DistanceToRect(point, RectOf(e)) <= radius) splashed.push_back(e.id);
		}
		AddEffect(Effect::Type::Splash, point, point, radius, 0.25f);
	}

	int chainId = 0;
	if (Chance(upgrades.ChainPercent()))
	{
		float nearest = 0.0f;
		for (const Enemy &e : enemies)
		{
			if (!Real(e) || e.id == targetId) continue;
			const float d = Distance(targetCentre, CentreOf(e));
			if (chainId == 0 || d < nearest)
			{
				chainId = e.id;
				nearest = d;
			}
		}
		if (chainId != 0) AddEffect(Effect::Type::Lightning, targetCentre, CentreOf(enemies[IndexOf(chainId)]), 0, 0.25f);
	}

	Damage(targetId, damage, false, point);
	for (int id : splashed) Damage(id, damage, false, point);
	if (chainId != 0) Damage(chainId, damage, false, targetCentre);

	// Not if that click finished the level.
	if (joker && State() == RunState::Playing) TriggerJoker(point);
	return true;
}

// Does nothing if that enemy is already gone.
void Run::Damage(int id, int amount, bool fromPoison, Vector2 pushedFrom)
{
	const int index = IndexOf(id);
	if (index < 0) return;

	Enemy &e = enemies[index];
	e.hp -= amount;
	e.healTimer = 0.0f;
	e.rageTimer = kEnragedSeconds;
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
	const Vector2 centre = CentreOf(dead);
	const Rectangle r = RectOf(dead);
	enemies.erase(enemies.begin() + index);

	totalDefeated++;
	timeLeft += upgrades.SecondsPerDefeat();
	if (totalDefeated % 10 == 0) // every 10th defeat
	{
		tauntTimer = kTauntSeconds;
		tauntSpot = dead;
		freezeTimer = std::max(freezeTimer, upgrades.FreezeSeconds());
	}

	if (challenges.MudSizeScale() > 0.0f)
	{
		splats.push_back({centre, size.y * 0.8f * challenges.MudSizeScale(), kMudSeconds});
	}

	if (upgrades.WreckDamage() > 0 && Remaining() > 0)
	{
		// Flung away from whatever hit it.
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
		flyers.push_back({{r.x, r.y}, {dx / length * speed, dy / length * speed}, {r.width, r.height}});
	}

	// Survived the All or Nothing level: HP comes back and the next pick is "take all".
	if (Remaining() == 0 && hpBeforeRisk > 0)
	{
		hp = hpBeforeRisk;
		hpBeforeRisk = 0;
		takeAllOffers = true;
	}
}

void Run::Hurt(int amount) { hp = std::max(0, hp - amount); }

void Run::AddText(const std::string &text, Vector2 at, Color color)
{
	effects.push_back({Effect::Type::Text, at, at, 0, 0.9f, 0.9f, text, color});
}

void Run::AddEffect(Effect::Type type, Vector2 from, Vector2 to, float radius, float seconds)
{
	effects.push_back({type, from, to, radius, seconds, seconds, "", WHITE});
}

void Run::UpdateHunter(float dt)
{
	const float interval = upgrades.HunterInterval();
	if (interval <= 0.0f) return;

	hunterTimer -= dt;
	if (hunterTimer > 0.0f) return;
	hunterTimer += interval;

	std::vector<int> prey;
	for (const Enemy &e : enemies)
	{
		if (Real(e)) prey.push_back(e.id);
	}
	if (prey.empty()) return;

	const int id = prey[GetRandomValue(0, (int)prey.size() - 1)];
	const Vector2 at = CentreOf(enemies[IndexOf(id)]);
	AddEffect(Effect::Type::Hunter, at, at, 0, 0.5f);
	Damage(id, 1, false, at);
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
			const Rectangle r = {f.position.x, f.position.y, f.size.x, f.size.y};

			if (r.x + r.width < 0 || r.y + r.height < 0 || r.x > width || r.y > height) done = true;

			for (const Enemy &e : enemies)
			{
				if (done || !Real(e) || !CheckCollisionRecs(r, RectOf(e))) continue;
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

// Healing, size changes and speed boosts.
void Run::UpdateTraits(float dt)
{
	const float healDelay = challenges.HealDelay();
	const float range = challenges.SizeRange();
	const bool lastFew = Remaining() <= kLastStandSize;

	for (Enemy &e : enemies)
	{
		if (healDelay > 0.0f && Real(e) && e.hp < e.maxHp)
		{
			e.healTimer += dt;
			if (e.healTimer >= healDelay)
			{
				e.hp++;
				e.healTimer = 0.0f;
			}
		}

		if (range > 0.0f)
		{
			e.driftTimer -= dt;
			if (e.driftTimer <= 0.0f)
			{
				e.driftTarget = Rnd(1.0f - range, 1.0f + range);
				e.driftTimer = Rnd(1.5f, 3.5f);
			}
			e.drift += (e.driftTarget - e.drift) * std::min(1.0f, dt * 3.0f);
		}

		e.speedBoost = 1.0f;
		if (e.rageTimer > 0.0f)
		{
			e.speedBoost *= challenges.EnragedBoost();
			e.rageTimer -= dt;
		}
		if (lastFew && Real(e)) e.speedBoost *= challenges.LastStandBoost();

		ApplySize(e);
	}
}

void Run::Update(float dt)
{
	if (State() != RunState::Playing) return;

	timePlayed += dt;
	levelClock += dt;
	freezeTimer = std::max(0.0f, freezeTimer - dt);
	for (Splat &s : splats) s.timeLeft -= dt;
	splats.erase(std::remove_if(splats.begin(), splats.end(), [](const Splat &s) { return s.timeLeft <= 0.0f; }), splats.end());

	UpdateHunter(dt);
	UpdatePoison(dt);
	UpdateFlyers(dt);
	if (State() != RunState::Playing) return; // the last one fell: the clock no longer matters

	timeLeft -= dt;
	if (timeLeft <= 0.0f)
	{
		Hurt(kTimeoutDamage);
		timeLeft = LevelSeconds();
		AddText("TIME UP  -" + std::to_string(kTimeoutDamage) + " HP", {width / 2.0f, height / 2.0f}, Color{255, 90, 90, 255});
	}

	UpdateTraits(dt);
	if (!Frozen())
	{
		const MoveMods mods = {upgrades.SpeedScale() * challenges.SpeedScale(),
		                       upgrades.FakeRateScale() * challenges.FakeRateScale()};
		UpdateEnemies(enemies, dt, size, width, height, mods);
	}
}

void Run::UpdateEffects(float dt)
{
	tauntTimer = std::max(0.0f, tauntTimer - dt);
	for (Effect &e : effects) e.timeLeft -= dt;
	effects.erase(std::remove_if(effects.begin(), effects.end(), [](const Effect &e) { return e.timeLeft <= 0.0f; }), effects.end());
}
