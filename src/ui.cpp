#include "ui.h"

#include <cmath>
#include <string>

Input ReadInput()
{
	Input in;
	in.mouse = GetMousePosition();
	in.clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
	in.escape = IsKeyPressed(KEY_ESCAPE);
	for (int key = GetKeyPressed(); key != 0; key = GetKeyPressed()) in.pressed.push_back(key);
	for (int key = KEY_SPACE; key <= KEY_KB_MENU; key++)
	{
		if (IsKeyDown(key)) in.down.push_back(key);
	}
	return in;
}

namespace ui
{
	static const Color kText = {235, 238, 245, 255};
	static const Color kButton = {45, 55, 75, 255};
	static const Color kButtonHover = {75, 100, 150, 255};
	static const Color kBorder = {120, 135, 170, 255};

	void DrawCenteredText(const char *text, Rectangle area, int fontSize, Color color)
	{
		int w = MeasureText(text, fontSize);
		DrawText(text, (int)(area.x + (area.width - w) / 2), (int)(area.y + (area.height - fontSize) / 2), fontSize, color);
	}

	void DrawWrappedText(const char *text, Rectangle area, int fontSize, Color color)
	{
		const std::string all = text;
		std::string line;
		float y = area.y;
		auto flush = [&] {
			DrawCenteredText(line.c_str(), {area.x, y, area.width, (float)fontSize}, fontSize, color);
			y += fontSize * 1.35f;
			line.clear();
		};

		size_t start = 0;
		while (start < all.size())
		{
			size_t end = all.find(' ', start);
			if (end == std::string::npos) end = all.size();
			const std::string word = all.substr(start, end - start);
			const std::string longer = line.empty() ? word : line + " " + word;
			if (!line.empty() && MeasureText(longer.c_str(), fontSize) > area.width)
			{
				flush();
				line = word;
			}
			else line = longer;
			start = end + 1;
		}
		if (!line.empty()) flush();
	}

	void DrawOutlinedText(Font font, const char *text, Rectangle area, float fontSize, float spacing,
	                      float thickness, Color fill, Color outline)
	{
		const Vector2 extent = MeasureTextEx(font, text, fontSize, spacing);
		const Vector2 at = {area.x + (area.width - extent.x) / 2, area.y + (area.height - extent.y) / 2};

		// The outline is the same text stamped in a ring around the real position.
		const int stamps = 24;
		for (int i = 0; i < stamps; i++)
		{
			const float angle = 2.0f * PI * i / stamps;
			const Vector2 p = {at.x + std::cos(angle) * thickness, at.y + std::sin(angle) * thickness};
			DrawTextEx(font, text, p, fontSize, spacing, outline);
		}
		DrawTextEx(font, text, at, fontSize, spacing, fill);
	}

	void DrawButton(Rectangle r, const char *label, bool hovered, int fontSize)
	{
		DrawRectangleRec(r, hovered ? kButtonHover : kButton);
		DrawRectangleLinesEx(r, 2, kBorder);
		DrawCenteredText(label, r, fontSize, kText);
	}

	void DrawCheckbox(Rectangle r, const char *label, bool checked, bool hovered, int fontSize)
	{
		if (hovered) DrawRectangleRec(r, Color{255, 255, 255, 20});

		float box = r.height * 0.6f;
		Rectangle boxRect = {r.x + r.width - box - r.height * 0.2f, r.y + (r.height - box) / 2, box, box};
		DrawRectangleRec(boxRect, kButton);
		DrawRectangleLinesEx(boxRect, 2, kBorder);
		if (checked)
		{
			float pad = box * 0.2f;
			DrawRectangle((int)(boxRect.x + pad), (int)(boxRect.y + pad), (int)(box - 2 * pad), (int)(box - 2 * pad), kText);
		}

		DrawText(label, (int)r.x, (int)(r.y + (r.height - fontSize) / 2), fontSize, kText);
	}
}
