#include "app.h"

#include "best_time.h"
#include "facts.h"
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

MenuLayout GetMenuLayout(int w, int h, bool web)
{
	const float s = ui::Scale(h);
	MenuLayout l;
	l.titleFontSize = (int)(96 * s);
	l.buttonFontSize = (int)(32 * s);
	l.factFontSize = (int)(24 * s);

	const float bw = 320 * s, bh = 64 * s, gap = 20 * s;
	const float blockH = 3 * bh + 2 * gap;
	const float top = (h - blockH) / 2.0f; // buttons are centred vertically...
	const float x = 80 * s;                // ...on the left side, clear of the border

	l.play = {x, top, bw, bh};
	l.options = {x, top + bh + gap, bw, bh};
	l.exit = {x, top + 2 * (bh + gap), bw, bh};
	if (web) l.exit = {}; // a web page can't close itself
	l.title = {(w - 760 * s) / 2.0f, 28 * s, 760 * s, 150 * s};
	l.bestTime = {x, top - 50 * s, bw, 38 * s};
	return l;
}

OptionsLayout GetOptionsLayout(int w, int h, bool web)
{
	const float s = ui::Scale(h);
	OptionsLayout l;
	l.headingFontSize = (int)(40 * s);
	l.fontSize = (int)(28 * s);

	const float pw = 600 * s, ph = (web ? 400 : 570) * s, pad = 30 * s, rowH = 52 * s;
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
	float buttonsTop = y + 406 * s;
	if (web)
	{
		// The browser decides the size, fullscreen and frame rate.
		l.resolutionLabel = l.resolutionPrev = l.resolutionValue = l.resolutionNext = {};
		l.fullscreen = l.fpsLabel = l.fpsPrev = l.fpsValue = l.fpsNext = {};
		l.mute = {x + pad, row(0), pw - 2 * pad, rowH};
		l.showFps = {x + pad, row(1), pw - 2 * pad, rowH};
		buttonsTop = row(2) + 10 * s;
	}
	else
	{
		picker(row(0), l.resolutionLabel, l.resolutionPrev, l.resolutionValue, l.resolutionNext);
		l.fullscreen = {x + pad, row(1), pw - 2 * pad, rowH};
		l.mute = {x + pad, row(2), pw - 2 * pad, rowH};
		l.showFps = {x + pad, row(3), pw - 2 * pad, rowH};
		picker(row(4), l.fpsLabel, l.fpsPrev, l.fpsValue, l.fpsNext);
	}

	const float half = (pw - 2 * pad - g) / 2;
	l.keybinds = {x + pad, buttonsTop, half, rowH};
	l.cursor = {x + pad + half + g, buttonsTop, half, rowH};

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
	l.bossBar = {w / 2.0f - 200 * s, l.timer.y - 28 * s, 400 * s, 20 * s};
	return l;
}

LevelCompleteLayout GetLevelCompleteLayout(int w, int h)
{
	const float s = ui::Scale(h);
	LevelCompleteLayout l;
	l.headingFontSize = (int)(48 * s);
	l.fontSize = (int)(26 * s);

	l.heading = {0, h * 0.05f, (float)w, 56 * s};
	l.prompt = {0, l.heading.y + 70 * s, (float)w, 32 * s};

	const float cw = 270 * s, ch = 300 * s, gap = 30 * s;
	const float rowW = kUpgradeChoices * cw + (kUpgradeChoices - 1) * gap;
	for (int i = 0; i < kUpgradeChoices; i++)
	{
		l.cards[i] = {(w - rowW) / 2.0f + i * (cw + gap), h * 0.27f, cw, ch};
	}

	const float bw = 280 * s, bh = 58 * s;
	l.confirm = {(w - bw) / 2.0f, l.cards[0].y + ch + 24 * s, bw, bh};
	l.hint = {0, l.confirm.y + bh + 16 * s, (float)w, 24 * s};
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
static const int kMenuFontLoadSize = 64; // larger than shown, then scaled down smoothly
static const float kFactAngle = -30.0f;  // degrees; negative rises to the right
static const float kFactPulseSeconds = 1.2f; // one grow-and-shrink
static const float kFactPulseGrow = 0.12f;   // 0.12 = up to 12% bigger

// Smooth scaling. Browsers (WebGL 1) can't make mipmaps for images of any size, so skip them there.
static void SmoothScaling(Texture2D &texture)
{
	if (!kWebBuild) GenTextureMipmaps(&texture);
	SetTextureFilter(texture, kWebBuild ? TEXTURE_FILTER_BILINEAR : TEXTURE_FILTER_TRILINEAR);
}

// Loads an image as a smoothly scaling texture.
static bool LoadSmoothTexture(const char *path, Texture2D &out)
{
	out = LoadTexture(path);
	if (!IsTextureReady(out))
	{
		TraceLog(LOG_WARNING, "Could not load %s", path);
		return false;
	}
	SmoothScaling(out);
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

// Text at (x, y), made smaller if needed to stay within maxWidth.
static void DrawFitted(const char *text, float x, float y, float maxWidth, int fontSize, Color color)
{
	while (fontSize > 10 && MeasureText(text, fontSize) > maxWidth) fontSize--;
	DrawText(text, (int)x, (int)y, fontSize, color);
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

App::App(const Settings &initial, const std::string &path, const std::string &bestPath)
	: settingsPath(path), bestTimePath(bestPath)
{
	if (!bestTimePath.empty()) bestTime = LoadBestTime(bestTimePath);

	if (kWebBuild) available = {{GetScreenWidth(), GetScreenHeight()}}; // the page scales the picture
	else
	{
		int monitor = GetCurrentMonitor();
		available = ResolutionsFittingMonitor(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
		if (available.empty()) available = AllResolutions(); // monitor size unknown: don't offer nothing
	}

	settings = SanitizeSettings(initial, available);
	if (kWebBuild) settings.fullscreen = false;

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
	LoadLogo();
	LoadMenuFont();
	PickFact();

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
	if (hasLogo) UnloadTexture(logo);
	if (hasMenuFont) UnloadFont(menuFont);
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

void App::LoadLogo()
{
	const char *candidates[] = {RESOURCES_PATH "GANGRILLAZ-Logo.png", RESOURCES_PATH "GANGRILLA-Logo.png"};
	for (const char *path : candidates)
	{
		if (!FileExists(path)) continue;
		Image image = LoadImage(path);
		if (!IsImageReady(image)) continue;

		// Trim the empty margin so the letters fill the space given to them.
		ImageCrop(&image, GetImageAlphaBorder(image, 0.1f));
		logo = LoadTextureFromImage(image);
		UnloadImage(image);
		if (!IsTextureReady(logo)) continue;

		hasLogo = true;
		SmoothScaling(logo);
		return;
	}
	TraceLog(LOG_WARNING, "Could not load the logo; showing the title as text");
}

void App::LoadMenuFont()
{
	const char *windows = std::getenv("WINDIR");
	const std::string winFonts = std::string(windows ? windows : "C:\\Windows") + "\\Fonts\\";

	// First one found wins.
	const std::string candidates[] = {
		"/fonts/Roboto-Medium.ttf",                                 // web build: packaged with the page
		winFonts + "segoeuib.ttf",                                  // Windows: Segoe UI Bold
		winFonts + "arialbd.ttf",                                   // Windows: Arial Bold
		"/System/Library/Fonts/Supplemental/Arial Bold.ttf",        // macOS
		"/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",     // many Linux systems
	};
	for (const std::string &path : candidates)
	{
		if (!FileExists(path.c_str())) continue;
		Font font = LoadFontEx(path.c_str(), kMenuFontLoadSize, nullptr, 0);
		if (!IsFontReady(font) || font.texture.id == GetFontDefault().texture.id) continue; // failed to load

		menuFont = font;
		hasMenuFont = true;
		SmoothScaling(menuFont.texture);
		return;
	}
	TraceLog(LOG_WARNING, "No menu font found; using the built-in one");
}

// A random menu fact, different from the last one.
void App::PickFact()
{
	const int count = (int)MenuFacts().size();
	if (count < 2 || fact < 0)
	{
		fact = GetRandomValue(0, count - 1);
		return;
	}
	const int pick = GetRandomValue(0, count - 2);
	fact = (pick >= fact) ? pick + 1 : pick;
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
	// 0 = unlimited. A browser already paces the game, and waiting would stall the page.
	SetTargetFPS(kWebBuild ? 0 : settings.fpsLimit);
}

void App::ApplyCursor()
{
	if (settings.cursorStyle == CursorStyle::Normal) ShowCursor();
	else HideCursor(); // the game draws its own
}

void App::SaveNow()
{
	if (SaveSettings(settings, settingsPath)) PersistFile(settingsPath);
	else TraceLog(LOG_WARNING, "Could not save settings to %s", settingsPath.c_str());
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
			if (run.Level() >= kLevelCount)
			{
				screen = Screen::Victory;
				RecordTime();
				break;
			}
			// All or Nothing is only offered while there is still a later pick to pay it out.
			offers = RollUpgradeOffers(run.Owned(), kUpgradeChoices,
			                           !run.TakesAllOffers() && run.Level() < kLevelCount - 1);
			ShowPickScreen(Screen::LevelComplete);
			return;
	}
	inputDelay = kInputDelay;
}

void App::ShowPickScreen(Screen which)
{
	screen = which;
	if (which == Screen::Challenge)
	{
		Challenges picked = run.Challenged();
		picked.thisLevel = {}; // the Joker's extras end with the level
		challengeOffers = RollChallengeOffers(picked, kUpgradeChoices);
	}
	selected = -1;
	inputDelay = kInputDelay;
}

// Called when a run is won.
void App::RecordTime()
{
	const float time = run.TimePlayed();
	newBestTime = bestTime <= 0.0f || time < bestTime;
	if (!newBestTime) return;

	bestTime = time;
	if (bestTimePath.empty()) return;
	if (SaveBestTime(bestTime, bestTimePath)) PersistFile(bestTimePath);
	else TraceLog(LOG_WARNING, "Could not save the best time to %s", bestTimePath.c_str());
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
	const bool inRun = screen == Screen::Playing || screen == Screen::LevelComplete || screen == Screen::Challenge;
	showingUpgrades = inRun && !confirmRestart && input.Down(settings.Key(Action::ShowUpgrades));
	const bool levelWaiting = screen == Screen::Playing && (paused || showingUpgrades || confirmRestart);
	if (!levelWaiting) run.UpdateEffects(dt);
	inputDelay = std::max(0.0f, inputDelay - dt);
	pulseTime = std::fmod(pulseTime + dt, kFactPulseSeconds);

	const Screen before = screen;
	switch (screen)
	{
		case Screen::Menu: UpdateMenu(input); break;
		case Screen::Options: UpdateOptions(input); break;
		case Screen::Keybinds: UpdateKeybinds(input); break;
		case Screen::Cursor: UpdateCursor(input); break;
		case Screen::Playing: UpdatePlaying(input, dt); break;
		case Screen::LevelComplete: UpdateLevelComplete(input); break;
		case Screen::Challenge: UpdateChallenge(input); break;
		case Screen::Victory:
		case Screen::GameOver: UpdateEnd(input); break;
	}
	if (screen == Screen::Menu && before != Screen::Menu) PickFact(); // a new one every visit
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

// Shared by both pick screens. Clicking a card highlights it; only the confirm button proceeds.
bool App::UpdatePickScreen(const Input &input, bool canSelect)
{
	if (UpdateRestartPrompt(input)) return false;
	if (input.escape)
	{
		screen = Screen::Menu;
		return false;
	}
	if (!input.clicked || inputDelay > 0.0f || showingUpgrades) return false;

	const LevelCompleteLayout l = GetLevelCompleteLayout(GetScreenWidth(), GetScreenHeight());
	if (canSelect)
	{
		for (int i = 0; i < kUpgradeChoices; i++)
		{
			if (!ui::Hit(l.cards[i], input.mouse)) continue;
			PlayClick();
			selected = i;
			return false;
		}
	}
	if (!ui::Hit(l.confirm, input.mouse) || (canSelect && selected < 0)) return false;
	PlayClick();
	return true;
}

void App::UpdateLevelComplete(const Input &input)
{
	const bool takeAll = run.TakesAllOffers();
	if (!UpdatePickScreen(input, !takeAll)) return;

	if (takeAll)
	{
		for (Upgrade upgrade : offers) run.Take(upgrade);
	}
	else run.Take(offers[selected]);

	if (run.Level() >= kFirstChallengeLevel) ShowPickScreen(Screen::Challenge);
	else StartLevel(run.Level() + 1);
}

void App::UpdateChallenge(const Input &input)
{
	if (!UpdatePickScreen(input, true)) return;
	run.Take(challengeOffers[selected]);
	StartLevel(run.Level() + 1);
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
			else if (showingUpgrades) DrawBuildOverlay();
			else if (paused) DrawPause();
			break;
		case Screen::LevelComplete:
			DrawLevelComplete(mouse);
			if (confirmRestart) DrawRestartPrompt();
			else if (showingUpgrades) DrawBuildOverlay();
			break;
		case Screen::Challenge:
			DrawChallenge(mouse);
			if (confirmRestart) DrawRestartPrompt();
			else if (showingUpgrades) DrawBuildOverlay();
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
	Rectangle titleArea = l.title;
	if (hasLogo)
	{
		// As big as fits in the title space, without stretching.
		const float scale = std::min(l.title.width / logo.width, l.title.height / logo.height);
		const float lw = logo.width * scale, lh = logo.height * scale;
		titleArea = {l.title.x + (l.title.width - lw) / 2, l.title.y + (l.title.height - lh) / 2, lw, lh};
		DrawTexturePro(logo, {0, 0, (float)logo.width, (float)logo.height}, titleArea, {0, 0}, 0.0f, WHITE);
	}
	else
	{
		const Font font = hasMenuFont ? menuFont : GetFontDefault();
		ui::DrawOutlinedText(font, GAME_TITLE, l.title, (float)l.titleFontSize, 2.0f, 5 * s, BLACK, WHITE);
	}
	const std::string best = "Best time: " + (bestTime > 0.0f ? FormatTime(bestTime) : std::string("--:--"));
	DrawRectangleRec(l.bestTime, Color{0, 0, 0, 180});
	ui::DrawCenteredText(best.c_str(), l.bestTime, (int)(24 * s), GOLD);
	ui::DrawButton(l.play, "Play Game", ui::Hit(l.play, mouse), l.buttonFontSize);
	ui::DrawButton(l.options, "Options", ui::Hit(l.options, mouse), l.buttonFontSize);
	if (l.exit.width > 0) ui::DrawButton(l.exit, "Exit", ui::Hit(l.exit, mouse), l.buttonFontSize);
	DrawFact(l, titleArea);
}

// A tilted one-liner over the bottom-right corner of the title.
void App::DrawFact(const MenuLayout &l, Rectangle titleArea) const
{
	if (fact < 0) return;
	const float s = ui::Scale(GetScreenHeight());
	const Font font = hasMenuFont ? menuFont : GetFontDefault();
	const float fontSize = (float)l.factFontSize, spacing = 1.0f;
	auto widthOf = [&](const std::string &t) { return MeasureTextEx(font, t.c_str(), fontSize, spacing).x; };

	// Split a long one into two lines at the space that balances them best.
	const std::string all = MenuFacts()[fact];
	std::vector<std::string> lines = {all};
	if (widthOf(all) > 280 * s)
	{
		float best = widthOf(all);
		for (size_t at = all.find(' '); at != std::string::npos; at = all.find(' ', at + 1))
		{
			const std::string first = all.substr(0, at), second = all.substr(at + 1);
			const float longest = std::max(widthOf(first), widthOf(second));
			if (longest < best)
			{
				best = longest;
				lines = {first, second};
			}
		}
	}

	float textW = 0.0f;
	for (const std::string &line : lines) textW = std::max(textW, widthOf(line));
	const float lineH = fontSize * 1.1f, textH = lineH * lines.size();
	const float boxW = textW + 24 * s, boxH = textH + 12 * s;
	const float angle = kFactAngle * DEG2RAD;
	const float c = std::cos(angle), sn = std::sin(angle);

	// Keep the whole tilted block on screen, even at the top of its pulse (so it never shifts).
	const float largest = 1.0f + kFactPulseGrow;
	const float halfW = (boxW * std::fabs(c) + boxH * std::fabs(sn)) / 2 * largest + 4;
	const float halfH = (boxW * std::fabs(sn) + boxH * std::fabs(c)) / 2 * largest + 4;
	Vector2 centre = {titleArea.x + titleArea.width * 0.90f, titleArea.y + titleArea.height * 0.95f};
	centre.x = std::max(halfW, std::min(centre.x, GetScreenWidth() - halfW));
	centre.y = std::max(halfH, std::min(centre.y, GetScreenHeight() - halfH));

	// Grows slightly and shrinks back, over and over.
	const float pulse = 1.0f + kFactPulseGrow * 0.5f * (1.0f - std::cos(2.0f * PI * pulseTime / kFactPulseSeconds));

	// Yellow background, tilted with the text, with a soft shadow to lift it off the picture.
	const Vector2 half = {boxW * pulse / 2, boxH * pulse / 2};
	DrawRectanglePro({centre.x + 4 * s, centre.y + 5 * s, boxW * pulse, boxH * pulse}, half, kFactAngle, Color{0, 0, 0, 90});
	DrawRectanglePro({centre.x, centre.y, boxW * pulse, boxH * pulse}, half, kFactAngle, Color{255, 214, 0, 255});

	for (size_t i = 0; i < lines.size(); i++)
	{
		const float down = (i - (lines.size() - 1) / 2.0f) * lineH * pulse; // offset before tilting
		const Vector2 at = {centre.x - sn * down, centre.y + c * down};
		const Vector2 origin = {widthOf(lines[i]) * pulse / 2, fontSize * pulse / 2};
		auto stamp = [&](float dx, float dy, Color color) {
			DrawTextPro(font, lines[i].c_str(), {at.x + dx, at.y + dy}, origin, kFactAngle, fontSize * pulse,
			            spacing * pulse, color);
		};
		// Dark letters with a white outline, so they read clearly on the yellow.
		const float edge = std::max(1.2f, 1.6f * s) * pulse;
		for (int k = 0; k < 16; k++) stamp(std::cos(k * PI / 8) * edge, std::sin(k * PI / 8) * edge, WHITE);
		stamp(0, 0, BLACK);
	}
}

void App::DrawOptions(Vector2 mouse) const
{
	const int w = GetScreenWidth(), h = GetScreenHeight();
	OptionsLayout l = GetOptionsLayout(w, h);

	DrawRectangle(0, 0, w, h, Color{0, 0, 0, 160}); // dim the menu
	DrawRectangleRec(l.panel, Color{30, 36, 50, 255});
	DrawRectangleLinesEx(l.panel, 2, Color{120, 135, 170, 255});

	ui::DrawCenteredText("Options", l.heading, l.headingFontSize, RAYWHITE);

	const bool desktop = l.resolutionPrev.width > 0; // size, fullscreen and FPS limit
	if (desktop)
	{
		DrawText("Resolution", (int)l.resolutionLabel.x, (int)(l.resolutionLabel.y + (l.resolutionLabel.height - l.fontSize) / 2), l.fontSize, RAYWHITE);
		ui::DrawButton(l.resolutionPrev, "<", ui::Hit(l.resolutionPrev, mouse), l.fontSize);
		ui::DrawButton(l.resolutionNext, ">", ui::Hit(l.resolutionNext, mouse), l.fontSize);
		char value[32];
		std::snprintf(value, sizeof value, "%d x %d", settings.resolution.width, settings.resolution.height);
		ui::DrawCenteredText(value, l.resolutionValue, l.fontSize, RAYWHITE);
		ui::DrawCheckbox(l.fullscreen, "Fullscreen", settings.fullscreen, ui::Hit(l.fullscreen, mouse), l.fontSize);

		DrawText("FPS limit", (int)l.fpsLabel.x, (int)(l.fpsLabel.y + (l.fpsLabel.height - l.fontSize) / 2), l.fontSize, RAYWHITE);
		ui::DrawButton(l.fpsPrev, "<", ui::Hit(l.fpsPrev, mouse), l.fontSize);
		ui::DrawButton(l.fpsNext, ">", ui::Hit(l.fpsNext, mouse), l.fontSize);
		const std::string limit = settings.fpsLimit == 0 ? "Unlimited" : std::to_string(settings.fpsLimit);
		ui::DrawCenteredText(limit.c_str(), l.fpsValue, l.fontSize, RAYWHITE);
	}

	ui::DrawCheckbox(l.mute, "Mute audio", settings.muted, ui::Hit(l.mute, mouse), l.fontSize);
	ui::DrawCheckbox(l.showFps, "Show FPS counter", settings.showFps, ui::Hit(l.showFps, mouse), l.fontSize);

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

void App::DrawBuildOverlay() const
{
	const int w = GetScreenWidth(), h = GetScreenHeight();
	const float s = ui::Scale(h);

	int upgradeRows = 0, challengeRows = 0;
	for (int n : run.Owned().stacks) upgradeRows += n > 0;
	for (int i = 0; i < kChallengeCount; i++) challengeRows += run.Challenged().Count((Challenge)i) > 0;
	const int rows = std::max({upgradeRows, challengeRows, 1});

	const float pw = std::min(940 * s, w - 20.0f);
	const float ph = std::min(130 * s + rows * 42 * s, h - 30 * s);
	const Rectangle panel = {(w - pw) / 2.0f, (h - ph) / 2.0f, pw, ph};

	DrawRectangle(0, 0, w, h, Color{0, 0, 0, 150});
	DrawRectangleRec(panel, Color{30, 36, 50, 245});
	DrawRectangleLinesEx(panel, 2, Color{120, 135, 170, 255});
	ui::DrawCenteredText("Your build", {panel.x, panel.y + 16 * s, pw, 40 * s}, (int)(36 * s), RAYWHITE);
	DrawBuild({panel.x, panel.y + 70 * s, pw, ph - 78 * s});
}

// Two columns: owned upgrades on the left, challenges on the right. Rows get tighter (and lose
// their descriptions) when there are many.
void App::DrawBuild(Rectangle area) const
{
	const float s = ui::Scale(GetScreenHeight());
	struct Row
	{
		std::string name;
		const char *description;
	};
	std::vector<Row> columns[2];
	for (int i = 0; i < kUpgradeCount; i++)
	{
		const int n = run.Owned().stacks[i];
		if (n == 0) continue;
		const UpgradeInfo &info = GetUpgradeInfo((Upgrade)i);
		columns[0].push_back({std::string(info.name) + " x" + std::to_string(n), info.description});
	}
	for (int i = 0; i < kChallengeCount; i++)
	{
		const int n = run.Challenged().Count((Challenge)i);
		if (n == 0) continue;
		const ChallengeInfo &info = GetChallengeInfo((Challenge)i);
		std::string name = std::string(info.name) + " x" + std::to_string(n);
		if (run.Challenged().thisLevel[i] > 0) name += " (Joker)";
		columns[1].push_back({name, info.description});
	}

	const float columnW = area.width / 2, pad = 20 * s, headerH = 32 * s;
	for (int c = 0; c < 2; c++)
	{
		const float x = area.x + c * columnW + pad, maxW = columnW - 2 * pad;
		const Color accent = (c == 0) ? GOLD : Color{255, 110, 110, 255};
		DrawText(c == 0 ? "Upgrades" : "Challenges", (int)x, (int)area.y, (int)(24 * s), accent);

		float y = area.y + headerH;
		if (columns[c].empty()) DrawText("None yet", (int)x, (int)y, (int)(18 * s), LIGHTGRAY);

		const float rowH = std::min(42 * s, (area.height - headerH) / std::max((int)columns[c].size(), 1));
		const bool describe = rowH >= 30 * s;
		for (const Row &row : columns[c])
		{
			const int nameSize = (int)std::min(20 * s, rowH * (describe ? 0.5f : 0.8f));
			DrawFitted(row.name.c_str(), x, y, maxW, nameSize, accent);
			if (describe) DrawFitted(row.description, x, y + rowH * 0.52f, maxW, (int)(14 * s), RAYWHITE);
			y += rowH;
		}
	}
}

Vector2 App::GorillaSize(int h) const
{
	const float aspect = hasGorilla ? (float)gorilla.width / gorilla.height : 1.0f;
	return EnemySize(h, aspect);
}

void App::DrawGorilla(Rectangle dst, float rotation, Color tint, bool mirrored) const
{
	// Rotates about the centre.
	const Rectangle centred = {dst.x + dst.width / 2, dst.y + dst.height / 2, dst.width, dst.height};
	const Vector2 origin = {dst.width / 2, dst.height / 2};
	const float sourceW = mirrored ? -(float)gorilla.width : (float)gorilla.width;
	if (hasGorilla) DrawTexturePro(gorilla, {0, 0, sourceW, (float)gorilla.height}, centred, origin, rotation, tint);
	else DrawRectanglePro(centred, origin, rotation, RED); // image missing: still playable
}

void App::DrawEnemy(const Enemy &enemy) const
{
	const float s = ui::Scale(GetScreenHeight());
	const Rectangle dst = run.RectOf(enemy);
	const bool hidden = run.Hidden();

	// The Joker is deliberately drawn like any other gorilla.
	Color tint = WHITE;
	if (enemy.kind == EnemyKind::Boss) tint = Color{255, 150, 150, 255};
	if (enemy.kind == EnemyKind::Silverback) tint = Color{170, 190, 225, 255};
	if (enemy.rageTimer > 0.0f && run.Challenged().Count(Challenge::Enraged) > 0) tint = Color{255, 150, 90, 255};
	if (enemy.poisoned) tint = Color{150, 255, 120, 255};
	if (run.Frozen()) tint = Color{130, 180, 255, 255};
	const float alpha = hidden ? 0.07f : 1.0f; // Camouflage

	DrawGorilla(dst, 0.0f, Fade(tint, alpha), enemy.kind == EnemyKind::Decoy);

	// Health: shown at the bottom of the screen for the boss, and not while camouflaged.
	if (enemy.maxHp <= 1 || enemy.kind == EnemyKind::Boss || hidden) return;
	const float gap = 2 * s, barH = 7 * s;
	const Color red = {230, 60, 60, 255};
	DrawRectangleRec({dst.x, dst.y, dst.width, barH + 2 * gap}, Color{0, 0, 0, 170});
	if (enemy.maxHp > 8) // too many blocks to tell apart
	{
		DrawRectangleRec({dst.x + gap, dst.y + gap, (dst.width - 2 * gap) * enemy.hp / enemy.maxHp, barH}, red);
		return;
	}
	const float blockW = (dst.width - gap * (enemy.maxHp + 1)) / enemy.maxHp;
	for (int i = 0; i < enemy.hp; i++)
	{
		DrawRectangleRec({dst.x + gap + i * (blockW + gap), dst.y + gap, blockW, barH}, red);
	}
}

void App::DrawMud() const
{
	for (const Splat &splat : run.Splats())
	{
		const float fade = std::min(1.0f, splat.timeLeft / 0.4f);
		const Color mud = Fade(Color{92, 60, 30, 255}, fade);
		DrawCircleV(splat.centre, splat.radius * 0.75f, mud);
		for (int i = 0; i < 7; i++)
		{
			const float angle = i * 2 * PI / 7 + 0.4f;
			const float reach = splat.radius * ((i % 2) ? 0.75f : 0.6f);
			DrawCircleV({splat.centre.x + std::cos(angle) * reach, splat.centre.y + std::sin(angle) * reach},
			            splat.radius * ((i % 3) ? 0.32f : 0.42f), mud);
		}
	}
}

void App::DrawPlaying() const
{
	for (const Enemy &enemy : run.Enemies()) DrawEnemy(enemy);

	for (const Flyer &flyer : run.Flyers())
	{
		DrawGorilla({flyer.position.x, flyer.position.y, flyer.size.x, flyer.size.y}, flyer.spin, Color{255, 255, 255, 170});
	}

	DrawMud();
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
				const int tw = MeasureText(e.text.c_str(), fs);
				const float x = std::max(0.0f, std::min(e.from.x - tw / 2.0f, (float)(GetScreenWidth() - tw)));
				const float y = std::max(0.0f, e.from.y - fs - (1.0f - left) * 40 * s); // drifts upward
				DrawShadowedText(e.text.c_str(), x, y, fs, Fade(e.color, std::min(1.0f, left * 2)));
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
	const int target = run.LevelTotal();
	std::snprintf(text, sizeof text, "Defeated: %d / %d", target - run.Remaining(), target);
	DrawText(text, 10, (int)(10 * s), (int)(28 * s), RAYWHITE);
	const std::string pauseHint = KeyName(settings.Key(Action::Pause)) + " - pause";
	const std::string upgradeHint = "Hold " + KeyName(settings.Key(Action::ShowUpgrades)) + " - your build";
	DrawText(pauseHint.c_str(), 10, (int)(46 * s), (int)(20 * s), dim);
	DrawText(upgradeHint.c_str(), 10, (int)(72 * s), (int)(20 * s), dim);
	const std::string restartHint = KeyName(settings.Key(Action::Restart)) + " - restart";
	DrawText(restartHint.c_str(), 10, (int)(98 * s), (int)(20 * s), dim);

	// Challenges the Joker has switched on, under the top-left panel.
	float jokerY = 134 * s;
	for (int i = 0; i < kChallengeCount; i++)
	{
		if (run.Challenged().thisLevel[i] == 0) continue;
		const std::string line = std::string("Joker: ") + GetChallengeInfo((Challenge)i).name;
		DrawShadowedText(line.c_str(), 10, jokerY, (int)(18 * s), Color{210, 130, 255, 255});
		jokerY += 22 * s;
	}

	if (const Enemy *boss = run.Boss())
	{
		DrawRectangleRec(l.bossBar, Color{40, 8, 40, 230});
		DrawRectangleRec({l.bossBar.x, l.bossBar.y, l.bossBar.width * boss->hp / boss->maxHp, l.bossBar.height},
		                 Color{170, 30, 170, 255});
		DrawRectangleLinesEx(l.bossBar, std::max(1.0f, 2 * s), RAYWHITE);
		std::snprintf(text, sizeof text, "BOSS  %d / %d", boss->hp, boss->maxHp);
		ui::DrawCenteredText(text, l.bossBar, (int)(15 * s), RAYWHITE);
	}

	// Bottom-left: the red HP bar.
	const float share = std::max(0.0f, std::min(1.0f, (float)run.Hp() / run.MaxHp()));
	DrawRectangleRec(l.hpBar, Color{50, 12, 12, 220});
	DrawRectangleRec({l.hpBar.x, l.hpBar.y, l.hpBar.width * share, l.hpBar.height}, Color{215, 40, 40, 255});
	DrawRectangleLinesEx(l.hpBar, std::max(1.0f, 1.5f * s), RAYWHITE);
	std::snprintf(text, sizeof text, "HP  %d / %d", run.Hp(), run.MaxHp());
	const int hpFont = (int)(12 * s);
	DrawShadowedText(text, l.hpBar.x + (l.hpBar.width - MeasureText(text, hpFont)) / 2,
	                 l.hpBar.y + (l.hpBar.height - hpFont) / 2, hpFont, RAYWHITE);

	if (run.AllOrNothingLevel())
	{
		DrawShadowedText("ALL OR NOTHING", l.hpBar.x, l.hpBar.y - 20 * s, (int)(15 * s), warning);
	}

	// Bottom-middle: the timer, with the level beside it.
	DrawRectangleRec(l.timer, backing);
	std::snprintf(text, sizeof text, "Time %.1f", run.TimeLeft());
	ui::DrawCenteredText(text, l.timer, l.fontSize, run.TimeLeft() <= 5.0f ? warning : RAYWHITE);
	DrawRectangleRec(l.level, backing);
	if (IsBossLevel(run.Level())) std::snprintf(text, sizeof text, "BOSS LEVEL");
	else std::snprintf(text, sizeof text, "Level %d / %d", run.Level(), kLevelCount);
	ui::DrawCenteredText(text, l.level, l.fontSize, IsBossLevel(run.Level()) ? warning : RAYWHITE);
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

// One card on a pick screen; the chosen one is highlighted.
void App::DrawPickCard(Rectangle card, const char *title, const char *text, const char *footer, bool chosen,
                       bool hovered) const
{
	const float s = ui::Scale(GetScreenHeight());
	const float pad = 16 * s;

	ui::DrawButton(card, "", hovered || chosen, (int)(26 * s));
	if (chosen)
	{
		const float edge = std::max(3.0f, 6 * s);
		DrawRectangleLinesEx({card.x - edge, card.y - edge, card.width + 2 * edge, card.height + 2 * edge}, edge, GOLD);
	}
	ui::DrawCenteredText(title, {card.x, card.y + 28 * s, card.width, 30 * s}, (int)(28 * s), GOLD);
	ui::DrawWrappedText(text, {card.x + pad, card.y + 92 * s, card.width - 2 * pad, card.height - 150 * s},
	                    (int)(22 * s), RAYWHITE);
	ui::DrawCenteredText(chosen ? "SELECTED" : footer, {card.x, card.y + card.height - 46 * s, card.width, 24 * s},
	                     (int)(20 * s), chosen ? GOLD : LIGHTGRAY);
}

void App::DrawPickFooter(Vector2 mouse, const char *label, bool ready) const
{
	const float s = ui::Scale(GetScreenHeight());
	const LevelCompleteLayout l = GetLevelCompleteLayout(GetScreenWidth(), GetScreenHeight());

	const bool hovered = ready && inputDelay <= 0.0f && ui::Hit(l.confirm, mouse);
	DrawRectangleRec(l.confirm, hovered ? Color{60, 170, 85, 255} : ready ? Color{40, 125, 60, 255} : Color{55, 58, 66, 255});
	DrawRectangleLinesEx(l.confirm, 2, ready ? RAYWHITE : GRAY);
	ui::DrawCenteredText(label, l.confirm, l.fontSize, ready ? RAYWHITE : GRAY);

	const std::string hint = "Hold " + KeyName(settings.Key(Action::ShowUpgrades)) + " to see your build     " +
	                         KeyName(settings.Key(Action::Restart)) + " - restart";
	ui::DrawCenteredText(hint.c_str(), l.hint, (int)(20 * s), Color{200, 205, 215, 255});
}

void App::DrawLevelComplete(Vector2 mouse) const
{
	const LevelCompleteLayout l = GetLevelCompleteLayout(GetScreenWidth(), GetScreenHeight());
	const bool takeAll = run.TakesAllOffers();

	char text[96];
	std::snprintf(text, sizeof text, "Level %d cleared!", run.Level());
	ui::DrawCenteredText(text, l.heading, l.headingFontSize, RAYWHITE);
	if (takeAll) std::snprintf(text, sizeof text, "All or Nothing paid off: you get all %d!   HP: %d", (int)offers.size(), run.Hp());
	else std::snprintf(text, sizeof text, "Pick 1 of %d   -   HP: %d", (int)offers.size(), run.Hp());
	ui::DrawCenteredText(text, l.prompt, l.fontSize, takeAll ? GOLD : Color{200, 205, 215, 255});

	for (size_t i = 0; i < offers.size(); i++)
	{
		const Rectangle card = l.cards[i];
		const UpgradeInfo &info = GetUpgradeInfo(offers[i]);
		const int have = run.Owned().Count(offers[i]);
		if (have > 0) std::snprintf(text, sizeof text, "Owned: %d", have);
		else std::snprintf(text, sizeof text, "New");
		const bool hovered = !takeAll && inputDelay <= 0.0f && ui::Hit(card, mouse);
		DrawPickCard(card, info.name, info.description, text, takeAll || selected == (int)i, hovered);
	}

	const std::string label = takeAll ? "Take all " + std::to_string(offers.size()) : "Confirm";
	DrawPickFooter(mouse, label.c_str(), takeAll || selected >= 0);
	DrawTaunt();
}

void App::DrawChallenge(Vector2 mouse) const
{
	const LevelCompleteLayout l = GetLevelCompleteLayout(GetScreenWidth(), GetScreenHeight());

	ui::DrawCenteredText("Choose a challenge", l.heading, l.headingFontSize, Color{255, 90, 90, 255});
	const bool bossNext = IsBossLevel(run.Level() + 1);
	ui::DrawCenteredText(bossNext ? "The boss battle is next. Pick 1 of 3" : "The gorillas get stronger. Pick 1 of 3",
	                     l.prompt, l.fontSize, Color{200, 205, 215, 255});

	char text[32];
	for (size_t i = 0; i < challengeOffers.size(); i++)
	{
		const ChallengeInfo &info = GetChallengeInfo(challengeOffers[i]);
		const int have = run.Challenged().picked[(int)challengeOffers[i]];
		if (have > 0) std::snprintf(text, sizeof text, "Active: %d", have);
		else std::snprintf(text, sizeof text, "New");
		const bool hovered = inputDelay <= 0.0f && ui::Hit(l.cards[i], mouse);
		DrawPickCard(l.cards[i], info.name, info.description, text, selected == (int)i, hovered);
	}

	DrawPickFooter(mouse, "Confirm", selected >= 0);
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
	std::snprintf(text, sizeof text, "Clicks used: %d (%d missed)     Time taken: %s%s", run.Clicks(), run.Misses(),
	              FormatTime(run.TimePlayed()).c_str(), (won && newBestTime) ? "   New best!" : "");
	ui::DrawCenteredText(text, l.stats, l.fontSize, RAYWHITE);

	DrawRectangleRec(l.buffs, Color{30, 36, 50, 235});
	DrawRectangleLinesEx(l.buffs, 2, Color{120, 135, 170, 255});
	ui::DrawCenteredText("Your build", {l.buffs.x, l.buffs.y + 10 * s, l.buffs.width, 36 * s}, (int)(30 * s), RAYWHITE);
	DrawBuild({l.buffs.x, l.buffs.y + 52 * s, l.buffs.width, l.buffs.height - 58 * s});

	const bool ready = inputDelay <= 0.0f;
	const std::string restart = "Restart (" + KeyName(settings.Key(Action::Restart)) + ")";
	ui::DrawButton(l.playAgain, restart.c_str(), ready && ui::Hit(l.playAgain, mouse), l.fontSize);
	ui::DrawButton(l.menu, "Main Menu (ESC)", ready && ui::Hit(l.menu, mouse), l.fontSize);

	DrawTaunt();
}
