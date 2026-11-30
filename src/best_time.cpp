#include "best_time.h"

#include "paths.h"

#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>

std::string BestTimePath(const std::string &fallbackFolder)
{
#ifdef __APPLE__
	const std::filesystem::path folder = MacDataFolder(std::getenv("HOME"), fallbackFolder);
#else
	const char *local = std::getenv("LOCALAPPDATA");
	const std::filesystem::path folder = (local && *local) ? std::filesystem::path(local) / "GangRilla"
	                                                       : std::filesystem::path(fallbackFolder);
#endif
	return (folder / "best_time_15_levels.txt").string(); // times for other lengths don't compare
}

float LoadBestTime(const std::string &path)
{
	std::ifstream file(path);
	float seconds = 0.0f;
	if (!(file >> seconds) || !std::isfinite(seconds) || seconds <= 0.0f) return 0.0f;
	return seconds;
}

bool SaveBestTime(float seconds, const std::string &path)
{
	std::error_code ec;
	const std::filesystem::path target(path);
	if (target.has_parent_path()) std::filesystem::create_directories(target.parent_path(), ec);

	// Write to a temp file first so a crash mid-write can't destroy the old record.
	const std::string temp = path + ".tmp";
	{
		std::ofstream file(temp, std::ios::trunc);
		if (!file) return false;
		file << seconds << "\n";
		file.flush();
		if (!file) return false;
	}
	std::filesystem::rename(temp, target, ec);
	if (ec)
	{
		std::filesystem::remove(temp, ec);
		return false;
	}
	return true;
}
