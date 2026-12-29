# Gaming Hub Mobile (plan)

> **Moved on 23 Dec 2026.** The app has its own repo ([`gaming_hub_mobile`](https://github.com/TomSwb/gaming_hub_mobile)) and the plan continues there. This page is the first version, from 19 Dec, kept as a record.

An Android version of the hub for my emulation games only: the library and the launcher, in my wife's look, on a phone in a telescopic controller. **Planned 19 Dec 2026, not started.** Back to the [README](../README.md).

## What it is, and what it isn't

**In v1:**
- The library: my dumps (GBA, NES, SNES, N64, PSP, PS2, GameCube, Wii) from folders on the phone, in a list or a grid with covers, with search.
- The launcher: picking a game opens it in the right emulator.
- The look: my wife's palette and icons, an app icon.

**Not in v1 (decided 19 Dec):**
- **No session timer or breaks.** The healthy-gaming features stay on the laptop hub.
- **No live stats.** Android blocks apps from most of `/proc` and `/sys`. Battery level is possible, but it's not needed: the phone shows it already.
- **No sound or power sections, no GameMode, no MangoHud.** They're Linux-only.
- **No Steam games.** The phone is for emulation only.

**Later ideas (not planned yet):** edit dialog, hide, grouping by universe → series (as in the laptop library), a library file that remembers edits.

**Rule (the phone's version of "must not cost fps"):** the app does nothing while a game runs. No background service, no timers, nothing polling. Once the emulator is in front, the hub is asleep.

## Devices

- **Now, for learning and testing: the Huawei nova 5T** (YAL-L21, Kirin 980, Android 10 = API level 29). It's good enough to build and test the app, and to play everything up to PSP.
- **Later: a Snapdragon phone** for PS2, GameCube and Wii (looked at on 19 Dec: Poco F8 Pro 512 GB + GameSir X5s from Galaxus). The app needs no change when I switch phones.
- So the app targets **API 29 and newer** (`minSdk = 29`), to run on both.

## Tools

- **Kotlin** (the language) and **Jetpack Compose** (the UI toolkit: the UI is written as functions, no XML layouts). Both new to me.
- **Android Studio** on Fedora (Flatpak from Flathub, or JetBrains' download). It brings Gradle (the build system), the Android SDK and `adb`.
- **Testing on the real phone over USB** (`adb`), not Android Studio's phone emulator: it's heavy on the ThinkPad's Iris Xe, and the real phone shows the real controller and the real emulators.
- **No Play Store.** I install my own APK on my own phone; no account, no fee.
- **I write all the code**, as with the laptop hub. Claude explains, points to the docs and reviews like a 42 correction.

## Open decisions (step 0)

| # | Question | Options | Leaning |
| --- | --- | --- | --- |
| 1 | Where does the code live? | (A) a new repo, e.g. `TomSwb/gaming_hub_mobile`; (B) an `android/` folder in this repo | (A): a Gradle project and a Makefile project don't share code, and each README stays simple. This plan can stay here or move. |
| 2 | Application id | e.g. `ch.bitminded.gaminghub.mobile` | Same domain as the laptop hub (`ch.bitminded.GamingHub`). Android ids are usually all lowercase. Like the laptop's, it never changes once chosen. |
| 3 | Where the games live on the phone | e.g. `Emulation/roms/<platform>/` on internal storage | The same layout as on the laptop (`~/Emulation/roms/gc` …), so copying is one folder. |
| 4 | How the platforms are described | (A) a `platforms.ini` in the Emulation folder, the laptop's format plus an Android launch line; (B) built into the app | (A): reuses what I know, and adding an emulator needs no rebuild. |

## The steps

| # | Step | What I learn | Estimate |
| --- | --- | --- | --- |
| 0 | Decisions above (no code) | | ~0.5 h |
| 1 | Set up: Android Studio, USB debugging on the nova 5T, the template app running on the phone | Gradle, the SDK, `adb`, how an Android project is laid out | 2–3 h |
| 2 | Kotlin basics, outside Android (small exercises) | `val` / `var`, types, null safety (`?`, `?.`, `?:`), functions and lambdas, `data class`, lists and `map` / `filter` | 4–6 h |
| 3 | Compose basics: one screen, a list of made-up games | composable functions, state (`remember`, `mutableStateOf`), recomposition, `LazyColumn` | 3–4 h |
| 4 | Look by hand (no code): the phone's folders, the emulators installed, and how each one accepts "open this game" from another app, tested with `adb shell am start` | intents, activities, package names | 1–2 h |
| 5 | Folder access: the user picks the Emulation folder once, the app keeps the permission | Android's storage rules (scoped storage), the Storage Access Framework, `content://` URIs vs file paths | 2–3 h |
| 6 | The platforms file and the scan: every file with a platform's extensions becomes a game | reading a file through a URI, parsing (same idea as the laptop hub's step 6) | 2–3 h |
| 7 | Names from file names: `Title (Region) [ID].ext`, the same rules as the laptop hub's step 7 | strings and `Regex` in Kotlin | 1 h |
| 8 | List + grid with a toggle, covers from a folder (`%i` pattern, as on the laptop) | `LazyVerticalGrid`, loading images (probably the Coil library), keeping the selection | 3–4 h |
| 9 | Launch: picking a game opens it in its emulator | building an intent per platform, passing the file (URI permission), errors when the emulator is missing | 3–6 h |
| 10 | Search + platform filter | state hoisting, filtering a list | 1–2 h |
| 11 | Controller navigation: the whole app usable with the X5s (D-pad moves, A opens, B goes back) | focus in Compose, key events | 2–3 h |
| 12 | The look: my wife's five colours as the app's theme, her icons, an app icon | Material theme, resources, adaptive icons | 2–3 h |
| 13 | Wrap-up: release APK installed on the phone, check that nothing runs in the background while playing, README for the app | build types, signing my own APK | 1–2 h |

**Total: about 28–43 h.** The first three steps are mostly learning; from step 5 on it's like the laptop library again.

## Notes for the steps

- **Step 4 decides step 9.** Each emulator takes "open this game" differently: some open a plain file (a `VIEW` intent), some need their own activity name and an extra with the path, and some may not support it at all. Each one is tested by hand with `adb` before any code, as with the laptop library's step 1. Good references for the exact commands: the launch rules that the Android frontends ES-DE and Daijisho publish for each emulator.
- **Paths vs URIs (step 5).** Since Android 10, an app can't just read `/sdcard/…`. The user grants a folder through the system picker, and the app gets `content://` URIs, not paths. Some emulators want a URI, others a real path: step 4 shows which.
- **Knowing when a game ends.** Android doesn't let an app watch another app's process (unlike `g_subprocess_wait_async` on the laptop). The app only sees that it's back in front. That's enough without a timer: the library is simply there again.
- **Controls inside the games** are set in each emulator (mapping the X5s once per emulator), not in the hub.
- **PS2 emulator:** which one (NetherSX2, ARMSX2…) is decided when the Snapdragon phone arrives; the nova 5T is too weak for PS2 anyway.
