#pragma once
// Player-facing options + their on-disk persistence. No raylib dependency.

#include <array>
#include <string>
#include <vector>

struct Resolution
{
	int width;
	int height;
};

inline bool operator==(Resolution a, Resolution b) { return a.width == b.width && a.height == b.height; }
inline bool operator!=(Resolution a, Resolution b) { return !(a == b); }

// Things the player can bind a key to.
enum class Action { Pause, ShowUpgrades, Click, Restart, Count };

constexpr int kActionCount = (int)Action::Count;

// Raylib key codes, in Action order: SPACE, TAB, F and R.
constexpr std::array<int, kActionCount> kDefaultKeys = {32, 258, 70, 82};

const char *ActionName(Action action);

// Normal is the operating system's own cursor; the others are drawn by the game.
enum class CursorStyle { Normal, Arrow, Crosshair, Dot, Count };

constexpr int kCursorStyleCount = (int)CursorStyle::Count;

const char *CursorStyleName(CursorStyle style);

struct CursorColor
{
	const char *name;
	unsigned char r, g, b;
};

const std::vector<CursorColor> &CursorColors();
const std::vector<int> &CursorSizes(); // percentages, smallest first
const std::vector<int> &FpsLimits();   // frames per second; 0 = unlimited (last)

// The value before (-1) or after (+1) `current` in the list, wrapping around.
int StepValue(const std::vector<int> &values, int current, int direction);

struct Settings
{
	Resolution resolution{1280, 720};
	bool fullscreen = false;
	bool muted = false;
	std::array<int, kActionCount> keys = kDefaultKeys;

	bool showFps = false;
	int fpsLimit = 60;                 // one of FpsLimits()
	CursorStyle cursorStyle = CursorStyle::Normal;
	int cursorSize = 100;              // one of CursorSizes()
	int cursorColor = 0;               // index into CursorColors()

	int Key(Action action) const { return keys[(int)action]; }
};

// Gives `action` a new key. An action already using that key takes this one's old key.
void BindKey(Settings &settings, Action action, int key);

// Every resolution the options menu knows about (smallest first).
const std::vector<Resolution> &AllResolutions();

// The subset of AllResolutions() that fits on a monitor of the given size.
std::vector<Resolution> ResolutionsFittingMonitor(int monitorWidth, int monitorHeight);

// Reads "key=value" lines. A missing file or any bad value falls back to defaults,
// so a corrupt settings file can never stop the game from starting.
Settings LoadSettings(const std::string &path);

// Returns false if the file could not be written.
bool SaveSettings(const Settings &settings, const std::string &path);

// Forces settings.resolution to be one of `available` (falls back to ~1280x720).
Settings SanitizeSettings(Settings settings, const std::vector<Resolution> &available);
