#include "platform.h"

#ifdef __EMSCRIPTEN__

#include <emscripten.h>

EM_JS_DEPS(gangrilla_storage, "$UTF8ToString,$FS");

EM_JS(void, LoadFromBrowser, (const char *path), {
	const name = UTF8ToString(path);
	try {
		const text = localStorage.getItem("gangrilla:" + name);
		if (text !== null) FS.writeFile(name, text);
	} catch (error) {
		console.warn("Could not load " + name, error);
	}
});

EM_JS(void, StoreInBrowser, (const char *path), {
	const name = UTF8ToString(path);
	try {
		localStorage.setItem("gangrilla:" + name, FS.readFile(name, {encoding: "utf8"}));
	} catch (error) {
		console.warn("Could not save " + name, error);
	}
});

void RestoreFile(const std::string &path) { LoadFromBrowser(path.c_str()); }
void PersistFile(const std::string &path) { StoreInBrowser(path.c_str()); }

#else

void RestoreFile(const std::string &) {}
void PersistFile(const std::string &) {}

#endif
