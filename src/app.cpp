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

	const float pw = 600 * s, ph = 520 * s, pad = 30 * s, rowH = 56 * s;
	l.panel = {(w - pw) / 2.0f, (h - ph) / 2.0f, pw, ph};
	const float x = l.panel.x, y = l.panel.y;

	l.heading = {x, y + 20 * s, pw, 50 * s};

	const float row1 = y + 110 * s, row2 = y + 190 * s, row3 = y + 270 * s;

	// Resolution row: label on the left, [<] value [>] on the right.
	const float arrow = rowH, valueW = 180 * s, g = 10 * s;
	const float right = x + pw - pad;
	l.resolutionNext = {right - arrow, row1, arrow, rowH};
	l.resolutionValue = {l.resolutionNext.x - g - valueW, row1, valueW, rowH};
	l.resolutionPrev = {l.resolutionValue.x - g - arrow, row1, arrow, rowH};
	l.resolutionLabel = {x + pad, row1, l.resolutionPrev.x - (x + pad), rowH};

	l.fullscreen = {x + pad, row2, pw - 2 * pad, rowH};
	l.mute = {x + pad, row3, pw - 2 * pad, rowH};
	l.keybinds = {x + pad, y + 350 * s, pw - 2 * pad, rowH};

	const float bw = 220 * s, bh = 56 * s;
	l.back = {x + (pw - bw) / 2, y + ph - pad - bh, bw, bh};
	return l;
}

KeybindsLayout GetKeybindsLayout(int w, int h)
{
	const float s = ui::Scale(h);
	KeybindsLayout l;
	l.headingFontSize = (int)(40 * s);
	l.fontSize = (int)(28 * s);

	const float pw = 600 * s, ph = 520 * s, pad = 30 * s, rowH = 56 * s;
	l.panel = {(w - pw) / 2.0f, (h - ph) / 2.0f, pw, ph};
	const float x = l.panel.x, y = l.panel.y;

	l.heading = {x, y + 20 * s, pw, 50 * s};

	const float keyW = 220 * s;
	for (int i = 0; i < kActionCount; i++)
	{
		const float row = y + (110 + 80 * i) * s;
		l.keys[i] = {x + pw - pad - keyW, row, keyW, rowH};
		l.labels[i] = {x + pad, row, l.keys[i].x - (x + pad), rowH};
	}
	l.hint = {x, y + 275 * s, pw, 30 * s};

	const float resetW = 300 * s, bw = 220 * s;
	l.reset = {x + (pw - resetW) / 2, y + 340 * s, resetW, rowH};
	l.back = {x + (pw - bw) / 2, y + ph - pad - rowH, bw, rowH};
	return l;
}

HudLayout GetHudLayout(int w, int h)
{
	const float s = ui::Scale(h);
	HudLayout l;
	l.fontSize = (int)(30 * s);

	const float margin = 20 * s, boxH = 56 * s, barH = 36 * s, timerW = 200 * s;
	l.hpBar = {margin, h - margin - barH, 260 * s, barH};
	l.timer = {(w - timerW) / 2.0f, h - margin - boxH, timerW, boxH};
	l.level = {l.timer.x + timerW + 10 * s, l.timer.y, 220 * s, boxH};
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
	l.fontSize = (int)(32 * s);

	l.heading = {0, h * 0.18f, (float)w, 80 * s};
	l.summary = {0, l.heading.y + 110 * s, (float)w, 40 * s};

	const float bw = 320 * s, bh = 64 * s, gap = 20 * s;
	const float x = (w - bw) / 2.0f;
	l.playAgain = {x, h * 0.55f, bw, bh};
	l.menu = {x, h * 0.55f + bh + gap, bw, bh};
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

void App::Update(const Input &input, float dt)
{
	display.Update();

	dt = std::max(0.0f, std::min(dt, 0.1f)); // a long hitch must not teleport the gorillas
	showingUpgrades = (screen == Screen::Playing || screen == Screen::LevelComplete) &&
	                  input.Down(settings.Key(Action::ShowUpgrades));
	const bool levelWaiting = screen == Screen::Playing && (paused || showingUpgrades);
	if (!levelWaiting) run.UpdateEffects(dt);
	inputDelay = std::max(0.0f, inputDelay - dt);

	switch (screen)
	{
		case Screen::Menu: UpdateMenu(input); break;
		case Screen::Options: UpdateOptions(input); break;
		case Screen::Keybinds: UpdateKeybinds(input); break;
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

void App::UpdatePlaying(const Input &input, float dt)
{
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
	if (!input.clicked || inputDelay > 0.0f) return;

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
		case Screen::Playing:
			DrawPlaying();
			if (showingUpgrades) DrawUpgradeList();
			else if (paused) DrawPause();
			break;
		case Screen::LevelComplete:
			DrawLevelComplete(mouse);
			if (showingUpgrades) DrawUpgradeList();
			break;
		case Screen::Victory:
		case Screen::GameOver: DrawEnd(mouse); break;
	}
}

void App::DrawBackground() const
{
	const Texture2D *texture = nullptr;
	const bool inMenu = screen == Screen::Menu || screen == Screen::Options || screen == Screen::Keybinds;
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

	ui::DrawButton(l.keybinds, "Keybinds", ui::Hit(l.keybinds, mouse), l.fontSize);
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

void App::DrawPause() const
{
	const int w = GetScreenWidth(), h = GetScreenHeight();
	const float s = ui::Scale(h);

	DrawRectangle(0, 0, w, h, Color{0, 0, 0, 150});
	ui::DrawCenteredText("Paused", {0, h * 0.34f, (float)w, 80 * s}, (int)(72 * s), RAYWHITE);
	const std::string resume = "Press " + KeyName(settings.Key(Action::Pause)) + " to resume";
	ui::DrawCenteredText(resume.c_str(), {0, h * 0.50f, (float)w, 40 * s}, (int)(30 * s), RAYWHITE);
	ui::DrawCenteredText("ESC - back to menu (ends the run)", {0, h * 0.58f, (float)w, 30 * s}, (int)(22 * s),
	                     Color{200, 205, 215, 255});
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

	float y = panel.y + 80 * s;
	if (owned == 0) ui::DrawCenteredText("None yet", {panel.x, y, pw, rowH}, (int)(24 * s), LIGHTGRAY);

	char text[64];
	for (int i = 0; i < kUpgradeCount; i++)
	{
		const int n = run.Owned().stacks[i];
		if (n == 0) continue;
		const UpgradeInfo &info = GetUpgradeInfo((Upgrade)i);
		std::snprintf(text, sizeof text, "%s x%d", info.name, n);
		DrawText(text, (int)(panel.x + 24 * s), (int)(y + 8 * s), (int)(24 * s), GOLD);
		DrawText(info.description, (int)(panel.x + 280 * s), (int)(y + 11 * s), (int)(18 * s), RAYWHITE);
		y += rowH;
	}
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
	DrawRectangle(0, 0, (int)(360 * s), (int)(100 * s), backing);
	const int target = EnemiesForLevel(run.Level());
	std::snprintf(text, sizeof text, "Defeated: %d / %d", target - (int)run.Enemies().size(), target);
	DrawText(text, 10, (int)(10 * s), (int)(28 * s), RAYWHITE);
	const std::string pauseHint = KeyName(settings.Key(Action::Pause)) + " - pause";
	const std::string upgradeHint = "Hold " + KeyName(settings.Key(Action::ShowUpgrades)) + " - upgrades";
	DrawText(pauseHint.c_str(), 10, (int)(46 * s), (int)(20 * s), dim);
	DrawText(upgradeHint.c_str(), 10, (int)(72 * s), (int)(20 * s), dim);

	// Bottom-left: the red HP bar.
	const float share = std::max(0.0f, std::min(1.0f, (float)run.Hp() / run.MaxHp()));
	DrawRectangleRec(l.hpBar, Color{50, 12, 12, 220});
	DrawRectangleRec({l.hpBar.x, l.hpBar.y, l.hpBar.width * share, l.hpBar.height}, Color{215, 40, 40, 255});
	DrawRectangleLinesEx(l.hpBar, std::max(2.0f, 3 * s), RAYWHITE);
	std::snprintf(text, sizeof text, "HP  %d / %d", run.Hp(), run.MaxHp());
	const int hpFont = (int)(24 * s);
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

	const std::string hint = "Hold " + KeyName(settings.Key(Action::ShowUpgrades)) + " to see your upgrades";
	const float below = l.cards[0].y + l.cards[0].height + 20 * s;
	ui::DrawCenteredText(hint.c_str(), {0, below, (float)GetScreenWidth(), 24 * s}, (int)(20 * s), dim);

	DrawTaunt();
}

void App::DrawEnd(Vector2 mouse) const
{
	EndLayout l = GetEndLayout(GetScreenWidth(), GetScreenHeight());
	const bool won = screen == Screen::Victory;

	ui::DrawCenteredText(won ? "You win!" : "Game over", l.heading, l.headingFontSize, RAYWHITE);
	char text[80];
	if (won) std::snprintf(text, sizeof text, "All %d levels cleared - %d gorillas defeated", kLevelCount, run.TotalDefeated());
	else std::snprintf(text, sizeof text, "Reached level %d of %d - %d gorillas defeated", run.Level(), kLevelCount, run.TotalDefeated());
	ui::DrawCenteredText(text, l.summary, l.fontSize, RAYWHITE);

	const bool ready = inputDelay <= 0.0f;
	ui::DrawButton(l.playAgain, "Play Again", ready && ui::Hit(l.playAgain, mouse), l.fontSize);
	ui::DrawButton(l.menu, "Main Menu", ready && ui::Hit(l.menu, mouse), l.fontSize);

	DrawTaunt();
}
