#include "facts.h"

const std::vector<const char *> &MenuFacts()
{
	// Keep each one short: they are shown small, on at most two lines.
	static const std::vector<const char *> facts = {
		"No bananas were harmed!",
		"He is not waving at you.",
		"100% free-range gorillas!",
		"Clicking harder does nothing.",
		"Decoys are a bit... backwards.",
		"The boss skipped bulking season.",
		"All or Nothing: usually nothing.",
		"Gorillas can't read. We checked.",
		"Press R to deny everything.",
		"Your mouse wants a day off.",
		"Wrecking Ball: gorilla bowling!",
		"The Joker is just the Joker, baby!",
		"Missed? Blame the mouse.",
		"Hired Hunter works for peanuts.",
		"Now with 15 levels of regret!",
		"10 HP. Spend them wisely.",
		"Mud: nature's blindfold.",
		"Silverbacks hate this one click!",
		"Every 10th gorilla has opinions.",
		"Skinny gorillas, big problems.",
		"Ooh ooh aah aah! (rude)",
		"Space pauses. Gorillas don't care.",
		"Fat Finger is a lifestyle.",
		"Tranquilizers sold separately.",
		"A group of gorillas is a troop.",
		"This troop has zero chill.",
		"Level 5: the gorillas unionise.",
		"Aim small, miss small, cry less.",
		"Poker Face: they still cheat.",
		"Warning: contains rude gestures.",
	};
	return facts;
}
