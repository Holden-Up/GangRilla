#pragma once
// Applies resolution / fullscreen changes to the window.
//
// raylib's SetWindowSize() only takes effect a frame or two later (the new size arrives via
// an OS event), and ToggleFullscreen() uses whatever size raylib currently believes in.
// Doing "resize, then fullscreen" in one call therefore races. This controller does it as a
// tiny state machine, advanced once per frame, so it is safe to request changes at any time -
// even in the middle of an earlier change.

class DisplayController
{
public:
	// Ask for a new display mode. Safe to call repeatedly; the latest request wins.
	void Request(int width, int height, bool fullscreen);

	// Call once per frame.
	void Update();

	// True while a requested change is still being applied.
	bool Busy() const { return step != Step::Idle; }

private:
	enum class Step { Idle, LeaveFullscreen, Resize, WaitForSize, EnterFullscreen, WaitForFullscreen };

	Step step = Step::Idle;
	int targetWidth = 0;
	int targetHeight = 0;
	bool targetFullscreen = false;
	int waitFrames = 0;
};
