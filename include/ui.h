#pragma once
// Tiny immediate-mode UI helpers. Update logic and drawing are kept separate so the logic
// can be driven by injected input.

#include "raylib.h"

#include <algorithm>
#include <vector>

// One frame of player input. Real input comes from ReadInput(); tests build their own.
struct Input
{
	Vector2 mouse{0, 0};
	bool clicked = false; // left mouse button went down this frame
	bool escape = false;  // Escape went down this frame
	std::vector<int> pressed; // keys that went down this frame
	std::vector<int> down;    // keys being held

	bool Pressed(int key) const { return std::find(pressed.begin(), pressed.end(), key) != pressed.end(); }
	bool Down(int key) const { return std::find(down.begin(), down.end(), key) != down.end(); }
};

Input ReadInput();

namespace ui
{
	// Everything is laid out for a 720p-tall window and scaled by this.
	inline float Scale(int screenHeight) { return screenHeight / 720.0f; }

	inline bool Hit(Rectangle r, Vector2 p)
	{
		return p.x >= r.x && p.x < r.x + r.width && p.y >= r.y && p.y < r.y + r.height;
	}

	void DrawCenteredText(const char *text, Rectangle area, int fontSize, Color color);
	// Word-wraps to the area's width, centring each line. Starts at the top of the area.
	void DrawWrappedText(const char *text, Rectangle area, int fontSize, Color color);
	// Text centred in the area, in any font, with an outline around the letters.
	void DrawOutlinedText(Font font, const char *text, Rectangle area, float fontSize, float spacing,
	                      float thickness, Color fill, Color outline);
	void DrawButton(Rectangle r, const char *label, bool hovered, int fontSize);
	void DrawCheckbox(Rectangle r, const char *label, bool checked, bool hovered, int fontSize);
}
