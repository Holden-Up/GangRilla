#include "enemy.h"

#include <algorithm>
#include <cmath>

static const float kPi = 3.14159265f;

// Enemy height as a share of the window height (75% of the original single gorilla's 20%).
static const float kHeightShare = 0.2f * 0.75f;

// Longer frames are split up so fast enemies can't pass through each other.
static const float kMaxStep = 0.02f;

// How many times per step overlaps are resolved; more than once so crowds untangle.
static const int kCollisionPasses = 4;

static float Rnd(float lo, float hi) { return lo + (hi - lo) * (GetRandomValue(0, 10000) / 10000.0f); }

Vector2 EnemySize(int screenHeight, float aspect)
{
	const float height = kHeightShare * screenHeight;
	return {height * aspect, height};
}

Rectangle EnemyRect(const Enemy &e, Vector2 size, int w, int h)
{
	// Map 0..1 onto the range the top-left corner may take.
	const Vector2 own = SizeOf(e, size);
	return {e.x * (w - own.x), e.y * (h - own.y), own.x, own.y};
}

static void Randomise(Enemy &e)
{
	e.x = Rnd(0.0f, 1.0f);
	e.y = Rnd(0.0f, 1.0f);
	e.heading = Rnd(0.0f, 2.0f * kPi);
	e.speedTimer = Rnd(0.3f, 1.5f);
	e.moveTime = Rnd(0.0f, 10.0f); // so a group doesn't weave in unison
	e.feintTimer = Rnd(0.8f, 2.0f);
}

// Total area `e` shares with the others.
static float OverlapArea(const Enemy &e, const std::vector<Enemy> &others, Vector2 size, int w, int h)
{
	const Rectangle a = EnemyRect(e, size, w, h);
	float total = 0.0f;
	for (const Enemy &other : others)
	{
		const Rectangle b = EnemyRect(other, size, w, h);
		const float ox = std::min(a.x + a.width, b.x + b.width) - std::max(a.x, b.x);
		const float oy = std::min(a.y + a.height, b.y + b.height) - std::max(a.y, b.y);
		if (ox > 0.0f && oy > 0.0f) total += ox * oy;
	}
	return total;
}

void AddEnemy(std::vector<Enemy> &enemies, Enemy enemy, Vector2 size, int w, int h)
{
	// Take the first free spot; if the screen is too crowded, the least crowded one tried.
	Randomise(enemy);
	Enemy best = enemy;
	float bestArea = OverlapArea(best, enemies, size, w, h);
	for (int attempt = 0; attempt < 200 && bestArea > 0.0f; attempt++)
	{
		Randomise(enemy);
		const float area = OverlapArea(enemy, enemies, size, w, h);
		if (area < bestArea)
		{
			best = enemy;
			bestArea = area;
		}
	}
	enemies.push_back(best);
}

// Reflect the heading (and the fake's target, so it isn't dragged back).
static void MirrorX(Enemy &e)
{
	e.heading = kPi - e.heading;
	e.fakeHeading = kPi - e.fakeHeading;
}

static void MirrorY(Enemy &e)
{
	e.heading = -e.heading;
	e.fakeHeading = -e.fakeHeading;
}

static void MoveEnemy(Enemy &e, float dt, MoveMods mods)
{
	e.moveTime += dt;

	// Random speed changes at random intervals: sometimes a crawl, mostly quick, sometimes a dash.
	e.speedTimer -= dt;
	if (e.speedTimer <= 0.0f)
	{
		e.speedTimer = Rnd(0.25f, 2.5f);
		e.targetSpeed = (GetRandomValue(0, 2) == 0) ? Rnd(0.04f, 0.18f) : Rnd(0.45f, 1.2f);
	}
	e.speed += (e.targetSpeed - e.speed) * std::min(1.0f, dt * 5.0f);

	float eff = e.speed; // speed actually used this frame (the fake overrides it)

	switch (e.feintStage)
	{
		case 0: // normal: weave using a couple of out-of-phase sine waves
			e.heading += (std::sin(e.moveTime * 3.1f) * 1.6f + std::sin(e.moveTime * 7.3f + 1.0f) * 0.9f) * dt;
			e.feintTimer -= dt * mods.fakeRateScale;
			if (e.feintTimer <= 0.0f)
			{
				e.feintStage = 1;
				e.stageTimer = Rnd(0.15f, 0.3f);
				e.feintSide = (GetRandomValue(0, 1) == 0) ? 1.0f : -1.0f;
				e.fakeHeading = e.heading + e.feintSide * Rnd(0.7f, 1.4f);
			}
			break;
		case 1: // lunge hard toward the fake direction
			e.heading += (e.fakeHeading - e.heading) * std::min(1.0f, dt * 20.0f);
			eff = 1.0f;
			if ((e.stageTimer -= dt) <= 0.0f) { e.feintStage = 2; e.stageTimer = Rnd(0.05f, 0.14f); }
			break;
		case 2: // plant the foot: nearly stop
			eff = 0.02f;
			if ((e.stageTimer -= dt) <= 0.0f)
			{
				e.feintStage = 3;
				e.stageTimer = Rnd(0.25f, 0.45f);
				e.heading = e.fakeHeading + kPi - e.feintSide * Rnd(0.3f, 0.9f); // snap the other way
			}
			break;
		case 3: // burst away
			eff = 1.3f;
			if ((e.stageTimer -= dt) <= 0.0f) { e.feintStage = 0; e.feintTimer = Rnd(0.8f, 3.0f); }
			break;
	}

	eff *= mods.speedScale * e.speedBoost;
	e.x += std::cos(e.heading) * eff * dt;
	e.y += std::sin(e.heading) * eff * dt;

	// Bounce off the edges.
	if (e.x < 0.0f) { e.x = -e.x; MirrorX(e); }
	if (e.x > 1.0f) { e.x = 2.0f - e.x; MirrorX(e); }
	if (e.y < 0.0f) { e.y = -e.y; MirrorY(e); }
	if (e.y > 1.0f) { e.y = 2.0f - e.y; MirrorY(e); }
	e.x = std::min(1.0f, std::max(0.0f, e.x));
	e.y = std::min(1.0f, std::max(0.0f, e.y));
	e.heading = std::fmod(e.heading, 2.0f * kPi);
}

// Moves a 0..1 position by some pixels, stopping at the window edge. Returns the pixels moved.
static float Shift(float &pos, float pixels, float room)
{
	const float before = pos;
	pos = std::min(1.0f, std::max(0.0f, pos + pixels / room));
	return (pos - before) * room;
}

// Pushes two positions apart along one axis. `dir` is +1 if b is on the far side of a, else -1.
// If one of them is against a wall, the other takes the rest of the push.
static void Separate(float &a, float &b, float dir, float overlap, float roomA, float roomB)
{
	float remaining = overlap;
	remaining -= std::fabs(Shift(a, -dir * overlap / 2.0f, roomA));
	remaining -= std::fabs(Shift(b, dir * remaining, roomB));
	if (remaining > 0.0f) Shift(a, -dir * remaining, roomA);
}

// If two enemies overlap, push them apart along the shallowest axis and turn them away.
static void Collide(Enemy &a, Enemy &b, Vector2 size, int w, int h)
{
	const Vector2 sa = SizeOf(a, size), sb = SizeOf(b, size);
	const float roomAx = w - sa.x, roomAy = h - sa.y, roomBx = w - sb.x, roomBy = h - sb.y;
	if (roomAx <= 0.0f || roomAy <= 0.0f || roomBx <= 0.0f || roomBy <= 0.0f) return;

	// Distance between centres.
	const float dx = (b.x * roomBx + sb.x / 2) - (a.x * roomAx + sa.x / 2);
	const float dy = (b.y * roomBy + sb.y / 2) - (a.y * roomAy + sa.y / 2);
	const float overlapX = (sa.x + sb.x) / 2 - std::fabs(dx);
	const float overlapY = (sa.y + sb.y) / 2 - std::fabs(dy);
	if (overlapX <= 0.0f || overlapY <= 0.0f) return;

	if (overlapX < overlapY) // side by side
	{
		const float dir = (dx >= 0.0f) ? 1.0f : -1.0f;
		Separate(a.x, b.x, dir, overlapX, roomAx, roomBx);
		if (std::cos(a.heading) * dir > 0.0f) MirrorX(a); // only turn one that is heading inward
		if (std::cos(b.heading) * dir < 0.0f) MirrorX(b);
	}
	else // one above the other
	{
		const float dir = (dy >= 0.0f) ? 1.0f : -1.0f;
		Separate(a.y, b.y, dir, overlapY, roomAy, roomBy);
		if (std::sin(a.heading) * dir > 0.0f) MirrorY(a);
		if (std::sin(b.heading) * dir < 0.0f) MirrorY(b);
	}
}

void UpdateEnemies(std::vector<Enemy> &enemies, float dt, Vector2 size, int w, int h, MoveMods mods)
{
	if (dt <= 0.0f) return;
	const int steps = (int)std::ceil(dt / kMaxStep);
	const float step = dt / steps;

	for (int s = 0; s < steps; s++)
	{
		for (Enemy &e : enemies) MoveEnemy(e, step, mods);

		for (int pass = 0; pass < kCollisionPasses; pass++)
		{
			for (size_t i = 0; i < enemies.size(); i++)
			{
				for (size_t j = i + 1; j < enemies.size(); j++) Collide(enemies[i], enemies[j], size, w, h);
			}
		}
	}
}
