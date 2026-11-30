#pragma once
// What differs in the browser (WebAssembly) build.

#include <string>

#ifdef __EMSCRIPTEN__
constexpr bool kWebBuild = true;
#else
constexpr bool kWebBuild = false;
#endif

// A web page forgets its files when it closes, so the web build also keeps the ones the game writes
// in the browser's storage. Both do nothing in other builds.
void RestoreFile(const std::string &path); // call before reading
void PersistFile(const std::string &path); // call after writing
