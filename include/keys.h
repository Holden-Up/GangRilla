#pragma once
// Keyboard key codes (raylib's) as the keybind settings see them.

#include <string>

// What to call a key on screen, e.g. "SPACE" or "Q". Empty if the key can't be bound.
std::string KeyName(int key);

// ESC (always "back"), F12 (raylib's screenshot key) and system keys can't be bound.
inline bool IsBindableKey(int key) { return !KeyName(key).empty(); }
