# Gaming_Hub - a program by TomSwb

## Description

#### Goal:

A small GTK4 window for my laptop screen while I game on the TV or projector. It opens when a game starts, shows what I care about during a session (system stats, headset, break timer, power), and acts as the break reminder of my Healthy Gaming Charter.

It is also a learning project: event-driven programming in C with GTK4, GLib/GObject, D-Bus and libpulse, all new to me.

> 🚧 **Work in progress.** Milestone 0 (research) and milestone 1 (the first window) done on 8 Nov 2026, milestone 2 (live stats) on 10 Nov: the window shows **RAM**, **CPU %**, **CPU temperature and fan**, **GPU frequency** and **battery / charger**, updated every second, at no measurable fps cost. Milestone 3 (the timer and healthy-gaming features) done on 19 Nov: session plan, countdown, Pause and End session, break screen, 20-20-20 eye cue, notifications and a bell, all values from a settings file and the plan page. Milestone 4 (auto-start and install) done on 20 Nov: `make install` puts the hub in the app menu, and through GameMode it opens when a game starts, shows a "Between Games" page when one closes (the session's countdown keeps running) and carries on when the next one starts. Milestone 5 (headset) done on 22 Nov: the Xbox Wireless Headset's volume and mic, each with a slider and a Mute button, kept in sync with GNOME's menu and the volume keys, and following the headset when it's turned off and on. Milestone 6 (power and sound) done on 22 Nov: the power profile is shown and switched with three buttons (in sync with GNOME), alerts when the charger comes out or the battery reaches 25 % during a session, and a **Sound** section that follows what I'm listening on (headset, speakers or projector): a button per output to switch it, the mic moving with it, the volume and mic sliders on the current devices, and a Bluetooth headset's battery beside the title. Now: milestone 7, the game library (step 1, the look by hand, done 22 Nov; steps 2–5 done 23 Nov: the game object, the library page, a KeyValues parser, and my 41 Steam games read from Steam's own files; see [`docs/library.md`](docs/library.md)), and the styling step when the palette arrives.

**Milestone 2 (10 Nov):** the first working prototype, every stat live and refreshed once a second.

<img src="assets/historic/first_working_prototype.png" alt="Gaming Hub window showing RAM, CPU, temperature and fan, GPU frequency and battery" width="300">

**Milestone 3 (19 Nov):** the timer. Plan a session, play with a countdown, get a break screen, a 20-20-20 eye cue, and notifications with a bell; the stats stay under every page.

| Plan | Playing | Eye cue | Break |
| --- | --- | --- | --- |
| <img src="assets/historic/timer_done/planning_page.png" alt="Plan page: Pop-ups and Sound checkboxes, session length, break interval and wind-down fields, an alarm icon and Start" width="200"> | <img src="assets/historic/timer_done/timer_running.png" alt="Session page: countdown 1:59:59, controller icon, Pause and End Session" width="200"> | <img src="assets/historic/timer_done/eye_cue.png" alt="Session page with the eye cue: Look at something 6m away for 20 seconds" width="200"> | <img src="assets/historic/timer_done/break_page.png" alt="Break page: Stand, Roll neck and shoulder, Drink water icons and a Done button" width="200"> |

**Milestones 5–6 (22 Nov):** the Sound section (output buttons, volume and mic of the current devices) and the power profile buttons.

<img src="assets/historic/headset_power_done/image.png" alt="Gaming Hub plan page: the Sound title, Speaker and Xbox Wireless Headset buttons, volume and mic sliders with Mute, the power profile buttons and the stats" width="300">

**Milestone 7, step 12 (28 Nov):** the library's grid, next to the list (List / Grid switch, Refresh on the right). Simple tiles for now: the source icon, the name and the platform; covers come next.

| Steam games (one selected) | Disc dumps (PS2) |
| --- | --- |
| <img src="assets/historic/library_done/first_grid_view_2.png" alt="Grid view: Steam icon tiles for Sonic Rumble Party (selected), Assassin's Creed II, Assassin's Creed Brotherhood and Trackmania, each with its name and Steam" width="300"> | <img src="assets/historic/library_done/first_grid_view.png" alt="Grid view: controller icon tiles for Asterix & Obelix XXL, 007 - Agent Under Fire, 007 - Nightfire, 007 - Everything or Nothing, I-Ninja, Burnout Revenge, Rayman Revolution and Asterix & Obelix XXL 2, each with its name and PS2" width="300"> |

**Milestone 7, step 17 (28 Nov):** covers. Each game's own cover in its tile (Steam's images, and the covers Dolphin, PrimeHack and PCSX2 download), fitted without stretching and loaded once; a game without one shows my wife's controller, which is also the hub's app icon now.

<img src="assets/historic/library_done/covers_showing.png" alt="Grid view with covers: Ori and the Blind Forest, Shadow of the Tomb Raider, Assassin's Creed, Sniper Elite 3, Batman Arkham City and more Steam games; at the bottom the GameCube games, SSX 3 with its cover and 007 and Spider-Man (no cover) with the controller icon" width="600">

**Milestone 7, step 15 (28 Nov):** "Add a game…" for games the scanners can't find. A small dialog (name, command, platform, cover with a file picker) checks what I typed, saves the game in the library file and lists it with the others; it starts like an emulator game. Jak and Daxter, Jak II and Jak 3 (OpenGOAL) are in.

<img src="assets/historic/library_done/first_add_game_window.png" alt="The Add a game dialog titled Game not showing? Add it manually, with Name, Command, Platform and Cover fields showing their grey hints, and Cancel and Add buttons" width="400">

**Milestone 7, step 13 (29 Nov):** search, filters and A–Z. A second row with a search box (typing anywhere on the page goes there; case and accents ignored), Platform, Source and State drop-downs and Reset filters; every game sorted A–Z. The search and the filters are remembered, and the list follows drives being plugged in and out.

<img src="assets/historic/library_done/filters_done.png" alt="Grid view with the new second row: a Search games box, All platforms, All sources (open, showing All sources, Steam, Emulator, Manual), All states and Reset filters; the games A–Z: 007 - Agent Under Fire selected, 007 - Bons Baisers de Russie with the controller placeholder, 007 - Everything or Nothing, 007 - Nightfire, then the Assassin's Creed games" width="500">

**Milestone 7, step 14 (29 Nov):** Hide and Show hidden. A Not installed game I don't want to see can be hidden (it stays in the library file, so a reinstall doesn't lose anything); Show hidden brings hidden games back, dimmed and marked "Hidden", where the same button unhides them. A hidden game that is installed again comes back by itself.

<img src="assets/historic/library_done/hidden_button_in.png" alt="Grid view with the second row ending in Reset filters, a greyed-out Hide button and an unticked Show hidden check box; Sonic Adventure 2, Sonic and All-Stars Racing Transformed, Sonic Heroes and Sonic Rumble Party (selected) with their covers" width="500">

**Milestone 7, step 16a (29 Nov):** the Edit game dialog. "Edit game…" next to "Add a game…" opens the selected game: a fixed name, its universe and series (with a Pick… list of the names already used, so spelling stays the same), the release year and two tags (Crossover, Local multiplayer), saved in the library file. Manual games also get their command, platform and cover, and a Remove button that asks for a second click. Enter saves, and problems show in red. Step 16b groups the library by these.

<img src="assets/branding/icons/edit_game.png" alt="The Edit game dialog for Jak and Daxter - The Precursor Legacy: Name filled, Universe and Series empty with their grey hints and a Pick… drop-down each, Year empty, Tags with Crossover and Local multiplayer check boxes, then Command, Platform OpenGOAL and Cover with Choose…; Remove in red, Cancel and Save in blue" width="400">

**Milestone 7, step 16b (29 Nov):** grouping. The library is grouped by universe → series → "Other … games" → Standalone, with a bold header above each group in the list (series in release order); a third row has **Group by** (Universe → series, Platform, Source, None) and two new filters, **Universe** and **Tag** (Crossover, Local multiplayer), all remembered. The grid keeps the same order without headers.

<img src="assets/historic/library_done/universe_serie_grouping.png" alt="List view grouped by Universe → series: a third row with Group by, All universes and All tags; bold headers Assassin's Creed (four games), Asterix & Obelix (three), Burnout (two), DC · Batman: Arkham (three), Other DC games (Justice League Heroes) and Jak & Daxter (four), each game with its platform on the right" width="500">

**Milestone 7, extra (29 Nov):** list thumbnails. Every list row starts with the game's wide image (Steam's own headers, and SteamGridDB banners fetched once for my disc dumps and the Jak games), then the name with the platform under it; long names end with "…". The two GameCube discs without box art got theirs, so all 77 games have a cover, and the library's buttons and filters wrap onto more lines in a narrow window.

#### Brief overview:

The window is snapped to one half of the laptop screen (Super+Left/Right), next to the YouTube Music app on the other half.

| Panel | Shows / does | Data source |
| --- | --- | --- |
| Stats | CPU % and frequency, GPU frequency and busy %, temperatures, RAM, battery and charger | `/proc`, `/sys/class/drm`, `/sys/class/hwmon`, `/sys/class/power_supply` |
| Sound | Volume and mute of the output and the mic (milestone 5); a button per output to switch what I'm listening on, the mic following it, a Bluetooth headset's battery (milestone 6) | PipeWire through libpulse; battery from BlueZ over D-Bus |
| Timer | Session plan, breaks, wind-down warning, 20-20-20 eye cue, pause button | GLib timers, GtkMediaFile, GNotification |
| Power | Power Saver / Balanced / Performance buttons; alerts when unplugged or at 25 % during a session | power-profiles D-Bus API (tuned-ppd); charger and battery from `/sys` |
| Library | All my games (Steam, GOG/Epic through Heroic, emulators) in one list, started from the hub | Steam `appmanifest_*.acf`, Heroic's library JSON, ROM folders |
| Temp graph (v2) | Temperature over the whole session | GtkDrawingArea + Cairo |
| FPS (stretch, v2) | Frame rate and frame time | MangoHud's log, if it can be read live |

**Starts and stops by itself:** every game launches through `gamemoderun`, and GameMode's `[custom] start=` / `end=` hooks run the hub. It is single-instance (GtkApplication), so the end hook just tells the running window to close the session. Emulators get `gamemoderun` added once to their app shortcut, so they open the hub too.

**Rule: the hub must not cost fps.** Iris Xe shares one power budget between CPU and GPU, so the hub refreshes once a second, redraws only what changed and has no animations. Checked at milestone 2 and at the end.

Code layout and how each part works: see [Documentation](#documentation).

## Instructions

Linux with GTK4's development package (and, from milestone 5, the PulseAudio client library; PipeWire speaks its API):

```bash
# Fedora
sudo dnf install gtk4-devel pulseaudio-libs-devel
# Debian / Ubuntu
sudo apt install libgtk-4-dev libpulse-dev

make
./gaming_hub
```

**Install** (for your user only, no root): `make install` builds the hub, copies it to `~/.local/bin/gaming_hub` and writes `~/.local/share/applications/ch.bitminded.GamingHub.desktop`, so the hub is in the app menu and can be started as `gaming_hub`. `make uninstall` removes exactly those two files. Another location: `make install PREFIX=/some/where`. A running GNOME may keep showing an older menu entry until you log out and back in.

**Command line:**

| Command | What it does |
| --- | --- |
| `gaming_hub` | opens the hub, or brings the open one to the front (one instance only) |
| `gaming_hub --start` | a game started: opens the hub (on the plan page) or brings it forward; a session that is between games carries on |
| `gaming_hub --end` | a game closed: a running session goes to the "Between Games" page, its countdown keeps running; opens nothing if the hub isn't running |
| `gaming_hub --help` | lists the options |

The Makefile gets GTK's compiler and linker flags from `pkg-config`, so it builds on any distribution without editing paths.

**Editor support:** `make` also writes `compile_flags.txt` (one flag per line, from the same `pkg-config` output) so clangd finds GTK's headers. It is generated for each machine and not tracked in git.

**Settings (optional):** the timer works with built-in defaults. To change them, create `~/.config/gaming_hub/settings.ini`; any key you leave out keeps its default:

```ini
# Gaming Hub timer settings
[timer]
session_minutes=120
wind_down_minutes=10
break_every_minutes=50
eye_every_minutes=20
eye_seconds=20
popups=true
sound=true
```

The file is read when the window opens; no rebuild needed. It only decides what the plan page shows at first: session length, break interval, wind-down and the two checkboxes can be changed there for each session. Numbers must be whole numbers above 0; `popups` and `sound` take `true` or `false`, **lowercase** (`TRUE` is an invalid value for GLib). A missing, broken or invalid key gives one line on the terminal and its default is used.

**Emulator games (optional):** the library lists your Steam games by itself. To add games from emulators, copy [`platforms.example.ini`](platforms.example.ini) to `~/.config/gaming_hub/platforms.ini` and change the folders and commands to yours: one section per platform, every file in its `folder` with one of its `extensions` becomes a game (`~/` = your home folder). Without the file the hub shows only Steam games, silently; a section missing `folder=` or `extensions=` gives one line on the terminal and is skipped. Read when the window opens.

**Headset:** the hub looks for the sound output and mic whose description is exactly `Xbox Wireless Headset` (`HUB_HEADSET_NAME` in `includes/defaults.h`). For another headset, put the name `pactl list sinks | grep Description` shows for it there and rebuild. Without it (or with no sound server), the headset section says "No device found" and its controls stay greyed out. After pulling a new version, run `make install` again so the installed copy is up to date.

**Notifications need the `.desktop` file** that `make install` writes: GNOME only shows notifications from apps it can match to a `.desktop` file named after the app id, so a hub run from the repo without installing shows none. With Do Not Disturb on, GNOME shows no banners at all (they go to the message list); the bell still rings.

Packaging (Flatpak or RPM) is a later idea.

## Hook it to your games

The hub opens and follows your games through [GameMode](https://github.com/FeralInteractive/gamemode) (`sudo dnf install gamemode` on Fedora, `sudo apt install gamemode` on Debian / Ubuntu). GameMode switches on when a game started through `gamemoderun` runs, and can run a command when the first game starts and when the last one closes.

**1. Install the hub** with `make install` (see above), so GameMode finds it as `gaming_hub`. Check that GameMode's service sees `~/.local/bin`: `systemctl --user show-environment | grep '^PATH='`; if it doesn't, use the full path `~/.local/bin/gaming_hub` (written out, e.g. `/home/you/.local/bin/gaming_hub`) in the lines below.

**2. Add the two lines** to `~/.config/gamemode.ini` (create the file if it doesn't exist):

```ini
[custom]
start=gaming_hub --start > /dev/null 2>&1 &
end=gaming_hub --end
```

Copy the `start=` line exactly: GameMode waits for its commands (and kills them after 10 s), so the hub must go to the background (`&`) **and** give back GameMode's output (`> /dev/null 2>&1`), or every game starts 10 seconds late and the hub is closed. Why: [`docs/auto-start.md`](docs/auto-start.md), step 3.

**3. Start your games through GameMode:**

| Launcher | How |
| --- | --- |
| Steam | per game: Properties → General → Launch options: `gamemoderun %command%` (with MangoHud: `mangohud gamemoderun %command%`). Steam has no setting for all games at once. |
| Heroic (GOG, Epic) | per game: its settings, the GameMode switch |
| Lutris | the "Enable Feral GameMode" switch in the system options |
| Emulators and other apps | copy the app's `.desktop` file into `~/.local/share/applications/` (same name: your copy overrides the system one, the system file stays untouched) and put `gamemoderun ` in front of its `Exec=` line. Flatpak apps' files are in `/var/lib/flatpak/exports/share/applications/` (or `~/.local/share/flatpak/exports/share/applications/`). Skip files with `DBusActivatable=true`: GNOME ignores their `Exec=` line. |

Tested on Fedora 44 with GameMode 1.8.2: Steam games, the Flatpaks of Dolphin, PrimeHack, PCSX2, PPSSPP, RetroArch, RMG and mGBA (`gamemoderun flatpak run …` works: GameMode switches on and off with the emulator), and the OpenGOAL launcher (an AppImage). With an emulator or a launcher, the "game" is the emulator: the hub sees it close when you quit the emulator, not a game inside it.

**What happens:**

| Moment | Hub |
| --- | --- |
| A game starts, hub not running | opens on the plan page |
| A game closes during a session | "Between Games" page; the session's countdown keeps running |
| The next game starts | back to the playing page, same session |
| End session, or the planned time is up | the session ends |

On Wayland an app can't choose its screen: GNOME opens the hub where the pointer or the focused window is. Move it with Super+Shift+←/→, snap it with Super+←/→.

## Milestones

Each one is usable on its own. Full plan: [`docs/gaming-hub/game-dashboard.md`](https://github.com/TomSwb/set_up/blob/main/docs/gaming-hub/game-dashboard.md) in my set_up repo.

- [x] 0. Research (no code): headset battery, MangoHud logging (8 Nov, see `docs/research.md`)
- [x] 1. Hello window: GtkApplication, main loop, signals, GObject basics (8 Nov)
- [x] 2. Live stats from `/proc` and `/sys` + fps-cost check (8–10 Nov)
- [x] 3. Timer and healthy-gaming features, settings file (10–19 Nov)
- [x] 4. Auto-start with GameMode, single instance, `--start` / `--end`, between games; `make install` (app menu entry) and a guide to hook it to Steam, Heroic, Lutris and emulators (20 Nov)
- [x] 5. Headset volume and mic with libpulse: sliders and Mute for both, in sync with GNOME, follows the headset off / on (21–22 Nov)
- [x] 6. Power profile over D-Bus, battery alerts, the Sound section (output buttons, sliders on the default devices, headset battery from BlueZ) (22 Nov)
- [ ] 7. Game library + launcher: Steam, GOG/Epic (Heroic) and emulator games in one list, started from the hub (in progress: Steam and emulator games listed with clean names; step 8 done 27 Nov: games picked from the list and started by the hub, Steam and emulators, the between-games page is now the library, rescan + Refresh; step 9 done 28 Nov: the hub's own library file remembers every game it has seen, so uninstalled games and games on an unplugged drive stay listed; step 10 done 28 Nov: each game is Ready, Drive not connected ("Plug in Steam2TB", dimmed) or Not installed (dimmed), only Ready games start, and the states follow drives being plugged in and out live; step 12 done 28 Nov: a List / Grid switch, the grid with simple tiles on the same games, the last view remembered in `settings.ini`, and the selected game kept when coming back to the library; step 17 done 28 Nov: covers in the grid for 72 of 74 games, the controller as placeholder and app icon; step 15 done 28 Nov: "Add a game…", a dialog for games the scanners can't find, with the three Jak games added; step 13 done 29 Nov: a search box, Platform / Source / State filters and Reset, all games A–Z, the search and filters remembered; step 14 done 29 Nov: Hide for Not installed games, Show hidden, and hidden games coming back by themselves when installed again; step 16a done 29 Nov: the Edit game dialog for name, universe, series, year and tags, plus command, platform, cover and Remove for manual games; step 16b done 29 Nov: grouping by universe → series with headers in the list, Group by, Universe and Tag filters)
- [ ] 8. Temperature graph with Cairo (moved to v2 on 28 Nov 2026)
- [ ] 9. FPS from MangoHud (stretch, moved to v2 on 28 Nov 2026)

Dropped 20 Nov 2026: the old milestone 7 (session log, game notes, stop ritual, monthly review); only a silent session log for the library's play history stayed, inside milestone 7, and moved to v2 on 28 Nov 2026. The milestones after it were renumbered (old 8–10 are now 7–9; commits and docs before 20 Nov use the old numbers).

## Documentation

| File | What it covers |
| --- | --- |
| [`docs/files.md`](docs/files.md) | What each source file, header and folder does |
| [`docs/research.md`](docs/research.md) | Milestone 0: what I tested by hand before coding (headset battery, MangoHud) |
| [`docs/basics.md`](docs/basics.md) | Milestone 1: app id, how the program runs (main loop, callbacks), who frees what |
| [`docs/live-stats.md`](docs/live-stats.md) | Milestone 2: the tick, reading `/proc` and `/sys`, finding devices by name, fps-cost check |
| [`docs/timer.md`](docs/timer.md) | Milestone 3: settings file, countdown and states, pages, eye cue, notifications, plan page |
| [`docs/auto-start.md`](docs/auto-start.md) | Milestone 4: single instance, `--start` / `--end`, starting with GameMode, `make install`, between games, emulators |
| [`docs/headset.md`](docs/headset.md) | Milestone 5: how PipeWire shows the headset, libpulse in the main loop, finding the headset, sliders and Mute, events, no echo |
| [`docs/power.md`](docs/power.md) | Milestone 6, steps 1–4: tuned-ppd and UPower by hand, the `GDBusProxy`, profile buttons and `Properties.Set`, battery alerts |
| [`docs/bluez.md`](docs/bluez.md) | Milestone 6, step 5: the headset line, BlueZ's object manager, the default output's Bluetooth address from libpulse |
| [`docs/sound.md`](docs/sound.md) | Milestone 6, steps 6–7: sliders on the default output and input, output buttons, the mic following, rebuilding when devices come and go |
| [`docs/library.md`](docs/library.md) | Milestone 7: the steps, and what I found by hand (Steam's library files, my dumps' names and disc headers, where the covers are, emulator flags); step 8, launching games and the session loop; step 9, the hub's library file; step 10, the three states and live drives; step 12, the grid and the list / grid switch; step 17, covers; step 15, adding a game by hand; step 13, search, filters and A–Z; step 14, Hide + Show hidden; step 16a, the Edit game dialog; step 16b, grouping, headers and Group by |

## Resources

#### Docs:

* [GTK4](https://docs.gtk.org/gtk4/), [GLib](https://docs.gtk.org/glib/), [GIO](https://docs.gtk.org/gio/) (GApplication, GDBus, GNotification)
* [libpulse API](https://freedesktop.org/software/pulseaudio/doxygen/)
* [power-profiles-daemon D-Bus API](https://gitlab.freedesktop.org/upower/power-profiles-daemon), [UPower](https://upower.freedesktop.org/docs/)
* [MangoHud](https://github.com/flightlessmango/MangoHud) (logging options)
* `man 5 proc`, kernel docs for `/sys/class/hwmon` and `/sys/class/power_supply`

#### Editor:

* `VSCodium`: Used to avoid Microsoft telemetry and AI-integrated temptations.

### AI:

⚠️ Disclaimer: I only ask for actual answers/solutions when I realise that I am missing theoretical knowledge.

e.g.: a new syntax or a new concept I had not explored previously.

I always write my code to the best of my abilities first.

My AI agents are set to guide me with questions as per the 42 pedagogical philosophy.

I use VSCodium on purpose to not have AI integration. This means that, except for my copy-pastes into chats for some reviews, AI does not see my code, and AI will never write my code - I do not copy-paste from AI into my code.

`Claude:`

1. Teacher: explains the new concepts of each milestone (GTK4, GLib, GObject, D-Bus, libpulse) and points me to the docs, with hints and small examples on other cases, never finished code.
2. Peer reviewer: reviews the code I paste like a 42 correction (bugs, leaks, GObject references, error handling) and asks questions that lead me to the fix.
3. Documentation: writes and keeps up to date this README and the plan in my set_up repo. The code is all mine.

`History:` on 19 Nov 2026 the commit messages were reworded with Claude into one consistent style (`Area: Do something`). Only the messages changed: the code, authors and dates of every commit are the originals.
