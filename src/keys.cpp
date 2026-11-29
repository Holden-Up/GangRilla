#include "keys.h"

#include "raylib.h"

#include <cstring>

std::string KeyName(int key)
{
	// These codes are the characters themselves.
	if ((key >= KEY_A && key <= KEY_Z) || (key >= KEY_ZERO && key <= KEY_NINE)) return std::string(1, (char)key);
	if (key > 0 && key < 128 && std::strchr("',-./;=[\\]`", key)) return std::string(1, (char)key);

	if (key >= KEY_F1 && key <= KEY_F11) return "F" + std::to_string(key - KEY_F1 + 1);
	if (key >= KEY_KP_0 && key <= KEY_KP_9) return "NUM " + std::to_string(key - KEY_KP_0);

	switch (key)
	{
		case KEY_SPACE: return "SPACE";
		case KEY_TAB: return "TAB";
		case KEY_ENTER: return "ENTER";
		case KEY_BACKSPACE: return "BACKSPACE";
		case KEY_INSERT: return "INSERT";
		case KEY_DELETE: return "DELETE";
		case KEY_HOME: return "HOME";
		case KEY_END: return "END";
		case KEY_PAGE_UP: return "PAGE UP";
		case KEY_PAGE_DOWN: return "PAGE DOWN";
		case KEY_UP: return "UP";
		case KEY_DOWN: return "DOWN";
		case KEY_LEFT: return "LEFT";
		case KEY_RIGHT: return "RIGHT";
		case KEY_CAPS_LOCK: return "CAPS LOCK";
		case KEY_LEFT_SHIFT: return "L SHIFT";
		case KEY_RIGHT_SHIFT: return "R SHIFT";
		case KEY_LEFT_CONTROL: return "L CTRL";
		case KEY_RIGHT_CONTROL: return "R CTRL";
		case KEY_LEFT_ALT: return "L ALT";
		case KEY_RIGHT_ALT: return "R ALT";
		case KEY_KP_DECIMAL: return "NUM .";
		case KEY_KP_DIVIDE: return "NUM /";
		case KEY_KP_MULTIPLY: return "NUM *";
		case KEY_KP_SUBTRACT: return "NUM -";
		case KEY_KP_ADD: return "NUM +";
		case KEY_KP_ENTER: return "NUM ENTER";
		default: return "";
	}
}
