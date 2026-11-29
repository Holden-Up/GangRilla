#pragma once

#include "display.h"
#include "raylib.h"
#include "run.h"
#include "settings.h"
#include "ui.h"

#include <string>
#include <vector>

#define GAME_TITLE "GangRilla"

enum class Screen { Menu, Options, Keybinds, Cursor, Playing, LevelComplete, Victory, GameOver };

constexpr int kUpgradeChoices = 3;

// Where everything sits for a given window size. Used by both Update and Draw (and the tests).
struct MenuLayout
{
	Rectangle title;
	Rectangle play, options, exit;
	int titleFontSize, buttonFontSize;
};

struct OptionsLayout
{
	Rectangle panel;
	Rectangle heading;
	Rectangle resolutionLabel;                                  // "Resolution" text area (left)
	Rectangle resolutionPrev, resolutionValue, resolutionNext;  // [<] 1280 x 720 [>]
	Rectangle fullscreen, mute, showFps;                        // whole clickable rows
	Rectangle fpsLabel;                                         // "FPS limit"
	Rectangle fpsPrev, fpsValue, fpsNext;                       // [<] 60 [>]
	Rectangle keybinds, cursor;                                 // open their own screens
	Rectangle back;
	int headingFontSize, fontSize;
};

struct KeybindsLayout
{
	Rectangle panel;
	Rectangle heading;
	Rectangle labels[kActionCount];
	Rectangle keys[kActionCount]; // click one, then press the new key
	Rectangle hint;
	Rectangle reset, back;
	int headingFontSize, fontSize;
};

struct CursorLayout
{
	Rectangle panel;
	Rectangle heading;
	Rectangle styles[kCursorStyleCount];
	Rectangle sizeLabel, sizePrev, sizeValue, sizeNext;
	Rectangle colorLabel;
	std::vector<Rectangle> colors; // one swatch per CursorColors() entry
	Rectangle preview, hint, back;
	int headingFontSize, fontSize;
};

// The in-level display: HP bar bottom-left, timer bottom-middle with the level beside it.
struct HudLayout
{
	Rectangle hpBar, timer, level;
	int fontSize;
};

// Shown between levels: pick one of three.
struct LevelCompleteLayout
{
	Rectangle heading, prompt;
	Rectangle cards[kUpgradeChoices];
	int headingFontSize, fontSize;
};

// Shown when the run is over: won or lost.
struct EndLayout
{
	Rectangle heading, summary, stats;
	Rectangle buffs; // panel listing the run's upgrades
	Rectangle playAgain, menu;
	int headingFontSize, fontSize;
};

MenuLayout GetMenuLayout(int screenWidth, int screenHeight);
OptionsLayout GetOptionsLayout(int screenWidth, int screenHeight);
KeybindsLayout GetKeybindsLayout(int screenWidth, int screenHeight);
CursorLayout GetCursorLayout(int screenWidth, int screenHeight);
HudLayout GetHudLayout(int screenWidth, int screenHeight);
LevelCompleteLayout GetLevelCompleteLayout(int screenWidth, int screenHeight);
EndLayout GetEndLayout(int screenWidth, int screenHeight);

class App
{
public:
	// Needs an open window. settingsPath is where option changes are saved.
	App(const Settings &initial, const std::string &settingsPath);
	~App();
	App(const App &) = delete;
	App &operator=(const App &) = delete;

	void Update(const Input &input, float dt);
	void Draw(Vector2 mouse) const;

	bool QuitRequested() const { return quit; }
	Screen GetScreen() const { return screen; }
	const Settings &GetSettings() const { return settings; }
	const std::vector<Resolution> &AvailableResolutions() const { return available; }
	bool DisplayBusy() const { return display.Busy(); }
	const Run &GetRun() const { return run; }
	const std::vector<Upgrade> &Offers() const { return offers; } // the cards on the pick screen
	bool Paused() const { return paused; }
	bool ShowingUpgrades() const { return showingUpgrades; }
	bool ConfirmingRestart() const { return confirmRestart; }

private:
	void UpdateMenu(const Input &input);
	void UpdateOptions(const Input &input);
	void UpdateKeybinds(const Input &input);
	void UpdateCursor(const Input &input);
	bool UpdateRestartPrompt(const Input &input); // true if it used this frame's input
	void UpdatePlaying(const Input &input, float dt);
	void UpdateLevelComplete(const Input &input);
	void UpdateEnd(const Input &input);

	void StartRun();
	void StartLevel(int number);
	void CheckLevelOver();
	void LoadBackgrounds();
	void LoadTitleFont();
	void PickLevelBackground();
	void ApplyDisplay();
	void ApplyAudio();
	void ApplyFrameLimit();
	void ApplyCursor();
	void SaveNow();
	void PlayClick();
	void CycleResolution(int direction);

	void DrawBackground() const;
	void DrawMenu(Vector2 mouse) const;
	void DrawOptions(Vector2 mouse) const;
	void DrawKeybinds(Vector2 mouse) const;
	void DrawCursorSettings(Vector2 mouse) const;
	void DrawRestartPrompt() const;
	void DrawUpgradeRows(Rectangle area, float rowHeight) const;
	void DrawFps() const;
	void DrawCursorShape(CursorStyle style, Vector2 at) const;
	void DrawPause() const;
	void DrawUpgradeList() const;
	void DrawPlaying() const;
	void DrawGorilla(Rectangle dst, float rotation, Color tint) const;
	void DrawEffects() const;
	void DrawHud() const;
	void DrawLevelComplete(Vector2 mouse) const;
	void DrawEnd(Vector2 mouse) const;
	void DrawTaunt() const;
	Vector2 GorillaSize(int screenHeight) const;

	Screen screen = Screen::Menu;
	bool quit = false;

	Settings settings;
	std::string settingsPath;
	std::vector<Resolution> available;
	DisplayController display;

	Sound clickSound{};
	bool hasClickSound = false;

	Run run; // the rules and state of the current roguelite run
	std::vector<Upgrade> offers;
	float inputDelay = 0.0f; // > 0 ignores clicks, so a fast clicker can't skip a new screen
	bool paused = false;
	bool showingUpgrades = false; // true while the upgrades key is held; the level waits
	int rebinding = -1;           // action waiting for its new key, or -1
	bool confirmRestart = false;  // the "are you sure?" prompt is open

	// Enemies are drawn with the gorilla image.
	Texture2D gorilla{};
	bool hasGorilla = false;

	// Backgrounds from resources/bg: menu-bg for the menu, every other *-bg image for levels.
	Texture2D menuBackground{};
	bool hasMenuBackground = false;
	std::vector<Texture2D> levelBackgrounds;
	int levelBackground = -1; // index of the current one

	Font titleFont{}; // a cursive system font; the built-in pixel font if none is found
	bool hasTitleFont = false;
};
