#include "paths.h"

#include <cstdlib>
#include <filesystem>

std::string MacDataFolder(const char *home, const std::string &fallbackFolder)
{
	if (!home || !*home) return fallbackFolder;
	return (std::filesystem::path(home) / "Library" / "Application Support" / "GangRilla").string();
}

std::string SettingsPath(const std::string &appFolder)
{
#ifdef __APPLE__
	return (std::filesystem::path(MacDataFolder(std::getenv("HOME"), appFolder)) / "settings.cfg").string();
#else
	return appFolder + "settings.cfg";
#endif
}
