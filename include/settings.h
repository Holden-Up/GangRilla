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
enum class Action { Pause, ShowUpgrades, Count };

constexpr int kActionCount = (int)Action::Count;

// Raylib key codes, in Action order: SPACE and TAB.
constexpr std::array<int, kActionCount> kDefaultKeys = {32, 258};

const char *ActionName(Action action);

struct Settings
{
	Resolution resolution{1280, 720};
	bool fullscreen = false;
	bool muted = false;
	std::array<int, kActionCount> keys = kDefaultKeys;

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
