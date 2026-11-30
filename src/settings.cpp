#include "settings.h"

#include "keys.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>

// Names used in the settings file, in Action order.
static const char *const kKeySettings[kActionCount] = {"key_pause", "key_upgrades", "key_click", "key_restart"};

const char *ActionName(Action action)
{
	static const char *const names[kActionCount] = {"Pause game", "Show upgrades", "Click", "Restart run"};
	return names[(int)action];
}

void BindKey(Settings &settings, Action action, int key)
{
	const int old = settings.Key(action);
	for (int &other : settings.keys)
	{
		if (other == key) other = old;
	}
	settings.keys[(int)action] = key;
}

const char *CursorStyleName(CursorStyle style)
{
	static const char *const names[kCursorStyleCount] = {"Normal", "Arrow", "Crosshair", "Dot"};
	return names[(int)style];
}

const std::vector<CursorColor> &CursorColors()
{
	static const std::vector<CursorColor> colors = {
		{"White", 255, 255, 255}, {"Red", 235, 50, 50},    {"Orange", 255, 150, 30},
		{"Yellow", 255, 230, 40}, {"Green", 60, 230, 80},  {"Cyan", 40, 220, 255},
		{"Blue", 60, 110, 255},   {"Pink", 255, 70, 200},  {"Black", 10, 10, 10},
	};
	return colors;
}

const std::vector<int> &CursorSizes()
{
	static const std::vector<int> sizes = {50, 75, 100, 125, 150, 200, 250, 300};
	return sizes;
}

const std::vector<int> &FpsLimits()
{
	static const std::vector<int> limits = {30, 60, 120, 144, 165, 240, 0};
	return limits;
}

int StepValue(const std::vector<int> &values, int current, int direction)
{
	const int n = (int)values.size();
	const auto it = std::find(values.begin(), values.end(), current);
	const int index = (it == values.end()) ? 0 : (int)(it - values.begin());
	return values[((index + direction) % n + n) % n];
}

static bool Contains(const std::vector<int> &values, int value)
{
	return std::find(values.begin(), values.end(), value) != values.end();
}

const std::vector<Resolution> &AllResolutions()
{
	static const std::vector<Resolution> all = {
		{800, 600}, {1024, 768}, {1280, 720}, {1600, 900}, {1920, 1080}, {2560, 1440},
	};
	return all;
}

std::vector<Resolution> ResolutionsFittingMonitor(int monitorWidth, int monitorHeight)
{
	std::vector<Resolution> fitting;
	for (Resolution r : AllResolutions())
	{
		if (r.width <= monitorWidth && r.height <= monitorHeight) fitting.push_back(r);
	}
	return fitting;
}

static bool ParseInt(const std::string &text, int &out)
{
	if (text.empty()) return false;
	char *end = nullptr;
	long value = std::strtol(text.c_str(), &end, 10);
	if (end == text.c_str() || *end != '\0') return false;
	if (value < -1000000 || value > 1000000) return false;
	out = (int)value;
	return true;
}

static std::string Trim(const std::string &s)
{
	size_t b = s.find_first_not_of(" \t\r\n");
	if (b == std::string::npos) return "";
	size_t e = s.find_last_not_of(" \t\r\n");
	return s.substr(b, e - b + 1);
}

Settings LoadSettings(const std::string &path)
{
	Settings result; // defaults

	std::ifstream file(path);
	if (!file) return result;

	int width = result.resolution.width;
	int height = result.resolution.height;
	bool widthOk = false, heightOk = false;

	std::string line;
	while (std::getline(file, line))
	{
		size_t eq = line.find('=');
		if (eq == std::string::npos) continue;
		std::string key = Trim(line.substr(0, eq));
		std::string value = Trim(line.substr(eq + 1));
		int number = 0;
		if (!ParseInt(value, number)) continue;

		if (key == "width") { width = number; widthOk = true; }
		else if (key == "height") { height = number; heightOk = true; }
		else if (key == "fullscreen") result.fullscreen = (number != 0);
		else if (key == "muted") result.muted = (number != 0);
		else if (key == "show_fps") result.showFps = (number != 0);
		else if (key == "fps_limit")
		{
			if (Contains(FpsLimits(), number)) result.fpsLimit = number;
		}
		else if (key == "cursor_style")
		{
			if (number >= 0 && number < kCursorStyleCount) result.cursorStyle = (CursorStyle)number;
		}
		else if (key == "cursor_size")
		{
			if (Contains(CursorSizes(), number)) result.cursorSize = number;
		}
		else if (key == "cursor_color")
		{
			if (number >= 0 && number < (int)CursorColors().size()) result.cursorColor = number;
		}
		else
		{
			for (int i = 0; i < kActionCount; i++)
			{
				if (key == kKeySettings[i] && IsBindableKey(number)) result.keys[i] = number;
			}
		}
	}

	if (widthOk && heightOk && width >= 320 && width <= 16384 && height >= 240 && height <= 16384)
	{
		result.resolution = {width, height};
	}

	// Two actions on one key would be unusable.
	for (int i = 0; i < kActionCount; i++)
	{
		for (int j = i + 1; j < kActionCount; j++)
		{
			if (result.keys[i] == result.keys[j]) result.keys = kDefaultKeys;
		}
	}
	return result;
}

bool SaveSettings(const Settings &settings, const std::string &path)
{
	// The folder may not exist yet (it is the user's data folder on macOS).
	std::error_code folderError;
	const std::filesystem::path folder = std::filesystem::path(path).parent_path();
	if (!folder.empty()) std::filesystem::create_directories(folder, folderError);

	// Write to a temp file first so a crash mid-write can't leave a half-written settings file.
	std::string tmp = path + ".tmp";
	{
		std::ofstream file(tmp, std::ios::trunc);
		if (!file) return false;
		file << "width=" << settings.resolution.width << "\n"
			 << "height=" << settings.resolution.height << "\n"
			 << "fullscreen=" << (settings.fullscreen ? 1 : 0) << "\n"
			 << "muted=" << (settings.muted ? 1 : 0) << "\n"
			 << "show_fps=" << (settings.showFps ? 1 : 0) << "\n"
			 << "fps_limit=" << settings.fpsLimit << "\n"
			 << "cursor_style=" << (int)settings.cursorStyle << "\n"
			 << "cursor_size=" << settings.cursorSize << "\n"
			 << "cursor_color=" << settings.cursorColor << "\n";
		for (int i = 0; i < kActionCount; i++) file << kKeySettings[i] << "=" << settings.keys[i] << "\n";
		file.flush();
		if (!file) return false;
	}

	std::error_code ec;
	std::filesystem::rename(tmp, path, ec);
	if (ec)
	{
		std::filesystem::remove(tmp, ec);
		return false;
	}
	return true;
}

Settings SanitizeSettings(Settings settings, const std::vector<Resolution> &available)
{
	if (available.empty()) return settings;
	if (std::find(available.begin(), available.end(), settings.resolution) != available.end()) return settings;

	// Pick the largest available resolution that is not bigger than the default (1280x720).
	const Resolution preferred = Settings().resolution;
	Resolution best = available.front();
	for (Resolution r : available)
	{
		if (r.width <= preferred.width && r.height <= preferred.height) best = r;
	}
	settings.resolution = best;
	return settings;
}
