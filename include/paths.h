#pragma once
// Where the game keeps the files it writes. No raylib dependency.

#include <string>

// macOS: <home>/Library/Application Support/GangRilla, or `fallbackFolder` if home is unknown.
// (An app bundle must not write inside itself: that breaks its signature.)
std::string MacDataFolder(const char *home, const std::string &fallbackFolder);

// The settings file. `appFolder` is the program's folder, ending in a slash; Windows and Linux keep
// settings there.
std::string SettingsPath(const std::string &appFolder);
