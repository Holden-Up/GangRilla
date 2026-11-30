#pragma once
// The fastest completed run, kept in a small text file. No raylib dependency.

#include <string>

// best_time_15_levels.txt in %LOCALAPPDATA%\GangRilla (macOS: ~/Library/Application Support/
// GangRilla), or in `fallbackFolder` if that location is unknown.
std::string BestTimePath(const std::string &fallbackFolder);

// Seconds, or 0 if there is no (readable, sensible) best time yet.
float LoadBestTime(const std::string &path);

// Creates the folder if needed. Returns false if the file could not be written.
bool SaveBestTime(float seconds, const std::string &path);
