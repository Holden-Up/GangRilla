# GangRilla

A clicking roguelite: clear 15 levels of gorillas, ending in a boss battle, and pick an upgrade
after each one.

## Running the game (Windows)

1. Open this repository's **Releases** page and download **GangRilla.zip** (not "Source code").
2. Extract the zip. Keep `GangRilla.exe` and the `resources` folder together.
3. Run **GangRilla.exe**.

If Windows shows a warning, click **More info**, then **Run anyway**.

## How to play

- Click the gorillas to defeat them all and clear the level.
- You start with 10 HP. A missed click costs 1 HP.
- If the level timer runs out, you lose 3 HP and the timer restarts.
- The run ends when your HP reaches 0. The end screen shows your clicks, time and upgrades.
- Between levels, click a card to select it, then press **Confirm**.
- From level 5 on you also pick a **challenge** that makes the gorillas harder. Challenges last the
  rest of the run and stack.
- Clicking a **Joker Gorilla** switches on another challenge for the rest of that level.
- Level 15 is the boss battle: every gorilla is slender, and one big boss needs many hits.
- Your fastest win is shown on the main menu and saved in
  `%LOCALAPPDATA%\GangRilla\best_time_15_levels.txt`. Pauses and pick screens don't count toward it.

## Controls

| Action | Key |
|---|---|
| Hit a gorilla | Left click or F |
| Pause | Space |
| View your upgrades and challenges | Hold Tab |
| Restart the run | R, then R again to confirm (Space goes back) |
| Back to menu (ends the run) | Esc |

You can change these keys (except Esc) under **Options > Keybinds**.

## Settings

Under **Options** you can set the resolution, fullscreen, sound, an FPS counter and an FPS limit.
**Options > Cursor** switches between your normal cursor, an arrow, a crosshair and a dot. The last
three can be resized and recoloured.
