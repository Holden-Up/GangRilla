#include "display.h"

#include "raylib.h"

#include <algorithm>

// Give up waiting for the OS after this many frames (never hang forever on a odd driver).
static const int kMaxWaitFrames = 60;

void DisplayController::Request(int width, int height, bool fullscreen)
{
	targetWidth = width;
	targetHeight = height;
	targetFullscreen = fullscreen;
	waitFrames = 0;
	step = Step::LeaveFullscreen;
}

void DisplayController::Update()
{
	switch (step)
	{
		case Step::Idle:
			break;

		case Step::LeaveFullscreen:
			// Always go back to a normal window first; resizing a fullscreen window is unreliable.
			if (IsWindowFullscreen()) ToggleFullscreen();
			step = Step::Resize;
			waitFrames = 0;
			break;

		case Step::Resize:
		{
			// Let the "leave fullscreen" event be processed before touching the size.
			if (IsWindowFullscreen() && ++waitFrames < kMaxWaitFrames) break;

			if (GetScreenWidth() != targetWidth || GetScreenHeight() != targetHeight)
			{
				SetWindowSize(targetWidth, targetHeight);
			}

			// Re-centre on the current monitor (keep the title bar on screen).
			int monitor = GetCurrentMonitor();
			Vector2 origin = GetMonitorPosition(monitor);
			int x = (int)origin.x + (GetMonitorWidth(monitor) - targetWidth) / 2;
			int y = (int)origin.y + std::max(0, (GetMonitorHeight(monitor) - targetHeight) / 2);
			SetWindowPosition(x, y);

			step = Step::WaitForSize;
			waitFrames = 0;
			break;
		}

		case Step::WaitForSize:
			if ((GetScreenWidth() == targetWidth && GetScreenHeight() == targetHeight) || ++waitFrames >= kMaxWaitFrames)
			{
				step = targetFullscreen ? Step::EnterFullscreen : Step::Idle;
			}
			break;

		case Step::EnterFullscreen:
			if (!IsWindowFullscreen()) ToggleFullscreen();
			step = Step::WaitForFullscreen;
			waitFrames = 0;
			break;

		case Step::WaitForFullscreen:
			if (IsWindowFullscreen() || ++waitFrames >= kMaxWaitFrames) step = Step::Idle;
			break;
	}
}
