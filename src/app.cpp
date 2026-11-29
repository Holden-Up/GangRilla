#include "app.h"

#include "keys.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>

// ---------------------------------------------------------------------------------------
// Layout
// ---------------------------------------------------------------------------------------

MenuLayout GetMenuLayout(int w, int h)
{
	const float s = ui::Scale(h);
	MenuLayout l;
	l.titleFontSize = (int)(96 * s);
	l.buttonFontSize = (int)(32 * s);

	const float bw = 320 * s, bh = 64 * s, gap = 20 * s;
	const float blockH = 3 * bh + 2 * gap;
	const float top = (h - blockH) / 2.0f; // buttons are centred vertically...
	const float x = 80 * s;                // ...on the left side, clear of the border

	l.play = {x, top, bw, bh};
	l.options = {x, top + bh + gap, bw, bh};
	l.exit = {x, top + 2 * (bh + gap), bw, bh};
	l.title = {0, h * 0.12f, (float)w, 80 * s};
	return l;
}

OptionsLayout GetOptionsLayout(int w, int h)
{
	const float s = ui::Scale(h);
	OptionsLayout l;
	l.headingFontSize = (int)(40 * s);
	l.fontSize = (int)(28 * s);

	const float pw = 600 * s, ph = 570 * s, pad = 30 * s, rowH = 52 * s;
	l.panel = {(w - pw) / 2.0f, (h - ph) / 2.0f, pw, ph};
	const float x = l.panel.x, y = l.panel.y;

	l.heading = {x, y + 20 * s, pw, 50 * s};

	auto row = [&](int i) { return y + (90 + 62 * i) * s; };

	// "Label   [<] value [>]" rows.
	const float arrow = rowH, valueW = 180 * s, g = 10 * s;
	const float right = x + pw - pad;
	auto picker = [&](float top, Rectangle &label, Rectangle &prev, Rectangle &value, Rectangle &next) {
		next = {right - arrow, top, arrow, rowH};
		value = {next.x - g - valueW, top, valueW, rowH};
		prev = {value.x - g - arrow, top, arrow, rowH};
		label = {x + pad, top, prev.x - (x + pad), rowH};
	};
	picker(row(0), l.resolutionLabel, l.resolutionPrev, l.resolutionValue, l.resolutionNext);
	l.fullscreen = {x + pad, row(1), pw - 2 * pad, rowH};
	l.mute = {x + pad, row(2), pw - 2 * pad, rowH};
	l.showFps = {x + pad, row(3), pw - 2 * pad, rowH};
	picker(row(4), l.fpsLabel, l.fpsPrev, l.fpsValue, l.fpsNext);

	const float half = (pw - 2 * pad - g) / 2;
	l.keybinds = {x + pad, y + 406 * s, half, rowH};
	l.cursor = {x + pad + half + g, y + 406 * s, half, rowH};

	const float bw = 220 * s;
	l.back = {x + (pw - bw) / 2, y + ph - 24 * s - rowH, bw, rowH};
	return l;
}

KeybindsLayout GetKeybindsLayout(int w, int h)
{
	const float s = ui::Scale(h);
	KeybindsLayout l;
	l.headingFontSize = (int)(40 * s);
	l.fontSize = (int)(28 * s);

	const float pw = 600 * s, ph = 560 * s, pad = 30 * s, rowH = 52 * s;
	l.panel = {(w - pw) / 2.0f, (h - ph) / 2.0f, pw, ph};
	const float x = l.panel.x, y = l.panel.y;

	l.heading = {x, y + 20 * s, pw, 50 * s};

	const float keyW = 220 * s;
	for (int i = 0; i < kActionCount; i++)
	{
		const float row = y + (90 + 66 * i) * s;
		l.keys[i] = {x + pw - pad - keyW, row, keyW, rowH};
		l.labels[i] = {x + pad, row, l.keys[i].x - (x + pad), rowH};
	}
	l.hint = {x, y + 354 * s, pw, 30 * s};

	const float resetW = 300 * s, bw = 220 * s;
	l.reset = {x + (pw - resetW) / 2, y + 394 * s, resetW, rowH};
	l.back = {x + (pw - bw) / 2, y + ph - 24 * s - rowH, bw, rowH};
	return l;
}

CursorLayout GetCursorLayout(int w, int h)
{
	const float s = ui::Scale(h);
	CursorLayout l;
	l.headingFontSize = (int)(40 * s);
	l.fontSize = (int)(26 * s);

	const float pw = 640 * s, ph = 590 * s, pad = 30 * s, rowH = 52 * s, g = 10 * s;
	l.panel = {(w - pw) / 2.0f, (h - ph) / 2.0f, pw, ph};
	const float x = l.panel.x, y = l.panel.y, inner = pw - 2 * pad;

	l.heading = {x, y + 20 * s, pw, 50 * s};

	const float styleW = (inner - (kCursorStyleCount - 1) * g) / kCursorStyleCount;
	for (int i = 0; i < kCursorStyleCount; i++) l.styles[i] = {x + pad + i * (styleW + g), y + 90 * s, styleW, rowH};

	const float sizeRow = y + 160 * s, valueW = 140 * s;
	l.sizeNext = {x + pw - pad - rowH, sizeRow, rowH, rowH};
	l.sizeValue = {l.sizeNext.x - g - valueW, sizeRow, valueW, rowH};
	l.sizePrev = {l.sizeValue.x - g - rowH, sizeRow, rowH, rowH};
	l.sizeLabel = {x + pad, sizeRow, l.sizePrev.x - (x + pad), rowH};

	l.colorLabel = {x + pad, y + 224 * s, inner, 30 * s};
	const int count = (int)CursorColors().size();
	const float swatch = (inner - (count - 1) * g) / count;
	for (int i = 0; i < count; i++) l.colors.push_back({x + pad + i * (swatch + g), y + 260 * s, swatch, swatch});

	l.preview = {x + pad, y + 330 * s, inner, 130 * s};
	l.hint = {x, y + 470 * s, pw, 26 * s};

	const float bw = 220 * s;
	l.back = {x + (pw - bw) / 2, y + ph - 24 * s - rowH, bw, rowH};
	return l;
}

HudLayout GetHudLayout(int w, int h)
{
	const float s = ui::Scale(h);
	HudLayout l;
	l.fontSize = (int)(15 * s);

	const float margin = 20 * s, boxH = 28 * s, barH = 18 * s, timerW = 100 * s;
	l.hpBar = {margin, h - margin - barH, 130 * s, barH};
	l.timer = {(w - timerW) / 2.0f, h - margin - boxH, timerW, boxH};
	l.level = {l.timer.x + timerW + 5 * s, l.timer.y, 110 * s, boxH};
	return l;
}

LevelCompleteLayout GetLevelCompleteLayout(int w, int h)
{
	const float s = ui::Scale(h);
	LevelCompleteLayout l;
	l.headingFontSize = (int)(48 * s);
	l.fontSize = (int)(26 * s);

	l.heading = {0, h * 0.10f, (float)w, 56 * s};
	l.prompt = {0, l.heading.y + 70 * s, (float)w, 32 * s};

	const float cw = 270 * s, ch = 320 * s, gap = 30 * s;
	const float rowW = kUpgradeChoices * cw + (kUpgradeChoices - 1) * gap;
	for (int i = 0; i < kUpgradeChoices; i++)
	{
		l.cards[i] = {(w - rowW) / 2.0f + i * (cw + gap), h * 0.38f, cw, ch};
	}
	return l;
}

EndLayout GetEndLayout(int w, int h)
{
	const float s = ui::Scale(h);
	EndLayout l;
	l.headingFontSize = (int)(72 * s);
	l.fontSize = (int)(28 * s);

	l.heading = {0, 24 * s, (float)w, 80 * s};
	l.summary = {0, 114 * s, (float)w, 32 * s};
	l.stats = {0, 154 * s, (float)w, 32 * s};

	const float panelW = 900 * s;
	l.buffs = {(w - panelW) / 2.0f, 202 * s, panelW, 392 * s};

	const float bw = 320 * s, bh = 64 * s, gap = 30 * s;
	l.playAgain = {w / 2.0f - gap / 2 - bw, 620 * s, bw, bh};
	l.menu = {w / 2.0f + gap / 2, 620 * s, bw, bh};
	return l;
}

// ---------------------------------------------------------------------------------------
// App
// ---------------------------------------------------------------------------------------

static const float kInputDelay = 0.6f;
static const int kTitleFontLoadSize = 192; // large, then scaled down smoothly

// Loads an image as a smoothly scaling texture.
static bool LoadSmoothTexture(const char *path, Texture2D &out)
{
	out = LoadTexture(path);
	if (!IsTextureReady(out))
	{
		TraceLog(LOG_WARNING, "Could not load %s", path);
		return false;
	}
	GenTextureMipmaps(&out);
	SetTextureFilter(out, TEXTURE_FILTER_TRILINEAR);
	return true;
}

static bool EndsWith(const std::string &text, const std::string &ending)
{
	return text.size() >= ending.size() && text.compare(text.size() - ending.size(), ending.size(), ending) == 0;
}

// Draws text with a dark drop shadow so it stays readable over a photo.
static void DrawShadowedText(const char *text, float x, float y, int fontSize, Color color)
{
	const int offset = std::max(1, fontSize / 12);
	DrawText(text, (int)x + offset, (int)y + offset, fontSize, Color{0, 0, 0, color.a});
	DrawText(text, (int)x, (int)y, fontSize, color);
}

// Minutes and seconds, e.g. "2:05.3".
static std::string FormatTime(float seconds)
{
	const int tenths = (int)(seconds * 10.0f);
	char text[32];
	std::snprintf(text, sizeof text, "%d:%02d.%d", tenths / 600, (tenths / 10) % 60, tenths % 10);
	return text;
}

// A short synthesized blip, so the mute option has something audible to mute.
static bool MakeClickSound(Sound &out)
{
	static std::vector<short> samples;
	const unsigned rate = 44100;
	const int count = (int)(rate * 0.08);
	samples.resize(count);
	for (int i = 0; i < count; i++)
	{
		float t = (float)i / rate;
		float fade = 1.0f - (float)i / count;
		samples[i] = (short)(std::sin(2.0f * 3.14159265f * 660.0f * t) * fade * 9000.0f);
	}

	Wave wave = {};
	wave.frameCount = count;
	wave.sampleRate = rate;
	wave.sampleSize = 16;
	wave.channels = 1;
	wave.data = samples.data();

	out = LoadSoundFromWave(wave); // copies the data, so `samples` stays ours
	return IsSoundReady(out);
}

App::App(const Settings &initial, const std::string &path) : settingsPath(path)
{
	int monitor = GetCurrentMonitor();
	available = ResolutionsFittingMonitor(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
	if (available.empty()) available = AllResolutions(); // monitor size unknown: don't offer nothing

	settings = SanitizeSettings(initial, available);

	if (IsAudioDeviceReady()) hasClickSound = MakeClickSound(clickSound);
	ApplyAudio();
	ApplyFrameLimit();
	ApplyCursor();
	SetRandomSeed((unsigned)GetTime() * 7919u + (unsigned)std::time(nullptr)); // different path every run

	Image img = LoadImage(RESOURCES_PATH "gorilla.jpg");
	if (IsImageReady(img))
	{
		gorilla = LoadTextureFromImage(img);
		hasGorilla = IsTextureReady(gorilla);
		UnloadImage(img);
	}
	else TraceLog(LOG_WARNING, "Could not load gorilla.jpg");

	LoadBackgrounds();
	LoadTitleFont();

	// The window was created at the saved size; this fixes it up if it wasn't valid and enters
	// fullscreen if requested.
	if (settings.fullscreen || GetScreenWidth() != settings.resolution.width || GetScreenHeight() != settings.resolution.height)
	{
		ApplyDisplay();
	}
}

App::~App()
{
	if (hasClickSound) UnloadSound(clickSound);
	if (hasGorilla) UnloadTexture(gorilla);
	if (hasMenuBackground) UnloadTexture(menuBackground);
	for (Texture2D &texture : levelBackgrounds) UnloadTexture(texture);
	if (hasTitleFont) UnloadFont(titleFont);
}

void App::LoadBackgrounds()
{
	FilePathList files = LoadDirectoryFiles(RESOURCES_PATH "bg");
	for (unsigned int i = 0; i < files.count; i++)
	{
		const std::string name = TextToLower(GetFileName(files.paths[i]));
		if (!EndsWith(name, "-bg.jpg") && !EndsWith(name, "-bg.jpeg") && !EndsWith(name, "-bg.png")) continue;

		Texture2D texture{};
		if (!LoadSmoothTexture(files.paths[i], texture)) continue;

		if (name.rfind("menu-bg.", 0) == 0 && !hasMenuBackground)
		{
			menuBackground = texture;
			hasMenuBackground = true;
		}
		else levelBackgrounds.push_back(texture);
	}
	UnloadDirectoryFiles(files);
}

void App::LoadTitleFont()
{
	const char *windows = std::getenv("WINDIR");
	const std::string winFonts = std::string(windows ? windows : "C:\\Windows") + "\\Fonts\\";

	// First one found wins.
	const std::string candidates[] = {
		winFonts + "segoescb.ttf",                                        // Windows: Segoe Script Bold
		winFonts + "segoesc.ttf",                                         // Windows: Segoe Script
		"/System/Library/Fonts/Supplemental/Brush Script.ttf",            // macOS
		"/usr/share/fonts/truetype/dejavu/DejaVuSerif-BoldItalic.ttf",    // many Linux systems
	};
	for (const std::string &path : candidates)
	{
		if (!FileExists(path.c_str())) continue;
		Font font = LoadFontEx(path.c_str(), kTitleFontLoadSize, nullptr, 0);
		if (!IsFontReady(font) || font.texture.id == GetFontDefault().texture.id) continue; // failed to load

		titleFont = font;
		hasTitleFont = true;
		GenTextureMipmaps(&titleFont.texture);
		SetTextureFilter(titleFont.texture, TEXTURE_FILTER_TRILINEAR);
		return;
	}
	TraceLog(LOG_WARNING, "No title font found; using the built-in one");
}

// A random level background, different from the one just shown when there is a choice.
void App::PickLevelBackground()
{
	const int count = (int)levelBackgrounds.size();
	if (count == 0) return;
	if (levelBackground < 0 || count == 1)
	{
		levelBackground = GetRandomValue(0, count - 1);
		return;
	}
	const int pick = GetRandomValue(0, count - 2);
	levelBackground = (pick >= levelBackground) ? pick + 1 : pick;
}

void App::ApplyDisplay()
{
	display.Request(settings.resolution.width, settings.resolution.height, settings.fullscreen);
}

void App::ApplyAudio()
{
	if (IsAudioDeviceReady()) SetMasterVolume(settings.muted ? 0.0f : 1.0f);
}

void App::ApplyFrameLimit()
{
	SetTargetFPS(settings.fpsLimit); // 0 = unlimited
}

void App::ApplyCursor()
{
	if (settings.cursorStyle == CursorStyle::Normal) ShowCursor();
	else HideCursor(); // the game draws its own
}

void App::SaveNow()
{
	if (!SaveSettings(settings, settingsPath)) TraceLog(LOG_WARNING, "Could not save settings to %s", settingsPath.c_str());
}

void App::PlayClick()
{
	if (hasClickSound) PlaySound(clickSound);
}

void App::StartRun()
{
	run.Reset();
	StartLevel(1);
}

void App::StartLevel(int number)
{
	const int w = GetScreenWidth(), h = GetScreenHeight();
	run.SetField(w, h, GorillaSize(h));
	run.StartLevel(number);
	PickLevelBackground();
	paused = false;
	confirmRestart = false;
	screen = Screen::Playing;
}

// Moves on once the level has been won or lost.
void App::CheckLevelOver()
{
	switch (run.State())
	{
		case RunState::Playing: return;
		case RunState::Dead: screen = Screen::GameOver; break;
		case RunState::LevelCleared:
			if (run.Level() >= kLevelCount) screen = Screen::Victory;
			else
			{
				offers = RollUpgradeOffers(run.Owned(), kUpgradeChoices);
				screen = Screen::LevelComplete;
			}
			break;
	}
	inputDelay = kInputDelay;
}

void App::CycleResolution(int direction)
{
	auto it = std::find(available.begin(), available.end(), settings.resolution);
	int index = (it == available.end()) ? 0 : (int)(it - available.begin());
	int n = (int)available.size();
	index = ((index + direction) % n + n) % n;
	settings.resolution = available[index];
	ApplyDisplay();
	SaveNow();
}

void App::Update(const Input &raw, float dt)
{
	display.Update();

	// The click key works like the left mouse button (unless it is being chosen as a new binding).
	Input input = raw;
	const bool choosingKey = screen == Screen::Keybinds && rebinding >= 0;
	if (!choosingKey && input.Pressed(settings.Key(Action::Click))) input.clicked = true;

	dt = std::max(0.0f, std::min(dt, 0.1f)); // a long hitch must not teleport the gorillas
	showingUpgrades = (screen == Screen::Playing || screen == Screen::LevelComplete) && !confirmRestart &&
	                  input.Down(settings.Key(Action::ShowUpgrades));
	const bool levelWaiting = screen == Screen::Playing && (paused || showingUpgrades || confirmRestart);
	if (!levelWaiting) run.UpdateEffects(dt);
	inputDelay = std::max(0.0f, inputDelay - dt);

	switch (screen)
	{
		case Screen::Menu: UpdateMenu(input); break;
		case Screen::Options: UpdateOptions(input); break;
		case Screen::Keybinds: UpdateKeybinds(input); break;
		case Screen::Cursor: UpdateCursor(input); break;
		case Screen::Playing: UpdatePlaying(input, dt); break;
		case Screen::LevelComplete: UpdateLevelComplete(input); break;
		case Screen::Victory:
		case Screen::GameOver: UpdateEnd(input); break;
	}
}

void App::UpdateMenu(const Input &input)
{
	if (!input.clicked) return;
	MenuLayout l = GetMenuLayout(GetScreenWidth(), GetScreenHeight());

	if (ui::Hit(l.play, input.mouse))
	{
		PlayClick();
		StartRun();
	}
	else if (ui::Hit(l.options, input.mouse))
	{
		PlayClick();
		screen = Screen::Options;
	}
	else if (ui::Hit(l.exit, input.mouse))
	{
		quit = true; // main loop ends, window closes, process exits
	}
}

void App::UpdateOptions(const Input &input)
{
	OptionsLayout l = GetOptionsLayout(GetScreenWidth(), GetScreenHeight());

	if (input.escape)
	{
		screen = Screen::Menu;
		return;
	}
	if (!input.clicked) return;

	if (ui::Hit(l.back, input.mouse))
	{
		PlayClick();
		screen = Screen::Menu;
	}
	else if (ui::Hit(l.resolutionPrev, input.mouse))
	{
		PlayClick();
		CycleResolution(-1);
	}
	else if (ui::Hit(l.resolutionNext, input.mouse))
	{
		PlayClick();
		CycleResolution(+1);
	}
	else if (ui::Hit(l.fullscreen, input.mouse))
	{
		PlayClick();
		settings.fullscreen = !settings.fullscreen;
		ApplyDisplay();
		SaveNow();
	}
	else if (ui::Hit(l.mute, input.mouse))
	{
		settings.muted = !settings.muted;
		ApplyAudio();
		SaveNow();
		PlayClick(); // plays only when un-muted (volume is 0 while muted)
	}
	else if (ui::Hit(l.showFps, input.mouse))
	{
		PlayClick();
		settings.showFps = !settings.showFps;
		SaveNow();
	}
	else if (ui::Hit(l.fpsPrev, input.mouse) || ui::Hit(l.fpsNext, input.mouse))
	{
		PlayClick();
		settings.fpsLimit = StepValue(FpsLimits(), settings.fpsLimit, ui::Hit(l.fpsNext, input.mouse) ? 1 : -1);
		ApplyFrameLimit();
		SaveNow();
	}
	else if (ui::Hit(l.cursor, input.mouse))
	{
		PlayClick();
		screen = Screen::Cursor;
	}
	else if (ui::Hit(l.keybinds, input.mouse))
	{
		PlayClick();
		rebinding = -1;
		screen = Screen::Keybinds;
	}
}

void App::UpdateKeybinds(const Input &input)
{
	if (input.escape)
	{
		if (rebinding >= 0) rebinding = -1; // cancel
		else screen = Screen::Options;
		return;
	}

	if (rebinding >= 0)
	{
		for (int key : input.pressed)
		{
			if (!IsBindableKey(key)) continue;
			BindKey(settings, (Action)rebinding, key);
			rebinding = -1;
			PlayClick();
			SaveNow();
			return;
		}
	}
	if (!input.clicked) return;
	rebinding = -1; // a click cancels the wait, then does its usual job

	KeybindsLayout l = GetKeybindsLayout(GetScreenWidth(), GetScreenHeight());
	for (int i = 0; i < kActionCount; i++)
	{
		if (!ui::Hit(l.keys[i], input.mouse)) continue;
		PlayClick();
		rebinding = i;
		return;
	}
	if (ui::Hit(l.reset, input.mouse))
	{
		PlayClick();
		settings.keys = kDefaultKeys;
		SaveNow();
	}
	else if (ui::Hit(l.back, input.mouse))
	{
		PlayClick();
		screen = Screen::Options;
	}
}

void App::UpdateCursor(const Input &input)
{
	if (input.escape)
	{
		screen = Screen::Options;
		return;
	}
	if (!input.clicked) return;

	const CursorLayout l = GetCursorLayout(GetScreenWidth(), GetScreenHeight());
	if (ui::Hit(l.back, input.mouse))
	{
		PlayClick();
		screen = Screen::Options;
		return;
	}
	for (int i = 0; i < kCursorStyleCount; i++)
	{
		if (!ui::Hit(l.styles[i], input.mouse)) continue;
		PlayClick();
		settings.cursorStyle = (CursorStyle)i;
		ApplyCursor();
		SaveNow();
		return;
	}

	if (settings.cursorStyle == CursorStyle::Normal) return; // size and colour don't apply to it

	if (ui::Hit(l.sizePrev, input.mouse) || ui::Hit(l.sizeNext, input.mouse))
	{
		PlayClick();
		settings.cursorSize = StepValue(CursorSizes(), settings.cursorSize, ui::Hit(l.sizeNext, input.mouse) ? 1 : -1);
		SaveNow();
		return;
	}
	for (size_t i = 0; i < l.colors.size(); i++)
	{
		if (!ui::Hit(l.colors[i], input.mouse)) continue;
		PlayClick();
		settings.cursorColor = (int)i;
		SaveNow();
		return;
	}
}

bool App::UpdateRestartPrompt(const Input &input)
{
	const bool restartKey = input.Pressed(settings.Key(Action::Restart));
	if (!confirmRestart)
	{
		if (restartKey) confirmRestart = true;
		return restartKey;
	}

	if (restartKey)
	{
		PlayClick();
		StartRun();
	}
	else if (input.Pressed(KEY_SPACE) || input.escape) confirmRestart = false;
	return true; // nothing else happens while the prompt is open
}

void App::UpdatePlaying(const Input &input, float dt)
{
	if (UpdateRestartPrompt(input)) return;
	if (input.escape)
	{
		screen = Screen::Menu;
		return;
	}

	if (input.Pressed(settings.Key(Action::Pause))) paused = !paused;
	if (paused || showingUpgrades) return; // nothing moves, and clicks cost nothing

	const int w = GetScreenWidth(), h = GetScreenHeight();
	run.SetField(w, h, GorillaSize(h));

	if (input.clicked && run.Click(input.mouse)) PlayClick();
	run.Update(dt); // does nothing if that click ended the level
	CheckLevelOver();
}

void App::UpdateLevelComplete(const Input &input)
{
	if (UpdateRestartPrompt(input)) return;
	if (input.escape)
	{
		screen = Screen::Menu;
		return;
	}
	if (!input.clicked || inputDelay > 0.0f || showingUpgrades) return;

	LevelCompleteLayout l = GetLevelCompleteLayout(GetScreenWidth(), GetScreenHeight());
	for (size_t i = 0; i < offers.size(); i++)
	{
		if (!ui::Hit(l.cards[i], input.mouse)) continue;
		PlayClick();
		run.Take(offers[i]);
		StartLevel(run.Level() + 1);
		break;
	}
}

void App::UpdateEnd(const Input &input)
{
	if (input.escape)
	{
		screen = Screen::Menu;
		return;
	}
	if (inputDelay > 0.0f) return;

	// The run is already over, so R restarts without asking.
	if (input.Pressed(settings.Key(Action::Restart)))
	{
		PlayClick();
		StartRun();
		return;
	}
	if (!input.clicked) return;

	EndLayout l = GetEndLayout(GetScreenWidth(), GetScreenHeight());
	if (ui::Hit(l.playAgain, input.mouse))
	{
		PlayClick();
		StartRun();
	}
	else if (ui::Hit(l.menu, input.mouse))
	{
		PlayClick();
		screen = Screen::Menu;
	}
}

// ---------------------------------------------------------------------------------------
// Drawing
// ---------------------------------------------------------------------------------------

void App::Draw(Vector2 mouse) const
{
	ClearBackground(Color{20, 24, 32, 255}); // seen only if an image is missing
	DrawBackground();

	switch (screen)
	{
		case Screen::Menu: DrawMenu(mouse); break;
		case Screen::Options:
			DrawMenu({-1, -1}); // menu stays visible (no hover) behind the prompt
			DrawOptions(mouse);
			break;
		case Screen::Keybinds:
			DrawMenu({-1, -1});
			DrawKeybinds(mouse);
			break;
		case Screen::Cursor:
			DrawMenu({-1, -1});
			DrawCursorSettings(mouse);
			break;
		case Screen::Playing:
			DrawPlaying();
			if (confirmRestart) DrawRestartPrompt();
			else if (showingUpgrades) DrawUpgradeList();
			else if (paused) DrawPause();
			break;
		case Screen::LevelComplete:
			DrawLevelComplete(mouse);
			if (confirmRestart) DrawRestartPrompt();
			else if (showingUpgrades) DrawUpgradeList();
			break;
		case Screen::Victory:
		case Screen::GameOver: DrawEnd(mouse); break;
	}

	if (settings.showFps) DrawFps();

	// A drawn cursor goes on top of everything.
	const Rectangle window = {0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()};
	if (settings.cursorStyle != CursorStyle::Normal && ui::Hit(window, mouse)) DrawCursorShape(settings.cursorStyle, mouse);
}

void App::DrawBackground() const
{
	const Texture2D *texture = nullptr;
	const bool inMenu = screen == Screen::Menu || screen == Screen::Options || screen == Screen::Keybinds ||
	                    screen == Screen::Cursor;
	if (inMenu)
	{
		if (hasMenuBackground) texture = &menuBackground;
	}
	else if (levelBackground >= 0) texture = &levelBackgrounds[levelBackground];
	if (!texture) return;

	// Fill the window without stretching: crop whatever doesn't fit, equally from both sides.
	const float w = (float)GetScreenWidth(), h = (float)GetScreenHeight();
	const float scale = std::max(w / texture->width, h / texture->height);
	const float cropW = w / scale, cropH = h / scale;
	const Rectangle source = {(texture->width - cropW) / 2, (texture->height - cropH) / 2, cropW, cropH};
	DrawTexturePro(*texture, source, {0, 0, w, h}, {0, 0}, 0.0f, WHITE);

	// Darkened behind the between-level and end screens so their text stands out.
	if (!inMenu && screen != Screen::Playing)
	{
		DrawRectangle(0, 0, (int)w, (int)h, Color{0, 0, 0, 165});
	}
}

void App::DrawMenu(Vector2 mouse) const
{
	const float s = ui::Scale(GetScreenHeight());
	MenuLayout l = GetMenuLayout(GetScreenWidth(), GetScreenHeight());
	const Font font = hasTitleFont ? titleFont : GetFontDefault();
	const float spacing = hasTitleFont ? 0.0f : l.titleFontSize / 10.0f;
	ui::DrawOutlinedText(font, GAME_TITLE, l.title, (float)l.titleFontSize, spacing, 5 * s, BLACK, WHITE);
	ui::DrawButton(l.play, "Play Game", ui::Hit(l.play, mouse), l.buttonFontSize);
	ui::DrawButton(l.options, "Options", ui::Hit(l.options, mouse), l.buttonFontSize);
	ui::DrawButton(l.exit, "Exit", ui::Hit(l.exit, mouse), l.buttonFontSize);
}

void App::DrawOptions(Vector2 mouse) const
{
	const int w = GetScreenWidth(), h = GetScreenHeight();
	OptionsLayout l = GetOptionsLayout(w, h);

	DrawRectangle(0, 0, w, h, Color{0, 0, 0, 160}); // dim the menu
	DrawRectangleRec(l.panel, Color{30, 36, 50, 255});
	DrawRectangleLinesEx(l.panel, 2, Color{120, 135, 170, 255});

	ui::DrawCenteredText("Options", l.heading, l.headingFontSize, RAYWHITE);

	DrawText("Resolution", (int)l.resolutionLabel.x, (int)(l.resolutionLabel.y + (l.resolutionLabel.height - l.fontSize) / 2), l.fontSize, RAYWHITE);
	ui::DrawButton(l.resolutionPrev, "<", ui::Hit(l.resolutionPrev, mouse), l.fontSize);
	ui::DrawButton(l.resolutionNext, ">", ui::Hit(l.resolutionNext, mouse), l.fontSize);
	char value[32];
	std::snprintf(value, sizeof value, "%d x %d", settings.resolution.width, settings.resolution.height);
	ui::DrawCenteredText(value, l.resolutionValue, l.fontSize, RAYWHITE);

	ui::DrawCheckbox(l.fullscreen, "Fullscreen", settings.fullscreen, ui::Hit(l.fullscreen, mouse), l.fontSize);
	ui::DrawCheckbox(l.mute, "Mute audio", settings.muted, ui::Hit(l.mute, mouse), l.fontSize);

	ui::DrawCheckbox(l.showFps, "Show FPS counter", settings.showFps, ui::Hit(l.showFps, mouse), l.fontSize);
	DrawText("FPS limit", (int)l.fpsLabel.x, (int)(l.fpsLabel.y + (l.fpsLabel.height - l.fontSize) / 2), l.fontSize, RAYWHITE);
	ui::DrawButton(l.fpsPrev, "<", ui::Hit(l.fpsPrev, mouse), l.fontSize);
	ui::DrawButton(l.fpsNext, ">", ui::Hit(l.fpsNext, mouse), l.fontSize);
	const std::string limit = settings.fpsLimit == 0 ? "Unlimited" : std::to_string(settings.fpsLimit);
	ui::DrawCenteredText(limit.c_str(), l.fpsValue, l.fontSize, RAYWHITE);

	ui::DrawButton(l.keybinds, "Keybinds", ui::Hit(l.keybinds, mouse), l.fontSize);
	ui::DrawButton(l.cursor, "Cursor", ui::Hit(l.cursor, mouse), l.fontSize);
	ui::DrawButton(l.back, "Back", ui::Hit(l.back, mouse), l.fontSize);
}

void App::DrawKeybinds(Vector2 mouse) const
{
	const int w = GetScreenWidth(), h = GetScreenHeight();
	const float s = ui::Scale(h);
	KeybindsLayout l = GetKeybindsLayout(w, h);

	DrawRectangle(0, 0, w, h, Color{0, 0, 0, 160});
	DrawRectangleRec(l.panel, Color{30, 36, 50, 255});
	DrawRectangleLinesEx(l.panel, 2, Color{120, 135, 170, 255});

	ui::DrawCenteredText("Keybinds", l.heading, l.headingFontSize, RAYWHITE);
	for (int i = 0; i < kActionCount; i++)
	{
		const Rectangle label = l.labels[i];
		DrawText(ActionName((Action)i), (int)label.x, (int)(label.y + (label.height - l.fontSize) / 2), l.fontSize, RAYWHITE);
		const bool waiting = rebinding == i;
		const std::string name = waiting ? "Press a key" : KeyName(settings.keys[i]);
		ui::DrawButton(l.keys[i], name.c_str(), waiting || ui::Hit(l.keys[i], mouse), l.fontSize);
	}
	ui::DrawCenteredText(rebinding >= 0 ? "ESC cancels" : "Click a key to change it", l.hint, (int)(22 * s),
	                     Color{200, 205, 215, 255});

	ui::DrawButton(l.reset, "Reset defaults", ui::Hit(l.reset, mouse), l.fontSize);
	ui::DrawButton(l.back, "Back", ui::Hit(l.back, mouse), l.fontSize);
}

void App::DrawCursorSettings(Vector2 mouse) const
{
	const int w = GetScreenWidth(), h = GetScreenHeight();
	const float s = ui::Scale(h);
	const CursorLayout l = GetCursorLayout(w, h);
	const Color border = {120, 135, 170, 255};
	const bool custom = settings.cursorStyle != CursorStyle::Normal;

	DrawRectangle(0, 0, w, h, Color{0, 0, 0, 160});
	DrawRectangleRec(l.panel, Color{30, 36, 50, 255});
	DrawRectangleLinesEx(l.panel, 2, border);
	ui::DrawCenteredText("Cursor", l.heading, l.headingFontSize, RAYWHITE);

	for (int i = 0; i < kCursorStyleCount; i++)
	{
		const bool selected = (int)settings.cursorStyle == i;
		ui::DrawButton(l.styles[i], CursorStyleName((CursorStyle)i), selected || ui::Hit(l.styles[i], mouse), l.fontSize);
		if (selected) DrawRectangleLinesEx(l.styles[i], std::max(2.0f, 3 * s), RAYWHITE);
	}

	DrawText("Size", (int)l.sizeLabel.x, (int)(l.sizeLabel.y + (l.sizeLabel.height - l.fontSize) / 2), l.fontSize, RAYWHITE);
	ui::DrawButton(l.sizePrev, "<", custom && ui::Hit(l.sizePrev, mouse), l.fontSize);
	ui::DrawButton(l.sizeNext, ">", custom && ui::Hit(l.sizeNext, mouse), l.fontSize);
	const std::string size = std::to_string(settings.cursorSize) + "%";
	ui::DrawCenteredText(size.c_str(), l.sizeValue, l.fontSize, RAYWHITE);

	const std::vector<CursorColor> &colors = CursorColors();
	const std::string colorText = std::string("Colour: ") + colors[settings.cursorColor].name;
	DrawText(colorText.c_str(), (int)l.colorLabel.x, (int)l.colorLabel.y, l.fontSize, RAYWHITE);
	for (size_t i = 0; i < l.colors.size(); i++)
	{
		DrawRectangleRec(l.colors[i], Color{colors[i].r, colors[i].g, colors[i].b, 255});
		const bool selected = settings.cursorColor == (int)i;
		DrawRectangleLinesEx(l.colors[i], selected ? std::max(3.0f, 4 * s) : 1.0f, selected ? RAYWHITE : border);
	}

	// Grey out what the normal cursor ignores.
	if (!custom)
	{
		const float bottom = l.colors[0].y + l.colors[0].height;
		DrawRectangleRec({l.sizeLabel.x - 4, l.sizeLabel.y - 4, l.preview.width + 8, bottom - l.sizeLabel.y + 8}, Color{30, 36, 50, 180});
	}

	DrawRectangleRec(l.preview, Color{70, 100, 70, 255});
	DrawRectangleLinesEx(l.preview, 2, border);
	if (custom)
	{
		DrawCursorShape(settings.cursorStyle, {l.preview.x + l.preview.width / 2, l.preview.y + l.preview.height / 2 - 12 * s});
		ui::DrawCenteredText("Preview", {l.preview.x, l.preview.y + l.preview.height - 24 * s, l.preview.width, 20 * s},
		                     (int)(16 * s), RAYWHITE);
	}
	else ui::DrawCenteredText("Your normal system cursor", l.preview, l.fontSize, RAYWHITE);

	ui::DrawCenteredText(custom ? "Changes are saved automatically" : "Pick Arrow, Crosshair or Dot to resize or recolour",
	                     l.hint, (int)(20 * s), Color{200, 205, 215, 255});
	ui::DrawButton(l.back, "Back", ui::Hit(l.back, mouse), l.fontSize);
}

// Draws one of the game's cursors with its point (tip or centre) at `at`.
void App::DrawCursorShape(CursorStyle style, Vector2 at) const
{
	const CursorColor &c = CursorColors()[settings.cursorColor];
	const Color fill = {c.r, c.g, c.b, 255};
	// A contrasting edge keeps it visible on any background.
	const Color edge = (c.r + c.g + c.b < 120) ? WHITE : BLACK;
	const float k = settings.cursorSize / 100.0f;

	switch (style)
	{
		case CursorStyle::Arrow:
		{
			const Vector2 shape[7] = {{0, 0}, {0, 17}, {4, 13}, {7, 20}, {10, 19}, {7, 12}, {12, 12}};
			Vector2 p[7];
			for (int i = 0; i < 7; i++) p[i] = {at.x + shape[i].x * 1.3f * k, at.y + shape[i].y * 1.3f * k};
			const int triangles[5][3] = {{0, 1, 2}, {0, 2, 5}, {0, 5, 6}, {2, 3, 4}, {2, 4, 5}};
			for (const auto &t : triangles) DrawTriangle(p[t[0]], p[t[1]], p[t[2]], fill);
			const float line = std::max(1.5f, 1.5f * k);
			for (int i = 0; i < 7; i++)
			{
				DrawLineEx(p[i], p[(i + 1) % 7], line, edge);
				DrawCircleV(p[i], line / 2, edge); // rounds off the joints
			}
			break;
		}
		case CursorStyle::Crosshair:
		{
			const float arm = 14 * k, gap = 4 * k, half = std::max(1.0f, 1.5f * k), rim = std::max(1.0f, k);
			const Rectangle bars[4] = {
				{at.x - arm, at.y - half, arm - gap, 2 * half}, {at.x + gap, at.y - half, arm - gap, 2 * half},
				{at.x - half, at.y - arm, 2 * half, arm - gap}, {at.x - half, at.y + gap, 2 * half, arm - gap},
			};
			for (const Rectangle &b : bars) DrawRectangleRec({b.x - rim, b.y - rim, b.width + 2 * rim, b.height + 2 * rim}, edge);
			for (const Rectangle &b : bars) DrawRectangleRec(b, fill);
			break;
		}
		case CursorStyle::Dot:
			DrawCircleV(at, 6 * k + std::max(1.0f, 1.5f * k), edge);
			DrawCircleV(at, 6 * k, fill);
			break;
		default: break; // Normal is drawn by the system
	}
}

void App::DrawRestartPrompt() const
{
	const int w = GetScreenWidth(), h = GetScreenHeight();
	const float s = ui::Scale(h);
	const int restart = settings.Key(Action::Restart);

	DrawRectangle(0, 0, w, h, Color{0, 0, 0, 200});
	ui::DrawCenteredText("Are you sure?", {0, h * 0.28f, (float)w, 70 * s}, (int)(60 * s), RAYWHITE);
	ui::DrawCenteredText("This restarts your run from level 1.", {0, h * 0.42f, (float)w, 30 * s}, (int)(24 * s),
	                     Color{200, 205, 215, 255});
	const std::string yes = "Press " + KeyName(restart) + " to continue";
	ui::DrawCenteredText(yes.c_str(), {0, h * 0.52f, (float)w, 40 * s}, (int)(32 * s), RAYWHITE);
	// If SPACE itself is the restart key, ESC is the way back.
	const char *no = restart == KEY_SPACE ? "Press ESC to go back" : "Press SPACE to go back";
	ui::DrawCenteredText(no, {0, h * 0.60f, (float)w, 40 * s}, (int)(32 * s), RAYWHITE);
}

void App::DrawFps() const
{
	const float s = ui::Scale(GetScreenHeight());
	const int fs = (int)(20 * s);
	char text[24];
	std::snprintf(text, sizeof text, "FPS %d", GetFPS());
	const int width = MeasureText(text, fs);
	const int x = GetScreenWidth() - width - 10;
	DrawRectangle(x - 6, 4, width + 12, fs + 8, Color{0, 0, 0, 160});
	DrawText(text, x, 8, fs, RAYWHITE);
}

void App::DrawPause() const
{
	const int w = GetScreenWidth(), h = GetScreenHeight();
	const float s = ui::Scale(h);

	DrawRectangle(0, 0, w, h, Color{0, 0, 0, 150});
	ui::DrawCenteredText("Paused", {0, h * 0.34f, (float)w, 80 * s}, (int)(72 * s), RAYWHITE);
	const std::string resume = "Press " + KeyName(settings.Key(Action::Pause)) + " to resume";
	ui::DrawCenteredText(resume.c_str(), {0, h * 0.50f, (float)w, 40 * s}, (int)(30 * s), RAYWHITE);
	const std::string other = KeyName(settings.Key(Action::Restart)) + " - restart     ESC - back to menu (ends the run)";
	ui::DrawCenteredText(other.c_str(), {0, h * 0.58f, (float)w, 30 * s}, (int)(22 * s), Color{200, 205, 215, 255});
}

void App::DrawUpgradeList() const
{
	const int w = GetScreenWidth(), h = GetScreenHeight();
	const float s = ui::Scale(h);

	int owned = 0;
	for (int n : run.Owned().stacks) owned += n > 0;

	const float rowH = 44 * s, pw = 900 * s;
	const float ph = 100 * s + std::max(owned, 1) * rowH;
	const Rectangle panel = {(w - pw) / 2.0f, (h - ph) / 2.0f, pw, ph};

	DrawRectangle(0, 0, w, h, Color{0, 0, 0, 150});
	DrawRectangleRec(panel, Color{30, 36, 50, 245});
	DrawRectangleLinesEx(panel, 2, Color{120, 135, 170, 255});
	ui::DrawCenteredText("Your upgrades", {panel.x, panel.y + 20 * s, pw, 40 * s}, (int)(36 * s), RAYWHITE);

	DrawUpgradeRows({panel.x, panel.y + 80 * s, pw, ph - 80 * s}, rowH);
}

// "Name xN   description" for every owned upgrade, from the top of the area.
void App::DrawUpgradeRows(Rectangle area, float rowH) const
{
	const float s = ui::Scale(GetScreenHeight());
	float y = area.y;
	bool any = false;
	char text[64];
	for (int i = 0; i < kUpgradeCount; i++)
	{
		const int n = run.Owned().stacks[i];
		if (n == 0) continue;
		const UpgradeInfo &info = GetUpgradeInfo((Upgrade)i);
		std::snprintf(text, sizeof text, "%s x%d", info.name, n);
		DrawText(text, (int)(area.x + 24 * s), (int)(y + (rowH - 24 * s) / 2), (int)(24 * s), GOLD);
		DrawText(info.description, (int)(area.x + 280 * s), (int)(y + (rowH - 18 * s) / 2), (int)(18 * s), RAYWHITE);
		y += rowH;
		any = true;
	}
	if (!any) ui::DrawCenteredText("None yet", {area.x, area.y, area.width, rowH}, (int)(24 * s), LIGHTGRAY);
}

Vector2 App::GorillaSize(int h) const
{
	const float aspect = hasGorilla ? (float)gorilla.width / gorilla.height : 1.0f;
	return EnemySize(h, aspect);
}

void App::DrawGorilla(Rectangle dst, float rotation, Color tint) const
{
	// Rotates about the centre.
	const Rectangle centred = {dst.x + dst.width / 2, dst.y + dst.height / 2, dst.width, dst.height};
	const Vector2 origin = {dst.width / 2, dst.height / 2};
	if (hasGorilla) DrawTexturePro(gorilla, {0, 0, (float)gorilla.width, (float)gorilla.height}, centred, origin, rotation, tint);
	else DrawRectanglePro(centred, origin, rotation, RED); // image missing: still playable
}

void App::DrawPlaying() const
{
	const float s = ui::Scale(GetScreenHeight());

	for (const Enemy &enemy : run.Enemies())
	{
		const Rectangle dst = run.RectOf(enemy);
		Color tint = WHITE;
		if (run.Frozen()) tint = Color{130, 180, 255, 255};
		else if (enemy.poisoned) tint = Color{150, 255, 120, 255};
		DrawGorilla(dst, 0.0f, tint);

		if (enemy.maxHp > 1) // one block per hit still needed
		{
			const float gap = 2 * s, barH = 7 * s;
			const float blockW = (dst.width - gap * (enemy.maxHp + 1)) / enemy.maxHp;
			DrawRectangleRec({dst.x, dst.y, dst.width, barH + 2 * gap}, Color{0, 0, 0, 170});
			for (int i = 0; i < enemy.hp; i++)
			{
				DrawRectangleRec({dst.x + gap + i * (blockW + gap), dst.y + gap, blockW, barH}, Color{230, 60, 60, 255});
			}
		}
	}

	for (const Flyer &flyer : run.Flyers())
	{
		const Vector2 size = run.EnemyPixelSize();
		DrawGorilla({flyer.position.x, flyer.position.y, size.x, size.y}, flyer.spin, Color{255, 255, 255, 170});
	}

	DrawEffects();
	DrawTaunt();
	DrawHud();
}

void App::DrawEffects() const
{
	const float s = ui::Scale(GetScreenHeight());

	for (const Effect &e : run.Effects())
	{
		const float left = e.timeLeft / e.duration; // 1 -> 0
		switch (e.type)
		{
			case Effect::Type::Text:
			{
				const int fs = (int)(30 * s);
				const int tw = MeasureText(e.text, fs);
				const float x = std::max(0.0f, std::min(e.from.x - tw / 2.0f, (float)(GetScreenWidth() - tw)));
				const float y = std::max(0.0f, e.from.y - fs - (1.0f - left) * 40 * s); // drifts upward
				const Color color = (e.text[0] == 'C') ? GOLD : Color{255, 90, 90, 255};
				DrawShadowedText(e.text, x, y, fs, Fade(color, std::min(1.0f, left * 2)));
				break;
			}
			case Effect::Type::Lightning:
			{
				const float dx = e.to.x - e.from.x, dy = e.to.y - e.from.y;
				const float length = std::max(1.0f, std::sqrt(dx * dx + dy * dy));
				Vector2 previous = e.from;
				const int pieces = 8;
				for (int i = 1; i <= pieces; i++)
				{
					const float along = (float)i / pieces;
					const float side = (i == pieces) ? 0.0f : ((i % 2) ? 14 * s : -14 * s);
					const Vector2 next = {e.from.x + dx * along - dy / length * side, e.from.y + dy * along + dx / length * side};
					DrawLineEx(previous, next, 4 * s, Fade(SKYBLUE, left));
					previous = next;
				}
				break;
			}
			case Effect::Type::Splash:
				DrawCircleLines((int)e.from.x, (int)e.from.y, e.radius, Fade(ORANGE, left));
				DrawCircleV(e.from, e.radius, Fade(ORANGE, 0.25f * left));
				break;
			case Effect::Type::Hunter:
			{
				const float r = (20 + 25 * left) * s;
				DrawCircleLines((int)e.from.x, (int)e.from.y, r, Fade(RED, left));
				DrawLineEx({e.from.x - r, e.from.y}, {e.from.x + r, e.from.y}, 2 * s, Fade(RED, left));
				DrawLineEx({e.from.x, e.from.y - r}, {e.from.x, e.from.y + r}, 2 * s, Fade(RED, left));
				break;
			}
		}
	}
}

void App::DrawHud() const
{
	const int w = GetScreenWidth(), h = GetScreenHeight();
	const float s = ui::Scale(h);
	const HudLayout l = GetHudLayout(w, h);
	const Color dim = {200, 205, 215, 255};
	const Color warning = {255, 90, 90, 255};
	const Color backing = {0, 0, 0, 160};
	char text[64];

	// Top-left: progress and the controls.
	DrawRectangle(0, 0, (int)(360 * s), (int)(126 * s), backing);
	const int target = EnemiesForLevel(run.Level());
	std::snprintf(text, sizeof text, "Defeated: %d / %d", target - (int)run.Enemies().size(), target);
	DrawText(text, 10, (int)(10 * s), (int)(28 * s), RAYWHITE);
	const std::string pauseHint = KeyName(settings.Key(Action::Pause)) + " - pause";
	const std::string upgradeHint = "Hold " + KeyName(settings.Key(Action::ShowUpgrades)) + " - upgrades";
	DrawText(pauseHint.c_str(), 10, (int)(46 * s), (int)(20 * s), dim);
	DrawText(upgradeHint.c_str(), 10, (int)(72 * s), (int)(20 * s), dim);
	const std::string restartHint = KeyName(settings.Key(Action::Restart)) + " - restart";
	DrawText(restartHint.c_str(), 10, (int)(98 * s), (int)(20 * s), dim);

	// Bottom-left: the red HP bar.
	const float share = std::max(0.0f, std::min(1.0f, (float)run.Hp() / run.MaxHp()));
	DrawRectangleRec(l.hpBar, Color{50, 12, 12, 220});
	DrawRectangleRec({l.hpBar.x, l.hpBar.y, l.hpBar.width * share, l.hpBar.height}, Color{215, 40, 40, 255});
	DrawRectangleLinesEx(l.hpBar, std::max(1.0f, 1.5f * s), RAYWHITE);
	std::snprintf(text, sizeof text, "HP  %d / %d", run.Hp(), run.MaxHp());
	const int hpFont = (int)(12 * s);
	DrawShadowedText(text, l.hpBar.x + (l.hpBar.width - MeasureText(text, hpFont)) / 2,
	                 l.hpBar.y + (l.hpBar.height - hpFont) / 2, hpFont, RAYWHITE);

	// Bottom-middle: the timer, with the level beside it.
	DrawRectangleRec(l.timer, backing);
	std::snprintf(text, sizeof text, "Time %.1f", run.TimeLeft());
	ui::DrawCenteredText(text, l.timer, l.fontSize, run.TimeLeft() <= 5.0f ? warning : RAYWHITE);
	DrawRectangleRec(l.level, backing);
	std::snprintf(text, sizeof text, "Level %d / %d", run.Level(), kLevelCount);
	ui::DrawCenteredText(text, l.level, l.fontSize, RAYWHITE);
}

void App::DrawTaunt() const
{
	const float timer = run.TauntTimer();
	if (timer <= 0.0f) return;

	const int w = GetScreenWidth(), h = GetScreenHeight();
	const float s = ui::Scale(h);
	const Rectangle spot = run.RectOf(run.TauntSpot());

	const char *msg = "fuck you";
	const int fs = (int)(36 * s);
	const int tw = MeasureText(msg, fs);
	float tx = spot.x + spot.width / 2 - tw / 2.0f;
	float ty = std::max(0.0f, spot.y - fs - 8 * s); // above where he was, but never off the top of the window
	tx = std::max(0.0f, std::min(tx, (float)(w - tw)));
	unsigned char a = (unsigned char)(255 * std::min(1.0f, timer / 0.3f)); // fade out at the end
	DrawShadowedText(msg, tx, ty, fs, Color{255, 255, 255, a});
}

void App::DrawLevelComplete(Vector2 mouse) const
{
	const float s = ui::Scale(GetScreenHeight());
	LevelCompleteLayout l = GetLevelCompleteLayout(GetScreenWidth(), GetScreenHeight());
	const Color dim = {200, 205, 215, 255};

	char text[64];
	std::snprintf(text, sizeof text, "Level %d cleared!", run.Level());
	ui::DrawCenteredText(text, l.heading, l.headingFontSize, RAYWHITE);
	std::snprintf(text, sizeof text, "Pick 1 of %d   -   HP: %d", (int)offers.size(), run.Hp());
	ui::DrawCenteredText(text, l.prompt, l.fontSize, dim);

	for (size_t i = 0; i < offers.size(); i++)
	{
		const Rectangle card = l.cards[i];
		const UpgradeInfo &info = GetUpgradeInfo(offers[i]);
		ui::DrawButton(card, "", inputDelay <= 0.0f && ui::Hit(card, mouse), l.fontSize);

		const float pad = 16 * s;
		ui::DrawCenteredText(info.name, {card.x, card.y + 30 * s, card.width, 30 * s}, (int)(28 * s), GOLD);
		ui::DrawWrappedText(info.description, {card.x + pad, card.y + 100 * s, card.width - 2 * pad, card.height - 160 * s},
		                    (int)(22 * s), RAYWHITE);

		const int have = run.Owned().Count(offers[i]);
		if (have > 0) std::snprintf(text, sizeof text, "Owned: %d", have);
		else std::snprintf(text, sizeof text, "New");
		ui::DrawCenteredText(text, {card.x, card.y + card.height - 50 * s, card.width, 24 * s}, (int)(20 * s), LIGHTGRAY);
	}

	const std::string hint = "Hold " + KeyName(settings.Key(Action::ShowUpgrades)) + " to see your upgrades     " +
	                         KeyName(settings.Key(Action::Restart)) + " - restart";
	const float below = l.cards[0].y + l.cards[0].height + 20 * s;
	ui::DrawCenteredText(hint.c_str(), {0, below, (float)GetScreenWidth(), 24 * s}, (int)(20 * s), dim);

	DrawTaunt();
}

void App::DrawEnd(Vector2 mouse) const
{
	const float s = ui::Scale(GetScreenHeight());
	const EndLayout l = GetEndLayout(GetScreenWidth(), GetScreenHeight());
	const bool won = screen == Screen::Victory;

	ui::DrawCenteredText(won ? "You Win!" : "You Lose", l.heading, l.headingFontSize,
	                     won ? GOLD : Color{255, 90, 90, 255});

	char text[128];
	if (won) std::snprintf(text, sizeof text, "All %d levels cleared - %d gorillas defeated", kLevelCount, run.TotalDefeated());
	else std::snprintf(text, sizeof text, "Reached level %d of %d - %d gorillas defeated", run.Level(), kLevelCount, run.TotalDefeated());
	ui::DrawCenteredText(text, l.summary, l.fontSize, RAYWHITE);
	std::snprintf(text, sizeof text, "Clicks used: %d (%d missed)     Time taken: %s", run.Clicks(), run.Misses(),
	              FormatTime(run.TimePlayed()).c_str());
	ui::DrawCenteredText(text, l.stats, l.fontSize, RAYWHITE);

	DrawRectangleRec(l.buffs, Color{30, 36, 50, 235});
	DrawRectangleLinesEx(l.buffs, 2, Color{120, 135, 170, 255});
	ui::DrawCenteredText("Your buffs", {l.buffs.x, l.buffs.y + 10 * s, l.buffs.width, 36 * s}, (int)(30 * s), RAYWHITE);
	// Room for one upgrade per level cleared.
	DrawUpgradeRows({l.buffs.x, l.buffs.y + 54 * s, l.buffs.width, l.buffs.height - 60 * s}, 36 * s);

	const bool ready = inputDelay <= 0.0f;
	const std::string restart = "Restart (" + KeyName(settings.Key(Action::Restart)) + ")";
	ui::DrawButton(l.playAgain, restart.c_str(), ready && ui::Hit(l.playAgain, mouse), l.fontSize);
	ui::DrawButton(l.menu, "Main Menu (ESC)", ready && ui::Hit(l.menu, mouse), l.fontSize);

	DrawTaunt();
}
