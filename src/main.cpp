#include "app.h"
#include "best_time.h"
#include "paths.h"
#include "platform.h"
#include "raylib.h"

#include <string>

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

static void RunFrame(App &app)
{
	app.Update(ReadInput(), GetFrameTime());

	BeginDrawing();
	app.Draw(GetMousePosition());
	EndDrawing();
}

int main()
{
#if PRODUCTION_BUILD
	// The shipped game finds resources/ however it was launched.
#ifdef __APPLE__
	// In GangRilla.app the program is in Contents/MacOS and resources/ is in Contents/Resources.
	ChangeDirectory((std::string(GetApplicationDirectory()) + "../Resources").c_str());
#else
	ChangeDirectory(GetApplicationDirectory()); // next to the exe
#endif
#endif

	// Next to the exe so it works wherever the game is copied (macOS: the user's data folder).
	const std::string settingsPath = SettingsPath(GetApplicationDirectory());
	RestoreFile(settingsPath);
	Settings settings = LoadSettings(settingsPath);

	InitWindow(settings.resolution.width, settings.resolution.height, GAME_TITLE);
	InitAudioDevice(); // may fail on machines without audio; the game copes (IsAudioDeviceReady)
	SetExitKey(KEY_NULL); // ESC means "back", not "quit the whole game"

	const std::string bestTimePath = BestTimePath(GetApplicationDirectory());
	RestoreFile(bestTimePath);

#ifdef __EMSCRIPTEN__
	// The browser calls this for every repaint. It never returns, so the app lives as long as the page.
	static App app(settings, settingsPath, bestTimePath);
	emscripten_set_main_loop_arg([](void *game) { RunFrame(*static_cast<App *>(game)); }, &app, 0, 1);
#else
	{
		App app(settings, settingsPath, bestTimePath);

		// Closes on: the Exit button, the window's X button, or Alt+F4.
		while (!WindowShouldClose() && !app.QuitRequested()) RunFrame(app);
	} // App (and its sound) is destroyed before the audio device / window are closed
#endif

	CloseAudioDevice();
	CloseWindow();
	return 0;
}
