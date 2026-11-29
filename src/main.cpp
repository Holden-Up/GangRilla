#include "app.h"
#include "best_time.h"
#include "raylib.h"

#include <string>

int main()
{
#if PRODUCTION_BUILD
	// The shipped game finds resources/ next to the exe, however it was launched.
	ChangeDirectory(GetApplicationDirectory());
#endif

	// Saved next to the exe so it works wherever the game is installed/copied.
	const std::string settingsPath = std::string(GetApplicationDirectory()) + "settings.cfg";
	Settings settings = LoadSettings(settingsPath);

	InitWindow(settings.resolution.width, settings.resolution.height, GAME_TITLE);
	InitAudioDevice(); // may fail on machines without audio; the game copes (IsAudioDeviceReady)
	SetExitKey(KEY_NULL); // ESC means "back", not "quit the whole game"

	{
		App app(settings, settingsPath, BestTimePath(GetApplicationDirectory()));

		// Closes on: the Exit button, the window's X button, or Alt+F4.
		while (!WindowShouldClose() && !app.QuitRequested())
		{
			app.Update(ReadInput(), GetFrameTime());

			BeginDrawing();
			app.Draw(GetMousePosition());
			EndDrawing();
		}
	} // App (and its sound) is destroyed before the audio device / window are closed

	CloseAudioDevice();
	CloseWindow();
	return 0;
}
