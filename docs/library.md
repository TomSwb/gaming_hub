# The game library (milestone 7)

The hub's home screen: every game (Steam and my GameCube, Wii and PS2 dumps) in one list or grid, started from the hub. Built in 18 small steps (step 11 moved to v2, plus an extra), **done 29 Nov 2026** after ~34.5 h (estimate 36.5–54 h). Back to the [README](../README.md). Plan: [`game-dashboard.md`](https://github.com/TomSwb/set_up/blob/main/docs/gaming-hub/game-dashboard.md) and [`game-library.md`](https://github.com/TomSwb/set_up/blob/main/docs/gaming-hub/game-library.md) in my set_up repo.

## The steps (planned 22 Nov)

| # | Step | Estimate |
| --- | --- | --- |
| 1 | Look by hand (Steam files, ROM folders, a disc header, cover caches, libraries, emulator flags) | ~0.5 h |
| 2 | Game GObject (`HubGame`) | 3–4 h |
| 3 | Library page + list view with a few made-up games | 2–3 h |
| 4–5 | KeyValues parser, Steam source | 4–6 h |
| 6 | Emulator source: platforms file, ROM folders by extension | 3–4 h |
| 7 | Names from file names, disc header check | 1–2 h (done 24 Nov, ~1.2 h) |
| 8 | Launch and the session loop (`steam://`, emulators watched as a process); rescan when the library page is shown + a Refresh button (added 23 Nov; live folder watching is v2) | 4.5–7 h (done 27 Nov, ~5.3 h: 24 Nov ~2.4 h, 27 Nov ~2.9 h) |
| 9 | The hub's library file (`~/.local/share/gaming_hub/library.ini`) | 2–3 h (done 28 Nov, ~2.2 h) |
| 10 | Three states, live drives | 2–3 h (done 28 Nov, ~2.8 h) |
| 11 | ~~Silent session log + play history~~ | moved to v2 on 28 Nov (with the "recently played" sort) |
| 12 | Grid + toggle | 2 h (done 28 Nov, ~2.3 h, with keeping the selection after a rescan, added that day; + ~0.15 h fixing an older freeze) |
| 13 | Search, filters, A–Z sort (filters remembered + Reset added 29 Nov) | 1.5–2.5 h → 2–3 h (done 29 Nov, ~1.8 h) |
| 14 | Hide + Show hidden | 1–2 h (done 29 Nov, ~0.8 h) |
| 15 | Add manually (done right after step 17, decided 28 Nov 22:41; the numbers stay) | 2 h (done 28 Nov, ~1.3 h) |
| 16 | Grouping, Edit game dialog, group-by: split on 29 Nov into **16a** (data + Edit game dialog) and **16b** (grouping, section headers, Group by, new filters) | 4–7 h (done 29 Nov, ~4.4 h: 16a ~2.3 h for 2–3 h, 16b ~2.1 h for 2–4 h) |
| 16+ | Extra (added 29 Nov): wide thumbnails in the list rows (Steam headers, SteamGridDB art fetched once), the two missing covers, two-line rows, wrapping control rows | ~0.3 h → 1–1.5 h (done 29 Nov, ~1.2 h) |
| 17 | Covers (done right after step 12, decided 28 Nov; the numbers stay) | 2–3 h (done 28 Nov, ~1.6 h) |
| 18 | Wrap-up: fps check (`glmark2`), norm, CPU / RAM | ~0.5 h (done 29 Nov, ~0.4 h + the benchmark runs) |

## Step 1: look by hand (22 Nov, ~0.3 h)

### Steam

**Library folders:** `~/.local/share/Steam/steamapps/libraryfolders.vdf`, in Valve's **KeyValues** format: a quoted key followed by a quoted value or by a `{ … }` block, blocks inside blocks, whitespace (tabs) between tokens, nothing else.

```
"libraryfolders"
{
	"0"
	{
		"path"		"/home/tomswb/.local/share/Steam"
		"apps"
		{
			"228980"		"300308402"
		}
	}
	"1"
	{
		"path"		"/mnt/Steam2TB/SteamLibrary"
		...
```

- One numbered block per library; the hub only needs its `"path"`. Mine: the SSD (6 apps, all Steam tools), Steam2TB (41 games), and an empty `/var/tmp/SteamLibrary` (on the SSD, no apps). **Rule:** a library that is empty or whose folder is missing is skipped without an error.
- `<path>/steamapps/` holds one `appmanifest_<appid>.acf` per app listed in `"apps"` (checked: 6 + 41).

**A manifest** (`appmanifest_400.acf`, Portal) is one `"AppState"` block. What the hub uses, all at its first level:

| Key | Example | Use |
| --- | --- | --- |
| `appid` | `400` | `steam://rungameid/400` |
| `name` | `Portal` | the name; **trim it** (`"Sonic Adventure™ 2 "` ends with a space); `™` is UTF-8, fine for GTK |
| `installdir` | `Portal` | the game's folder: `<library path>/steamapps/common/<installdir>` (states, step 10) |
| `StateFlags` | `4` | bit flags, 4 = fully installed |
| `LastPlayed` | `1795264178` | Steam's last-played time (Unix seconds, `0` = never); possible bonus for the play history (v2) |
| `LastOwner` | `76561198310493486` or `0` | used to skip tools (below) |

The blocks inside (`InstalledDepots`, `UserConfig`, `MountedConfig`) are skipped, so the parser must skip a whole block, nested `{ }` included.

**Tools are not games (decided 22 Nov, option A):** no manifest key says "tool". `LastOwner` is `"0"` for the Steam Linux Runtimes (1.0, 2.0, 4.0) and Proton 11.0, but my account id for Steamworks Common Redistributables (`228980`) and Ubisoft Connect Services (`4099820`, needed by the Assassin's Creed and Splinter Cell games). **Rule:** skip a manifest when `LastOwner` is `"0"` **or** its `appid` is in a short skip list in `defaults.h`. New Proton and runtime versions are caught by the first test. Rejected: a skip list only (every new Proton needs an entry), showing everything and hiding by hand (Hide is only for Not installed games). The only file that really says "tool", `appcache/appinfo.vdf`, is binary.

**Update 16 Dec:** the `LastOwner` test is not reliable on its own. After a Steam update, Steam Linux Runtime 2.0 (soldier, `1391110`) and 4.0 (`4183110`) carried my account id in `LastOwner` and showed up in the library as games (1.0 scout, `1070560`, still had `"0"`). Both added to `HUB_STEAM_SKIP`. A rescan never removes entries from `library.ini`, so their two sections were deleted by hand (hub closed, backup first). If another tool appears (a runtime or Proton version): add its appid to the skip list, then delete its `[steam:<appid>]` section.

### My dumps

`~/Emulation/roms/gc` (4), `roms/wii` (6), `roms/ps2` (12): 22 games, all `.iso`, all named `Title (Region) [ID].iso`. Cases the name parser meets:

| Case | Example |
| --- | --- |
| Region with a comma | `Jak X (Europe, Australia) [SCES-53286].iso` |
| ` - ` subtitle, `&`, `.` | `Dragon Quest VIII - The Journey of the Cursed King`, `Asterix & Obelix XXL`, `New Super Mario Bros. Wii` |
| Title starting with digits | `007 - Nightfire` (sorts first A–Z) |
| ID with a dash | `[SLES-50539]` (PS2 serial), `[GLZF69]` (GameCube / Wii game ID) |

Read from the end: the last `[…]` is the ID, the `(…)` just before it is the region, everything before that is the title.

### The GameCube / Wii disc header

`xxd -l 128 <file>` on one disc of each:

| Offset | GameCube (`GLZF69`) | Wii (`RMGE01`) |
| --- | --- | --- |
| `0x00`, 6 bytes | game ID `GLZF69` | game ID `RMGE01` |
| `0x18`, 4 bytes | `00000000` | **`5D1C9EA3`** (Wii magic word) |
| `0x1C`, 4 bytes | **`C2339F3D`** (GameCube magic word) | `00000000` |
| `0x20` | `From Russia With Love` + `00` bytes | `SUPER MARIO GALAXY` + `00` bytes |

The header titles are worse than my file names: English on a French disc (and no `007 -`), all capitals on the Wii. **Decided 22 Nov (option A):** the **file name is the name source for every platform**; for GameCube / Wii the header is read as a check (the magic word says it's a real disc and which console) and its 6-byte ID is the fallback when a file name doesn't fit the pattern. Rejected: header titles (capitals, wrong language), or no header read at all.

### Covers

| Source | File | Size | Found |
| --- | --- | --- | --- |
| Steam | `~/.local/share/Steam/appcache/librarycache/<appid>/library_600x900.jpg`, else `library_capsule.jpg`, either directly in the folder **or one hash-named subfolder down** (Steam's newer layout) | 600 × 900 or 300 × 450 (2:3) | 41 / 41 |
| Dolphin | `~/.var/app/org.DolphinEmu.dolphin-emu/cache/dolphin-emu/GameCovers/<ID>.png` | 160 × 224 (5:7) | 8 / 10 (no GameTDB cover for the French `GLZF69`, `GSMF52`) |
| PCSX2 | `~/.var/app/net.pcsx2.PCSX2/config/PCSX2/covers/<serial>.jpg` | varies | 12 / 12 |

- Steam's other images: `header.jpg` / `library_header.jpg` (wide banner), `library_hero*.jpg` (backgrounds), `logo.png`, and a hash-named `.jpg` copy. Not used: the banner would need cropping.
- Dolphin downloads covers only with **Config → Interface → "Download Game Covers from GameTDB"** (switched on 22 Nov; the folder was empty before) and fetches them when the game list shows.
- PCSX2 has no source of its own: **Tools → Cover Downloader** with the community collection's address `https://raw.githubusercontent.com/xlenore/ps2-covers/main/covers/default/${serial}.jpg`, "Use Title File Names" left **unticked** (PCSX2 2.8 names covers by serial by default). Done 22 Nov.
- **Tiles 150–160 px wide** (decided 22 Nov), each cover fitted inside, not stretched (the sources have different shapes). No cover → the simple tile.

### Libraries and emulator flags

- `pkg-config --modversion`: **gtk4 4.22.5** (section headers need 4.12+; whether GtkGridView has them too: check at step 16), **gdk-pixbuf-2.0 2.44.4**, **gio-unix-2.0 2.88.4**. Nothing to install; json-glib only when Heroic comes.
- **Dolphin** (`--help`): `-e <file>` loads the file, `-b` runs without its window and needs `-e`. So `-b -e %f`.
- **PCSX2 2.8.2** (`-help`, one dash; `--help` prints nothing and exits 1): `-batch` exits when the game shuts down, `-fullscreen`, `--` ends the options so a file name with spaces stays one. So `-batch -fullscreen -- %f`. (`-nogui` would also hide the main window.)

## Step 2: the Game GObject (23 Nov, ~2.7 h)

`HubGame` is the shape of one game: the common format between the sources (Steam, ROMs, later Heroic) and GTK's list and grid. It has to be a GObject because GTK's model-based views (`GListStore`, `GtkListView` / `GtkGridView`) only hold GObjects; in return GTK gives scrolling, widget reuse (only visible tiles exist), section headers for the grouping, filters and sorting. Compare: a SQL table's schema (the struct), its rows (one object per game), its column names (the properties).

**Registered by hand (decided 23 Nov, option B).** The usual macros `G_DECLARE_FINAL_TYPE` / `G_DEFINE_TYPE` are calls outside any function, which norminette can't parse (it then checks nothing in the file), and `#define HUB_TYPE_GAME (hub_game_get_type())` fails its `PREPROC_CONSTANT` rule. So the hub writes what the macros would generate, with GLib's public functions. Rejected: the macros in two files kept as a documented norm exception (A), norminette skipped for the library (C).

| Piece | What | Where |
| --- | --- | --- |
| Types | `t_game_source` (`GAME_STEAM`, `GAME_EMULATOR`, `GAME_MANUAL`), `t_game_prop` (`GAME_PROP_NONE` = 0, unused, then one id per property, `GAME_PROP_COUNT`), `t_hub_game` (`GObject parent` **by value and first**, then the fields), `t_hub_game_class` (`GObjectClass parent_class`). The norm forbids struct declarations in a `.c` file, so the fields are public: no getters needed | `structs.h` |
| `hub_game_get_type` | `g_type_register_static_simple(G_TYPE_OBJECT, "HubGame", sizeof class, class_init, sizeof instance, init, 0)` inside `if (g_once_init_enter(&type_id))` … `g_once_init_leave(&type_id, result)`; `type_id` is a `static gsize` (zero by itself; norminette accepts it). The number changes every run, the name doesn't | `hub_game.c` |
| `class_init`, `init` | Written with the exact signatures GLib calls (`gpointer klass, gpointer data` / `GTypeInstance *instance, gpointer klass`), so they're passed **without casts** and the compiler checks them | `hub_game.c` |
| `finalize` | Frees the four strings, then **chains up**: `g_type_class_peek_parent(G_OBJECT_GET_CLASS(object))` gives GObject's class, whose `finalize` frees the object itself (no stored parent pointer: the norm forbids globals) | `hub_game.c` |
| Properties | `name`, `platform`, `id`, `path` (`g_param_spec_string`), `source` (`g_param_spec_int`, `GAME_STEAM`–`GAME_MANUAL`, default `GAME_MANUAL`: an enum property would need the enum registered as a type too), flags `G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS`, installed at once with `g_object_class_install_properties`. A writable property needs `set_property` on the class **before** install (GLib's `CRITICAL` otherwise) | `hub_game_props.c` |
| `set_property` / `get_property` | `if` / `else if` on `prop_id` (the norm forbids `switch`); strings stored as copies with `hub_keep`, read out with `g_value_set_string` (copies); unknown ids → `G_OBJECT_WARN_INVALID_PROPERTY_ID` | `hub_game_props.c` |
| `hub_game_cast` | `G_TYPE_CHECK_INSTANCE_CAST(object, hub_game_get_type(), t_hub_game)`: a wrong object gives a `CRITICAL` instead of silent garbage | `hub_game_props.c` |
| `hub_game_new` | **Decided 23 Nov (option C):** takes a `t_game_info *` (the five values, strings `const` and only lent) because the norm allows 4 parameters; one `g_object_new` with the five property pairs ending with `NULL`, so `set_property` stays the one place that stores values and the variadic call (unchecked by the compiler) exists only here. The caller gets one reference. Rejected: `g_object_new` with pairs in every parser (mistakes only at runtime), 4 parameters + `g_object_set` | `hub_game.c` |

`hub_mic_keep` became `hub_keep` and moved to `utils.c`: it now stores the games' strings too.

**Test** (`hub_test` in `main.c`, kept but not called): Portal from a `t_game_info` → `hub_game_new` → name read back with `g_object_get` (a copy: freed), platform / id / path read through `hub_game_cast`, `g_object_unref` → `finalize` ran once. Bugs on the way: the two sizes swapped (instance size given as an enum's: memory corruption at runtime), `class_init` **calling** `finalize` instead of storing it, casts on a line of their own (result thrown away; one stopped the build: "statement with no effect"), `g_free(&field)` / `&field = …`, the borrowed string from `g_value_get_string` stored without a copy, `prop_id` confused with `game->id`, a source enum stored as a pointer.

Code `gaming_hub` `1722035` … `7550de8`.

## Step 3: the library page and the list view (23 Nov, ~1.1 h)

The library page is the first page of the stack: a scrolling list with one row per game (name on the left, platform on the right), filled with three made-up games until the Steam source arrives.

**The chain.** A GTK list is two inputs joined in a view: the **data** side (`GListStore` of `HubGame`s → `GtkSingleSelection`, which only adds "which row is picked") and the **drawing** side (`GtkSignalListItemFactory`, the row recipe). `GtkListView` asks the selection how many games there are, works out which rows fit on screen, and asks the factory to build and fill only those; a `GtkScrolledWindow` around it shows one part and tells the view which part is visible. Compare: the store is a table, the selection the highlighted row, the factory the template for one row of a web page, the view the page that renders only what fits, the scrolled window the browser window. The grid (step 12) will be a second view on the same selection with another factory.

**The factory's life cycle.** `setup` builds an empty row once per row widget (only enough to fill the screen); `bind` fills a row with one game, again each time scrolling reuses that row for another game. `unbind` / `teardown` undo what `bind` / `setup` did; not needed here (labels are just overwritten). The order of the two `g_signal_connect` calls doesn't matter: GTK fires the signals, always `setup` before `bind`.

| Piece | What | Where |
| --- | --- | --- |
| `t_library` | `GListStore *games`, **borrowed** (the selection owns the store), so `hub_free_hub` doesn't unref it; set to `NULL` by `hub_library_init`. Will grow (running game, volume monitor, inner stack for list / grid, filters) | `structs.h`, `inits_2.c` |
| `hub_library_add` | `hub_game_new` (1 ref, mine) → `g_list_store_append` (transfer none: the store adds its own, 2) → `g_object_unref` (1, the store's). Used later by every source | `library_store.c` |
| `hub_library_fake` | Portal / Steam, Super Mario Galaxy / Wii, Jak X / PS2 from one reused `t_game_info` (it only lends; `set_property` copies). Deleted at step 5 | `library_store.c` |
| `hub_row_setup` | The empty row: `hub_labelled(NULL, gtk_label_new(NULL))` (expanding name label + platform label), handed to the row with `gtk_list_item_set_child` (which takes the floating reference) | `library_rows.c` |
| `hub_row_bind` | `gtk_list_item_get_item` → `hub_game_cast`, `gtk_list_item_get_child`, first / last child of the row → `gtk_label_set_text` with name / platform. Everything borrowed, nothing freed; `gtk_label_set_text` refuses `NULL` (remember for manual entries, step 15) | `library_rows.c` |
| `hub_build_library` | `g_list_store_new(hub_game_get_type())` → fake games → `gtk_single_selection_new` (**transfer full**: takes the store) → factory + both signals → `gtk_list_view_new` (**transfer full**: takes the selection and the factory) → scrolled window (`vexpand`). No unref anywhere: each object belongs to the next, the stack takes the page. 5 locals, the norm's maximum | `library_build.c` |
| Stack | `"library"` added first in `hub_build_box`; **decided (B):** shown at startup until step 8 wires "pick a game → plan" (the plan page is unreachable meanwhile; I'm not playing until the library is done). To get the plan back early, delete that line: the norm forbids comments inside a function | `main_build.c` |

`GtkSingleSelection` autoselects the first row (Portal is highlighted at start): kept, for "Enter starts the highlighted game" later. Arrow keys and clicks move the highlight. Screenshot: `assets/historic/library_done/first_test_rows.png`.

Bugs on the way: the `setup` row never handed to the list item (empty row and a leaked floating widget) inside an extra box, a variable named `label` holding a box, a space before `)` and a split right after `(`, the `bind` signal not connected, `library_rows.c` missing from the Makefile (the clean build hadn't compiled it), header prototypes misaligned.

Code `gaming_hub` `e117fa0` … `96731cd`.

## Step 4: the KeyValues parser (23 Nov, ~1.3 h)

A reader for Valve's KeyValues text (`libraryfolders.vdf`, `appmanifest_*.acf`), written by hand like a 42 parser: one buffer, one walking pointer. GLib only for the boring parts (`g_ascii_isspace`, `g_strndup`; step 5 reads the file with `g_file_get_contents`, the libft equivalents would be `ft_substr` and a `read` loop). Allocated with `g_`, freed with `g_free`.

**Decided 23 Nov (option B): walk the text, take what's needed.** No tree: a cursor walks the buffer, and the two file shapes of step 5 get their own small loops on top of "enter a block by its key" and "skip a block". The only owned things are the file buffer and the strings kept. Rejected: a tree of nodes queried afterwards (A: general, but a node struct, a recursive build and a recursive free, 8–10 functions, power not needed: Heroic will be JSON), a callback parser (C: function pointers, a state struct, "where am I" tracked by depth numbers).

| Piece | What | Where |
| --- | --- | --- |
| `t_kv_token` | `KV_STRING`, `KV_OPEN` (`{`), `KV_CLOSE` (`}`), `KV_END` (the `'\0'`), `KV_ERROR` (stray character, unclosed string). A string is a key or a value: only its place tells | `structs.h` |
| `t_kv_cursor` | `pos` (the walking pointer, `const`: reads only, borrows the buffer) and `line` (counted at every `'\n'`, for error messages). A struct so new state doesn't change every prototype | `structs.h` |
| `hub_kv_skip_space` | steps over whitespace (`g_ascii_isspace`), counting lines; `'\0'` stops it by itself | `keyvalues.c` |
| `hub_kv_read_string` | on a `"` (else `KV_ERROR`): walks to the closing `"` or `'\0'`; a `\` steps over the next character so `\"` doesn't end the string; **escapes kept as they are** (decided: never in my Linux files, unescaping would mean a char-by-char copy); unclosed → `KV_ERROR`, nothing copied; else `*text = g_strndup(start, pos - start)`, owned by the caller. Spaces inside quotes are text: the trailing space of `"Sonic Adventure™ 2 "` is trimmed in step 5, for the name only | `keyvalues.c` |
| `hub_kv_next` | the tokenizer: `*text = NULL` first (so the caller can always `g_free` it), skip space, then `'\0'` → end (no move), `{` / `}` (one step), `"` → `read_string`, else error (no move, so `line` points at the bad character) | `keyvalues.c` |
| `hub_kv_skip_block` | called just after a `KV_OPEN`: depth from 1, +1 / −1 per brace, every string freed at the bottom of the loop, `FALSE` on end or error before the matching `}` | `keyvalues.c` |
| `hub_kv_enter` | reads key-value pairs at one level until the key asked for has a block: `TRUE` with the cursor just inside its `{`. Other blocks skipped whole, plain pairs passed, compare **before** freeing. `FALSE` at the level's `}`, the end, or a broken file | `keyvalues.c` |

**Test** (`hub_test`, not called): a made-up manifest (an `appid`, a two-level `InstalledDepots` block, a name with a trailing space) as four joined string literals. `enter("AppState")` → 1, line 2; then a key not there → 0 at line 12 (the level's `}`: walked one level, skipped the nested block whole); with the name's closing `"` removed → 0 at line 13 (unclosed string ran to the end: an error, told apart by the line); `enter("InstalledDepots")` → 1, line 5 (just inside its `{`). Lesson: **C doesn't fix the order in which a function's arguments are evaluated**: `g_print(…, hub_kv_enter(&cursor, …), cursor.line)` printed the line from *before* the call; store the result first. Removing only the `"` of a `\"` in C source leaves a `\` that escapes the next `n`.

Bugs on the way: `||` instead of `&&` (walked past the end of the buffer), `*cursor->pos + 1` (the character's value + 1, not the next character), the line counter moved instead of the cursor, a bare `{ }` block, `g_free(text)` on the address of the caller's variable, every string treated as an error in `skip_block`, then a double free, `name` compared with its own value, `hub_kv_skip_block` called in the conditions instead of testing the token, `hub_test` never called, two hubs left paused with Ctrl+Z (`fg` then Ctrl+C).

Code `gaming_hub` `b5934af`.

## Step 5: the Steam source (23 Nov, ~2.1 h)

The hub reads my real Steam library: `libraryfolders.vdf` → each library's `steamapps/` → every `appmanifest_*.acf` → the tools skipped → the game in the store. **Result on my laptop: 3 libraries, 47 manifests (6 on the SSD, 41 on Steam2TB, 0 in `/var/tmp`), 6 tools skipped, 41 games, no error line.** The made-up games (`hub_library_fake`) are deleted. Names keep their UTF-8 (`Mass Effect™ Legendary Edition`) and lose trailing spaces; the order is the order the folders were walked (sorting: step 13).

**The chain** (each level frees what it made before returning):

```
hub_steam_scan(store)                     ~/.local/share/Steam/steamapps/libraryfolders.vdf
└─ hub_kv_enter "libraryfolders"
   └─ hub_steam_folders                   each numbered block (plain pairs passed over)
      ├─ hub_steam_lib_path               that block's "path" (its "apps" block skipped)
      └─ hub_steam_library(store, path)   GDir on <path>/steamapps (missing folder: skipped quietly)
         └─ hub_steam_app(store, folder, file name)   each appmanifest_*.acf
            ├─ hub_kv_enter "AppState" + hub_steam_app_read → t_steam_app
            ├─ hub_steam_app_skip         missing id / name / installdir, LastOwner "0", or id in the skip list
            ├─ hub_steam_app_add          trimmed name, <folder>/common/<installdir>, t_game_info → hub_library_add
            └─ hub_steam_app_free
```

| Piece | What | Where |
| --- | --- | --- |
| `hub_kv_load` | `g_file_get_contents` (the whole file, `'\0'`-ended) and the cursor pointed at it; the **caller owns the buffer** and frees it after the cursor is done. `GError *error = NULL` first (GLib's rule); on failure the message is printed and `NULL` returned | `keyvalues_2.c` |
| `hub_kv_pair` | one key and its value: `KV_STRING` (both owned), `KV_OPEN` (key owned, value `NULL`), `KV_CLOSE` / `KV_ERROR` (nothing to free: an orphaned key is freed and cleared, `*name = NULL`) | `keyvalues_2.c` |
| `hub_kv_take` | **moves** a string instead of copying it: frees the slot's old string, the slot takes the pointer, the source becomes `NULL` (so the usual free at the bottom of a loop frees nothing) | `keyvalues_2.c` |
| The level loop | read a pair before the loop; each turn: use it, free `name` / `value`, then **either** skip the block (`KV_ERROR` if that fails) **or** read the next pair; ends on `KV_CLOSE` (clean) or `KV_ERROR`. Used by `hub_steam_lib_path`, `hub_steam_folders`, `hub_steam_app_read` | `steam.c`, `steam_app.c` |
| `hub_steam_scan` | `g_build_filename(g_get_home_dir(), …, NULL)` (owned; the home dir borrowed), load, enter, folders; a broken file prints `file: line N: not a valid Steam library list`; the cursor lives on the stack, lent with `&` | `steam.c` |
| `hub_steam_library` | `g_dir_open` (`NULL` = missing library, not an error), `g_dir_read_name` read before the loop and at the bottom (names borrowed from the `GDir`), `g_str_has_prefix` / `_suffix` on the **name** | `steam.c` |
| `t_steam_app` | `id`, `name`, `dir`, `owner`: **owned** strings (the opposite of `t_game_info`, which lends), cleared with `ft_bzero`, filled by `hub_steam_app_keep` (one `hub_kv_take` per wanted key), freed by `hub_steam_app_free` | `structs.h`, `steam_app.c`, `steam.c` |
| Skip list | `HUB_STEAM_SKIP "228980;4099820"`: `g_strsplit` → a strv, `g_strv_contains` (needs the cast `(const gchar *const *)`: C won't add that `const` by itself), `g_strfreev` frees the array and its strings. Cheap checks first, the list freed before returning | `steam_app.c`, `defaults.h` |
| `hub_steam_app_add` | `g_strstrip` trims **in place** (the name is my own writable copy), the install path built and freed, the info lends, the game copies | `steam_app.c` |

Defines for every outside name (`defaults.h`, `HUB_STEAM_*`): one place for Valve's spellings, the skip list and the paths (the libraryfolders path is the one v2 changes for Flatpak Steam).

Bugs on the way: `GError` not set to `NULL`, `g_free(name)` / `name = NULL` on the address instead of the string, a failed skip overwritten by the next read, a comma operator in a `return`, `KV_STRING` tested instead of `KV_OPEN`, `while (dir)` (never ends) with the read result thrown away, prefix / suffix tested on the folder instead of the entry, a built path leaked into `g_print`, 27 lines (the per-manifest work moved into `hub_steam_app`), a field assigned then freed (dangling) and not cleared in the caller (double free), `g_free` on the caller's variable's address, the `"path"` test left over in the manifest loop, the skip returns flipped, `hub_kv_skip_block` used for `hub_steam_app_skip` and the read never called.

Code `gaming_hub` `8648ebc`, `ddb6d3a`.

## Step 6: the emulator source (23–24 Nov, ~1.2 h)

The hub reads my emulator games from a **platforms file** next to Steam: one section per platform, every file in its folder with one of its extensions becomes a game. **Result: 66 rows** (41 Steam + 25 dumps: 4 GameCube, 6 Wii, 12 PS2, and the 3 Metroid Prime discs in their own PrimeHack folder), no terminal output. Names are still whole file names (`Sonic Heroes (Europe) [SLES-51950].iso`) until step 7; `command` and `icon` are read at step 8.

**Decided 23 Nov (option A):** the file is `~/.config/gaming_hub/platforms.ini`, next to `settings.ini`. Missing = no emulator games and no message (same rule as the settings file, through the same `hub_key_file_error`); a section without `folder=` or `extensions=` gives one line and is skipped. The repo has a commented [`platforms.example.ini`](../platforms.example.ini) (README: "Emulator games"). Rejected: a default file written by the hub (B: my emulators would be named in the code), sections inside `settings.ini` (C: timer values and consoles mixed).

**Found 24 Nov:** the three Metroids aren't in `roms/` but in `~/Emulation/ports/primehack` (one folder, GameCube and Wii mixed), so they get a **`[PrimeHack]` section** with PrimeHack's command; for now their platform shows as "PrimeHack" (the section name); step 7's header check could give GameCube / Wii instead. **Jak 1–3 (OpenGOAL) stay out:** OpenGOAL extracted the ISOs once and runs its own build, there is no file to hand an emulator; they become manual entries (step 15).

**Decided 24 Nov (option A): a leading `~/` in `folder=` is expanded by the hub** (GKeyFile reads text only; `~` is a shell feature), so the example works for anyone. Rejected: full paths only (B: a copied `~` path would silently show nothing).

```
hub_build_library
├─ hub_steam_scan(store)
└─ hub_platforms_scan(store)              ~/.config/gaming_hub/platforms.ini (missing: quiet)
   └─ hub_platform_read(store, key_file, group)     each section
      ├─ hub_path_expand(&folder)         ~/… → /home/<me>/…
      └─ hub_platform_folder(store, group, folder, extensions)   GDir (missing folder: quiet)
         ├─ hub_platform_ext_ok(name, extensions)
         └─ hub_platform_add(store, group, folder, name)          → hub_library_add
```

| Piece | What | Where |
| --- | --- | --- |
| `hub_platforms_scan` | builds the path (`g_get_user_config_dir`, `HUB_CONFIG_DIR`, `HUB_PLATFORMS_FILE`), loads with `hub_key_file_error` (reused from the timer: `TRUE` = loaded), `g_key_file_get_groups` (**all** section names at once in an owned strv; the second argument is an optional count output, not an index) → one `hub_platform_read` each → `g_strfreev`; key file and path freed on every path | `platforms.c` |
| `hub_platform_read` | `g_key_file_get_string` (folder, owned) and `g_key_file_get_string_list` (extensions split on `;`, owned strv), both `NULL` when missing (error argument `NULL`: the reason isn't needed); one error line naming the section, else expand + walk; both freed at the bottom (`g_free(NULL)` / `g_strfreev(NULL)` are safe) | `platforms.c` |
| `hub_platform_ext_ok` | the extension = after the **last** dot (`ft_strrchr`: `New Super Mario Bros. Wii … .iso`); no dot or a leading dot only (`.hidden`) → `FALSE`; `g_ascii_strcasecmp(…) == 0` against each extension (case ignored; `g_strv_contains` is case-sensitive). Nothing allocated: `dot` points into `name` | `platforms.c` |
| `hub_platform_folder` | `g_dir_open` (`NULL` = missing folder or unplugged drive: skipped, step 10 shows it), names borrowed from the `GDir` (valid until the next read: the game copies them first), not recursive | `platforms.c` |
| `hub_platform_add` | `t_game_info`: `GAME_EMULATOR`, name = file name, platform = section, id = `NULL`, path = `g_build_filename(folder, name)` (owned, freed after `hub_library_add`) | `platforms.c` (full at 5) |
| `hub_path_expand` | replaces an owned string **in place** (the `hub_keep` / `hub_kv_take` shape, the caller passes `&folder`): if it starts with `HUB_HOME_PREFIX` (`"~/"`), builds `home + rest` first, then frees the old one; `NULL` slot or string → no change. Reused at step 15 | `paths.c` |

**Tests:** the four section names printed; each section's folder and extensions; `folder=` renamed to `foldr=` in `[Wii]` → `platforms.ini: [Wii] needs folder= and extensions=` and the other three still read; the 25 file names; 66 rows in the window; the PS2 folder written as `~/Emulation/roms/ps2` → still 66; norminette clean.

**Fixed on the way (an old bug, milestone 2):** five `invalid unclassed pointer in cast to 'GtkLabel'` `CRITICAL`s, sometimes, when closing the window: the tick wrote to the five freed stat labels. Now the timer's id is kept and the window's `destroy` signal removes it (`docs/live-stats.md`, "Stopping the tick"). Found with `G_DEBUG=fatal-criticals` and by counting: five failures = the five labels `hub_tick` writes.

Bugs on the way: `g_build_filename` without its `NULL` end, `i` thought to be an argument of `get_groups`, `self` and `store` unused (`-Wunused-parameter` + `-Werror`), the window created twice (a second, lost window) instead of the `destroy` connection, a 110-column `g_printerr`, a `folder` named `file`, `g_ascii_strcasecmp` tested without `== 0` (every other extension "matched"), the `NULL` check on the slot (`path`) instead of the string (`*path`), two empty lines in a header.

Code `gaming_hub` `b40cada`, `b5d0e79` (tick fix), `e88dd14`, `fea2d65`, `7ee68d4`.

## Step 7: names from the file names, the disc header check (24 Nov, ~1.2 h)

Every dump now shows a clean title (`Sonic Heroes`, `Jak X`, `Metroid Prime 2 - Echoes`) and carries its ID (`SLES-51950`, `RMGP01`) in the game's `id`. For GameCube / Wii discs the hub reads the first 32 bytes too: the ID from the disc fills in when the file name has none, and a name whose ID differs from its disc gives one warning line. All 13 GameCube / Wii dumps (incl. the Metroids) match.

**Decided 24 Nov:** (1B) the region is parsed but **not stored**: optional in the spec, nothing uses it yet, the GameCube / Wii ID encodes it; (2A) the platform **stays the section name**, also for the PrimeHack folder: step 8 launches a game with its section's `command`, so a header-made "Wii" would start Metroid in Dolphin; and the section name is the user's spelling; (3B) the header is read for **every** file (the magic word decides; PS2 files have none), as fallback **and** check; on a mismatch the **file name's ID is kept** (the name is the one source of truth) and the warning says to fix it.

```
hub_platform_add(store, group, folder, name)
├─ hub_name_parse(name, &dump)          t_dump_name: title always, region + id if the pattern fits
│  └─ hub_name_split(name, len, &dump)  from the end: [ID], then (Region), then the title
├─ g_build_filename(folder, name)       path
├─ hub_disc_check(path, &dump)          GameCube / Wii only
│  └─ hub_disc_id(path, id)             32 bytes, magic word, 6-byte ID into the caller's buffer
├─ hub_library_add (title, id, section, path)
└─ hub_name_clear(&dump), g_free(path)
```

| Piece | What | Where |
| --- | --- | --- |
| `t_dump_name` | `title`, `region`, `id`: owned strings, together because one name gives three results; `ft_bzero` first (garbage → `NULL`s, nothing freed), `hub_name_clear` last (frees, back to `NULL`, safe twice) | `structs.h`, `names.c` |
| `hub_name_split` | searches **backward** only, each search limited to what's before the last find (`g_strrstr_len`): the stem must end in `]` → the last `[` → `") "` right before it → the last `(` before that `)`; slices by pointer subtraction (`g_strndup(start, end - start)`), title trimmed with `g_strstrip`. Returns `FALSE` before any allocation when the pattern doesn't fit | `names.c` |
| `hub_name_parse` | the entry point: stem length (last dot, same rule as `hub_platform_ext_ok`), `split`, else the whole stem as title. **The title is always set** | `names.c` |
| `hub_disc_id` | `open` / `read` 32 bytes / `close` at once (`<fcntl.h>` for `open`: libft only brings `<unistd.h>`); `got != 32` covers short, empty and failed reads (`ssize_t`: `-1` fits); Wii word `5D 1C 9E A3` at 24, GameCube `C2 33 9F 3D` at 28, compared with `ft_memcmp` (string functions stop at `0x00`), as `\x` string defines; the ID copied into the **caller's** 7-byte buffer (no allocation) | `disc.c` |
| `hub_disc_check` | not a disc → nothing; no ID in the name → `g_strdup` the disc's (the buffer dies with the function, `dump` must own); different → one line on stderr | `disc.c` |

**Tests:** the 25 titles clean in the list; two empty test files: `Odd name.iso` → `Odd name`, `No region [TEST-1].iso` → kept whole (no `(Region)`); silent with the check wired (13 GameCube / Wii names match their discs); a 32-byte fake (`head -c 32` of Galaxy 2) named `Fake (Europe) [RMGP01].iso` → `…: the name says [RMGP01], the disc says [SB4P01]`; test files removed; norminette clean.

Bugs on the way: locals named `open` / `close` (they hide the POSIX functions piece 4 needed: renamed `bracket`, `paren_end`), `false` for `FALSE`, `open` undeclared (`<fcntl.h>`), the magic words compared at offset 0 and with the logic inverted (`!ft_memcmp` = a match), then against the empty `id` buffer, `close(-1)` when `open` failed, the title printed as the disc's ID and no `\n`, the check written but not called (a silent run proved nothing until it was wired).

Code `gaming_hub` `936239b`, `7679a46`.

## Step 8: launch and the session loop (24 + 27 Nov, ~5.3 h)

From the library to a running game and back. Split into 9 pieces: 1–4 done 24 Nov, 5–9 done 27 Nov. The whole loop now runs: library → pick → plan page → Start → game (Steam or emulator) → game closes → library with the "Between Games" bar → the next game at once → … → End Session.

| # | Piece | State |
| --- | --- | --- |
| 1 | Look by hand: PrimeHack's flags, an emulator and a `steam://` link from the terminal | done (~0.3 h) |
| 2 | Decisions: where the command comes from, what a pick does, how the hub's own launches fit `--start` / `--end` | done (~0.1 h) |
| 3 | Pick a game: `activate`, the picked game, plan page with Back and "Game:", pages that follow the state, sections hidden on the library | done (~1.25 h) |
| 4 | Launch a Steam game from Start, "Starting … / Playing …" on the session page | done (~0.5 h) |
| 5 | Launch an emulator game: `command` on the game (`t_platform`), argv with `%f` as one element, `gamemoderun` in front, `GSubprocess` | done (~1.3 h) |
| 6 | Watch the process: `g_subprocess_wait_async`, exit code, then `hub_game_closed` | done (~0.3 h) |
| 7 | Between games = the library with the timer and End session on top; a pick launches at once | done (~0.8 h, with the GameMode `--start` investigation) |
| 8 | Rescan when the library page is shown + a Refresh button | done (~0.3 h) |
| 9 | Tests (Steam, Dolphin, PCSX2, PrimeHack, switching games, End session), norm, ownership | done (~0.2 h) |

### Piece 1: by hand

| Launch | Returns | The hub learns the game closed from |
| --- | --- | --- |
| `steam://rungameid/<id>` (`gio open`, the same lookup as `g_app_info_launch_default_for_uri`) | **at once**, before the game (or even Steam) has started | GameMode's `end=` hook (`--end`) only |
| `gamemoderun flatpak run io.github.shiiion.primehack -b -e <file>` | when the game's window closes: `0`; at once with `1` when the file doesn't exist | the process ending (and `--end` from GameMode too) |

- **PrimeHack** (`--help`, a Dolphin fork, prints `Usage: dolphin-emu`): `-e <file>` and `-b, --batch` ("Requires --exec or --nand-title"), so `-b -e %f` is right, like Dolphin.
- GameMode's `start=` hook fires for these launches too (the hub opened), so the hub will get `--start` / `--end` for its **own** launches.
- `gamemoderun flatpak run …` prints GameMode `ERROR` lines about the portal (`bwrapinfo.json: empty file` when registering, `/proc/pid/…: No such file` when unregistering), also with a real game; GameMode still switched on (the hook ran). Looks like the preloaded library registering again from processes further down the Flatpak chain. Harmless, noted.
- Steam games: inside Steam's container the GameMode library isn't found for Portal (32-bit: `libgamemodeauto.so.0 … cannot be preloaded`, `dlopen failed - libgamemode.so`); GameMode's tweaks probably don't apply to 32-bit games (32-bit GameMode package?). Not the hub's problem; the hooks still fired.
- File names with spaces and brackets: in fish a list item (`set game …/*.iso; … $game[1]`) stays **one argument**, exactly what the hub's argv does with `%f`. Tab completion stops at the part all three Metroid files share.
- Starting a game while Steam isn't running starts Steam first (slow; Portal crashed once that way); the link still returns at once.

### Piece 2: decisions (24 Nov)

- **(2a) Option A: the command goes on the game.** `hub_platform_read` reads `command=` with `folder=`; every game gets a sixth property, `command`; a section's values travel together in a `t_platform` struct (passed by pointer, keeps `platforms.c` under 4 parameters). Launching needs only the game; manual entries (step 15) use the same field; a missing `command=` is found at scan time; `platform` stays free to become a display name later; `icon=` will travel the same way. Rejected: (B) read `platforms.ini` again at launch by the section name (ties launching to the name forever, no per-game command, icons impossible in `bind`), (C) a section → command `GHashTable` in `t_library` (same ties, more ownership).
- **(2b) Option A: double-click or Enter** (GTK's default `activate`; single click only highlights). Rejected: single-click activate (hover highlights rows, a stray click starts a game).

  | State | A pick… |
  | --- | --- |
  | No session (planning, ended) | keeps the game, shows the **plan page** with "Game: Portal" and **Back to library**; **Start** launches the game and starts the countdown together |
  | Between games | launches **at once** (the session is already planned; piece 7) |
  | Playing, paused, break | can't happen: the library isn't shown |

  Hub opened by GameMode (`--start`, a game started elsewhere) → plan page with no game; from the app menu → library.
- **(2c)** (1A) the state becomes **playing when the hub launches**; the `--start` that follows only updates the label. Rejected: (1B) wait for `--start` (a game without GameMode would never start the session). (2) Emulators: the process watch **and** `--end` both call `hub_game_closed`, which acts only once; the watch stays (works without GameMode, gives the exit code). (3) A launch that fails (an error from GLib) changes **nothing**, one error line; an emulator ending with a non-zero code counts as a close (between games) plus one error line.
- **The library page shows only the library** (decided 24 Nov): the Sound / power / stats sections show on every other page (plan, session, break, between games).
- Layout gap between the timer and the Sound section (the stack takes the leftover height because the library's scrolled window expands): left for the **styling step** (idea: plan centred under the Back row with `vexpand` + `valign` on the plan widget).

### Piece 3: pick a game

```
GtkListView "activate" (double-click / Enter)
└─ hub_library_activate            game at position → hub->library.picked, "Game: …", plan page
plan page = hub_build_plan_page    [Back to library]  Game: Portal   (GtkCenterBox)
│                                  └─ hub_build_plan (unchanged)
└─ Back → hub_library_back         picked dropped, library page
stack "notify::visible-child-name"
└─ hub_page_changed                hub->sections hidden on "library", shown elsewhere
```

| Piece | What | Where |
| --- | --- | --- |
| `t_library.picked` | `t_hub_game *`, **owns one reference**: the game the plan page will start, then the game being played (kept after the session for step 11's log); `NULL` = none. Dropped with `g_clear_object` (unref + `NULL` in one call, safe on `NULL`) at every new pick, Back, `--start` without a session, and exit. A plain pointer would dangle after the rescan (piece 8) empties the store | `structs.h`, `inits_2.c`, `utils.c` |
| `hub_library_activate` | the signal's fixed signature (`GtkListView *`, `guint position`, `gpointer`); `g_list_model_get_item` on the view's model (`gtk_list_view_get_model`: transfer none, nested) is **transfer full**, so the reference is **moved** into `picked` (no ref, no unref); `Game: %s` with `g_strdup_printf` (owned, freed after `gtk_label_set_text`, which copies) | `library_pick.c` |
| `hub_build_plan_page` | vertical box: a `GtkCenterBox` row (start = Back, center = the "Game:" label, exactly centred whatever the button's width), then `hub_build_plan(hub)`; `t_library.next` borrows the label. Replaces `hub_build_plan` as the stack's `"plan"` page | `library_pick.c`, `main_build.c` |
| `hub_library_back` | `(void)self`, drop `picked`, show `"library"` (`set_visible_child_name`: `add_named` happens once, at build) | `library_pick.c` |
| Pages | `hub_show_timer_page`: planning / ended → **`"library"`** (was `"plan"`); the forced `"library"` line in `hub_build_box` (the step-3 stop-gap) removed. `hub_game_started`: `--start` while planning or ended → `"plan"`, `picked` dropped and the label emptied (the hub doesn't know that game) | `show.c`, `main_build.c`, `game_events.c` |
| `hub->sections` | a vertical box holding Sound, power and stats, borrowed by `t_hub` like `stack` | `structs.h`, `inits.c`, `main_build.c` |
| `hub_page_changed` | `GObject::notify` handler on the stack's `visible-child-name` property: one line, `gtk_widget_set_visible(hub->sections, g_strcmp0(name, "library") != 0)` (`g_strcmp0` accepts the `NULL` name). Catches every page switch, wherever it comes from. **Order matters:** `hub->sections` is created and the handler connected **before** the first `add_named`, the only moment the library *becomes* visible (the later `hub_show_timer_page` sets the same page: no change, no notify) | `main_build.c` |

### Piece 4: launch a Steam game

| Piece | What | Where |
| --- | --- | --- |
| `hub_launch_steam` | `HUB_STEAM_RUN` `"steam://rungameid/%s"` + the id (owned, freed) → `g_app_info_launch_default_for_uri(uri, NULL, &error)`; `GError` from `NULL`, read and freed only on failure, one line on stderr | `launch.c` |
| `hub_launch` | the dispatcher, `TRUE` = go ahead: no picked game (`--start` case) → `TRUE`; Steam → its result; other games → `<name>: can't launch this game yet` and `FALSE` (until piece 5); on success `hub_show_playing(hub, HUB_STARTING)`. The `NULL` test comes first in the Steam test (`picked && picked->source == …`: `&&` stops before reading `source`) | `launch.c` |
| `hub_start_clicked` | `if (!hub_launch(hub)) return ;` first, so a failed launch changes nothing | `buttons.c` |
| `t_library.playing`, `hub_show_playing` | a label at the top of the session page (borrowed); the helper fills it with a format define and the picked game's name (`HUB_STARTING` `"Starting %s ..."`, `HUB_PLAYING` `"Playing %s"`), or empties it with no game. `Starting …` after the launch; `--start` while playing, paused or in a break (the game is really up) → `Playing …`. Steam can take a minute (Steam starting, Proton, shaders), so the label shows it's on its way | `timer_build.c`, `game_events.c`, `defaults.h` |

**Tests:** pick (double-click and Enter) → plan page; Back → library; start → library only, the sections on every other page; Portal → Start → `Starting Portal ...` → `Playing Portal` → quit → between games; a dump → Start → the error line, still on the plan page; `./gaming_hub --start` (hub closed) → plan page, empty label → Start → countdown only, no crash; norminette clean.

Bugs on the way: the handler connected without `G_CALLBACK` (incompatible pointer type), the plan page built but never added to the stack (`Child name 'plan' not found`), then the library's `add_named` deleted instead of the forced line, `add_named` used for Back (a second library and a full rescan), `(void)self` missing, the notify handler switching the **page** back to the library instead of hiding the sections (then still inside an `if`, so it never hid), the "no game" case without `return` (a `NULL` dereference), a define named `HUB_PLAYINGloading` (pushed code didn't build), the early return that skipped emptying the label, then `NULL->source` when it was removed, a test call that launched every pick (dumps included) through Steam, `next` / `sections` not set in the inits.

Code `gaming_hub` `5140213` … `cde637d`.

### Piece 5: launch an emulator game (27 Nov)

**Decided (5.2, A):** a section without `command=` is skipped with one line, like `folder=` / `extensions=` (`platforms.ini: [Wii] needs folder=, extensions= and command=`). Rejected (B): list its games and fail only at Start.

| Piece | What | Where |
| --- | --- | --- |
| `command` property | a sixth string on the game (owned copy, `NULL` for Steam): struct field, `GAME_PROP_COMMAND` before the count, `t_game_info.command` (borrowed), `HUB_GAME_COMMAND`, `init` / `finalize` / `hub_game_new`, install / set / get. **Trap:** `t_game_info` is filled field by field in `platforms.c` and `steam_app.c` without `ft_bzero`, so both must set `command` (a garbage pointer would be copied by `g_object_new`) | `structs.h`, `defaults.h`, `hub_game.c`, `hub_game_props.c`, `steam_app.c` |
| `t_platform` | a section's values in one struct: `name` (borrowed from the scan's group list), `folder`, `extensions`, `command` (owned by `hub_platform_read`, freed at its end; each game copies the command). Lent down as `const t_platform *`: `hub_platform_folder` 4 → 2 parameters, `hub_platform_add` 4 → 3 | `structs.h`, `platforms.c` |
| `hub_launch_argv` / `hub_launch_fill` | no shell: `g_shell_parse_argv` splits `command=` (from my own file) into words, a new `g_new0` array of `argc + 2` gets `gamemoderun`, every word copied, the word `%f` replaced by the game's path as **one** element, and the `NULL` end from `g_new0`. Copies everywhere, so `words` is freed whole (`g_strfreev`) and the caller owns `argv`. A shell string would re-read spaces, brackets, `'`, `$` or `;` in file names | `launch_argv.c` |
| `hub_launch_emulator` | argv → `g_subprocess_newv((const gchar * const *)argv, G_SUBPROCESS_FLAGS_NONE, &error)` (the const cast C needs), argv freed at once, the old process dropped, the new one **moved** into `t_library.running` (one owned reference; dropping it doesn't stop the program). `hub_launch`'s placeholder replaced by this branch | `launch.c` |

Checked by printing the argv as `[%s]` lines: all three platforms right, each path one element.

**PrimeHack's pad (not hub code, ~0.1 h):** PrimeHack is its own Flatpak with its own settings, so the Night Blossom mapping from Dolphin (16 Nov) wasn't there: port 1 was set to `SDL/0/Generic X-Box pad` but mapped to keyboard keys. Its `GCPadNew.ini` had no PrimeHack-only keys (a `diff` of the key names showed only version differences), so Dolphin's file was copied over it (backup `GCPadNew.ini.bak`). Metroid Prime 1 + 2 play with the original GameCube controls; Prime 3 (Wii, PrimeHack's Metroid Wii Remote controls) still to do.

### Piece 6: watch the process

`g_subprocess_wait_async(proc, NULL, hub_game_exited, hub)` right after the launch: returns at once, the main loop calls back when the emulator ends (the wait keeps its own reference until then). `hub_game_exited` (the fixed `GAsyncReadyCallback` signature): `g_subprocess_wait_finish`; exited with a code other than 0 → `emulator ended with code N` (still a close, decision 2c.3); then, **only if the process is still `hub->library.running`** (pointer comparison: a late old process must not close a newer game's session), drop `running` and `hub_game_closed`. `running` also freed in `hub_free_hub`. Quitting the hub while an emulator runs: no warnings, the game keeps running.

Found: Dolphin shows its own "file does not exist" dialog even with `-b`, and exits with 1 after OK. The process watch fires before GameMode's `UnregisterGame` lines, so it doesn't depend on GameMode.

### Piece 7: between games is the library

**Decided (7.1, A):** between games shows the library and the bar only; the Sound / power / stats sections stay hidden (they're back on the next game's session page). Rejected (B): sections there too (a much shorter list).

- `hub_build_transit` now builds a slim **bar** (`GtkCenterBox`: "Between Games" · the countdown · End Session, the two widgets that already existed), borrowed as `t_timer.transit_bar`, appended above the stack; the `"transit"` page is gone.
- `hub_show_timer_page`: no session **and** between games → `"library"`; one line `gtk_widget_set_visible(transit_bar, transit)` covers every state change.
- `hub_library_activate`: between games → `hub_launch`, and if it worked → `hub_game_started` (the milestone-4 between → playing transition: state, break rule, session page), then `return`; a failed launch stays in the library.

**Found: "Playing" sometimes never comes for Steam games.** `[cmd]` / `[pick]` prints (`g_printerr`: stdout is block-buffered in a pipe, so `g_print` lines were lost behind `| grep`; and a pipe keeps `grep` waiting while Steam, a child of the hub, still writes to it) showed the hub's order is right and the launch call returns at once, even when Steam has to start. The miss is GameMode's: inside Steam's container most processes can't load GameMode's library (`libgamemodeauto.so.0 … cannot be preloaded`, `dlopen failed - libgamemode.so`, notably for 32-bit games like Portal); when no process registers, GameMode never switches on, so there's no `start=` hook and no `--start`. Harmless for the session (it started at the pick, decision 1A); the label stays on "Starting …". Likely fix outside the hub: Fedora's 32-bit GameMode library (`gamemode.i686`), with the status item "GameMode's own tweaks never apply". The GameMode journal (`journalctl --user -u gamemoded`) shows each switch on / off by the `split_lock_mitigate` lines.

### Piece 8: rescan + Refresh

- `hub_library_rescan` (`library_store.c`): `g_list_store_remove_all`, then the Steam and platforms scans into the same store. The view and selection stay connected (the model's `items-changed`); `picked` and `running` survive because they hold their own references.
- Called from `hub_page_changed` whenever the new page is `"library"` (startup, Back, between games, after End Session). The two scan lines left `hub_build_library`: the first `add_named` makes the library visible, which rescans, and `hub->library.games` is set by then.
- `hub_build_library_page` (`library_build.c`): a vertical box with a **Refresh** button on the right (`halign` end) above the list; `hub_library_refresh` calls the rescan. The stack's `"library"` page is this box.
- Side effect: scan messages (a broken `platforms.ini` section, a disc-ID warning) repeat at every rescan.

### Piece 9: final check

Norminette clean (one 82-column line found by the review, fixed). One evening start to finish: library → Portal → plan page → Back → Sonic Heroes → Start → "Starting / Playing" → close → library with the bar → Metroid Prime at once (pad working) → close → Portal from between games → quit → End Session → quit the hub: no hub warnings or `CRITICAL`s. At rest on the library: **0.0–0.5 % CPU, ~115 MB** (milestone 6: 0.3 %, ~113 MB). The library lists **74 games** (47 Steam + 27 dumps: 5 GameCube, 6 Wii, 13 PS2, 3 PrimeHack); Jak 1–3 make 77 once they're manual entries (step 15).

**Tests (pieces 5–8):** commands arrive per platform, `(null)` for Steam; a section without `command=` skipped with its line; Sonic Heroes, Galaxy 2, Metroid Prime started from Start; a game closed → between games at once; a renamed dump → Dolphin's dialog → `ended with code 1` → between games; the hub quit while a game runs; Sonic → close → library with the bar → Galaxy 2 → Portal in the same session, countdown carrying on; a fake `Test Game (Europe) [TEST-1].iso` appearing after Back and after Refresh, gone after `rm`.

**Noted for the styling step:** GNOME won't snap the hub to half the screen (edge tiling refuses a window whose minimum size doesn't fit); likely the stack's homogeneous height plus the sections. Ideas: `gtk_stack_set_vhomogeneous(stack, FALSE)`, a scrolled window around the sections.

Bugs on the way: the set / get branches missing (the property installed but never stored), `plat.command` without `!` (every section skipped), a test print in `hub_activate` with no game picked (segfault), `plat.name` never set, an 84-column line, `g_shell_parse_argv` with the docs' parameter declaration and `&argv`, `g_new0` before `argc` was known, `g_free` on a `GError`, the fill loop over the empty `argv` / slot `i` instead of `i + 1` / `*words` / a double `g_strfreev`, `argv` never built in `hub_launch_emulator`, `running` not freed, a space in an indent, `error->code` on a `NULL` error and a `return` that skipped the close, the bar's three slots all given the label / returning the countdown / `gtk_box_append` on a center box, the bar visible in every state, the Refresh handler given `NULL`, the list built and thrown away, an 82-column line.

Code `gaming_hub` `572b9c6` … `3652674` (+ the 82-column fix).

## Step 9: the hub's library file (27–28 Nov, ~2.2 h)

The hub now remembers **every game it has ever seen** in `~/.local/share/gaming_hub/library.ini`. A rescan writes what it finds into that file, and the list is built from the file, so a game stays listed after an uninstall, when its drive is unplugged, or when its dump is moved away. Which of those it is (Ready / Drive not connected / Not installed) is step 10, worked out from each entry's `path=`.

### Decisions (piece 1)

| # | Question | Decided | Rejected |
| --- | --- | --- | --- |
| 1 | Format | **A. GKeyFile**, like `settings.ini` and `platforms.ini`: setting the keys a scan found leaves other keys alone (later `hidden=`, `universe=`, a hand-fixed name), GLib escapes the values, `g_key_file_save_to_file` is atomic (temp file + rename), readable by hand | B. JSON with json-glib (a new library, no merge for free), C. my own line format (parser + writer + escaping) |
| 2 | What identifies a game | **A. source + id**: `[steam:400]`, `[emulator:SLES-51950]`; a renamed or moved dump, a game moved to another Steam library or a renamed `platforms.ini` section stays one entry. No ID: `emulator:` + the name through `g_uri_escape_string` (`[` and `]` aren't allowed in group names). Manual entries: `manual:` + their own id at step 15 | B. source + path (a rename makes a second entry, brackets to escape), C. platform + id (a renamed section leaves ghosts) |
| 3 | What an entry stores | **A. the six properties** as keys named like the properties (`source`, `name`, `platform`, `id`, `path`, `command`), `source` as a **number**; `structs.h` says new sources go at the end of the enum only. An `.ini` holds text only, so an enum can be stored as its number or as a word of my own (GLib's registered enums would need the type registered by hand, like `HubGame`) | B. `source` as a word (two conversion functions), C. only what a scan can't give back (an unfound game couldn't be rebuilt) |
| 4 | When it's written | **A. after every rescan** (a few KB, 5–15 times an evening) | B. only when the text changed (`g_key_file_to_data` + a kept copy), C. only at exit (a crash loses everything) |
| 5 | Merge | **A. the scanners write into the key file kept in memory, then the store is built from it**: a new game makes a section, a known one gets its keys overwritten, an unfound one is left alone, unknown keys are never touched. Edit the file by hand only with the hub closed (the next save overwrites it) | B. scan into the store, then merge with a `GHashTable` of found keys, C. reload the file at every rescan |
| 6 | Missing / broken | **A.** missing → empty, quiet, created at the first save; broken → one line, renamed to `library.ini.broken` (`g_rename`), start empty; a section without `name=` → skipped with one line, kept in the file | B. don't save that run (a flag), C. overwrite it |
| 4b | Building a game from a section | **A.** an empty game (`g_object_new` with **no** property pairs) and the owned strings from `g_key_file_get_string` moved straight into its public fields; `finalize` frees them. Values skip `set_property` there, but the variadic risk step 2 guarded against isn't there | B. a `t_entry` struct of owned strings lent through `t_game_info` (a struct, two functions, every string copied twice) |

### The chain

```
startup: hub_build_library
└─ hub_library_load(&hub->library)          file_path built, file loaded (missing: empty; broken: .broken + empty)
every time the library is shown, and Refresh: hub_library_rescan
├─ hub_steam_scan(file)                     … hub_steam_app_add → hub_library_remember(file, &info)
├─ hub_platforms_scan(file)                 … hub_platform_add  → hub_library_remember(file, &info)
│     hub_library_remember                  group = hub_library_key(info); source + 5 × hub_library_set
├─ hub_library_fill(&hub->library)          store emptied, one hub_library_entry per section
└─ hub_library_save(&hub->library)          folder made (0700), file written atomically
```

| Piece | What | Where |
| --- | --- | --- |
| `t_library.file`, `.file_path` | the key file in memory (**owned**, freed with `g_key_file_free`: it's not a GObject, so no `g_object_unref` / `g_clear_object`; the `if` guards against `NULL`, which `g_key_file_free` refuses) and its path (owned) | `structs.h`, `inits_2.c`, `utils.c` |
| `hub_library_load` | path from `g_get_user_data_dir` + `HUB_DATA_DIR` + `HUB_LIBRARY_FILE`; load; on failure `g_error_matches(…, G_FILE_ERROR_NOENT)` tells missing (quiet) from broken (`g_strconcat` with `HUB_BROKEN_SUFFIX`, one line, `g_rename`); then the key file freed and made again, because a half-read file may hold half its sections. `hub_key_file_error` couldn't be reused: it returns `FALSE` for both | `library_file.c` |
| `hub_library_key` | `HUB_KEY_STEAM` / `_EMULATOR` / `_MANUAL` (`"steam:%s"` …) chosen with `if` / `else if`, then `g_strdup_printf` with the id; no id → the name through `g_uri_escape_string(name, NULL, FALSE)` (ASCII-only keys), freed after use. The caller owns the key | `library_entry.c` |
| `hub_library_set` | `g_key_file_set_string` (which creates the section if needed), or `g_key_file_remove_key` when the value is `NULL` (`set_string` refuses `NULL`, and a value that's gone mustn't stay in the file: `command` for Steam, `id` for a dump without one) | `library_entry.c` |
| `hub_library_remember` | one game into the key file: the key, `source` with `g_key_file_set_integer`, five `hub_library_set`, key freed. Replaces `hub_library_add` for the scanners | `library_entry.c` |
| Scanners | `GListStore *store` → `GKeyFile *file` in 9 functions (`steam.c`, `steam_app.c`, `platforms.c`); the locals named `file` in `hub_steam_scan` / `hub_steam_app` renamed `path` (the same name as the new parameter wouldn't compile); `hub_platform_read`'s `key_file` renamed `platform` (two key files side by side) | `steam.c`, `steam_app.c`, `platforms.c`, `library.h` |
| `hub_library_entry` | `g_object_new(hub_game_get_type(), NULL)` (one reference, mine), `source` with `g_key_file_get_integer`, five `g_key_file_get_string` moved into the fields; no `name=` → one line, else `g_list_store_append` (the store takes its own reference); `g_object_unref` (a skipped game's last: `finalize` frees its strings). A missing `source=` reads as `0` (Steam): only after a bad hand edit | `library_file.c` |
| `hub_library_fill` | `g_list_store_remove_all`, `g_key_file_get_groups` (owned strv), one entry per group, `g_strfreev` | `library_file.c` |
| `hub_library_save` | `g_path_get_dirname` (owned) → `g_mkdir_with_parents(dir, 0700)` (like `mkdir -p`; 0700 as XDG asks for data folders) → `g_key_file_save_to_file`; `FALSE` → one line with the path | `library_file.c` |
| `hub_library_rescan` | Steam scan, platforms scan, fill, save (the `remove_all` moved into the fill); `hub_library_add` deleted (no caller left) | `library_store.c` |
| `make norm` | `norminette sources includes` (not libft) | `Makefile` |

Order of the list: the file's section order (the order games were first seen; new games at the end). Sorting is step 13.

An entry (Portal):

```ini
[steam:400]
source=0
name=Portal
platform=Steam
id=400
path=/mnt/Steam2TB/SteamLibrary/steamapps/common/Portal
```

**Tests:** 74 sections after the first run (the list unchanged); a fake `Test Game (Europe) [TEST-1].iso` → 75, deleted → still 75 and still listed; the same ID under a new name → still 75, `[emulator:TEST-1]` with the new `name=` and `path=`; a line that isn't `key=value` appended with the hub closed → the error line, `library.ini.broken` kept, a fresh file with the 75 games on disk; both files and the fake disc removed → no line, 74; no `CRITICAL` on quit; norminette clean.

**Noted:** `hub_game_new` (and with it `t_game_info` as its input) has no caller since `hub_library_add` went: the scanners fill a `t_game_info` for `hub_library_remember` only. Keep or delete at the wrap-up (step 18). Steam's own duplicate manifests (a game in two libraries) now merge into one entry by app id.

Bugs on the way: `g_get_user_data_dir` given a path, `g_build_filename` without its `NULL`, `error` not set to `NULL`, `g_key_file_load_from_file` missing the path and flags, a space after `(`, the values written as the literal words (`name=name`), my example text printed for every bad section and a missing `\n`, an 81- and a 94-column line, the save's `if` the wrong way round (`error->message` on `NULL`), the fill missing from the rescan, a space missing after a comma.

Code `gaming_hub` `b4573eb` … `532d4ed`.

## Step 10: the three states and live drives (28 Nov, ~2.8 h)

Every game now shows one of three states, and they follow the drives live: unplug Steam2TB and its 47 games dim with **Plug in Steam2TB** within a second; plug it back in and they turn normal once the disk has spun up, without the window freezing. A game that isn't Ready can't be picked or started. 7 pieces: look by hand, decisions, the state on each game, the row, what can start, live drives, tests.

| State | Meaning | Row |
| --- | --- | --- |
| Ready | the disk holding the game is mounted and its `path=` exists (or the game has no path) | normal |
| Drive not connected | only systemd's `autofs` placeholder is mounted where the game's drive should be | dimmed, `Plug in Steam2TB` |
| Not installed | the disk is mounted, but `path=` is gone (uninstalled, dump deleted) | dimmed, `Not installed` |

### Piece 1: by hand

| Check | Found |
| --- | --- |
| `findmnt /mnt/Steam2TB`, plugged in | two entries on the same folder: `systemd-1 autofs` (the automount placeholder, there from boot, `timeout=0`: never unmounted by itself) and `/dev/sda1 ext4` on top |
| same, unplugged (after `umount`) | only the `autofs` line: "a non-`autofs` mount at the mount point" tells plugged from unplugged; the folder itself always exists |
| `timeout 15 ls /mnt/Steam2TB/SteamLibrary`, unplugged | `No such device` at once (exit 2): touching an unplugged automount fails immediately, no freeze |
| the same right after plugging in | waits a few seconds (spin-up + mount): touching a just-plugged disk from the main loop would freeze the window |
| `StateFlags` in all 53 manifests | all `4`; an uninstall deletes the manifest instead, so the flag can't say "not installed" |
| `lsblk -o NAME,LABEL,MOUNTPOINTS` | label `Steam2TB` = folder name; a label can't be read once the drive is unplugged |
| `gio mount -l` / `gio mount -o` | GIO sees Drive → Volume `Steam2TB` → Mount. Unplug: drive disconnected, volume removed, mount removed. Plug in: drive connected, volume added, **no mount** (automount: nothing mounted until touched). After a `umount`, GIO reports a Mount again: it counts the `autofs` placeholder. So GIO's signals are triggers, the kernel's mount list is the truth |

### Piece 2: decisions (28 Nov)

| # | Question | Decided | Rejected |
| --- | --- | --- | --- |
| 1 | How a state is worked out | **A. From the kernel's mount list** (`g_unix_mount_entries_get`, reads `/proc/self/mountinfo`, touches no disk): the longest mount path the game's `path=` is under; only `autofs` entries there → Drive not connected; else `path=` tested → Ready / Not installed. Corrected while deciding: `g_unix_mount_entry_for` (path → its mount) **touches the path** (`NULL` when it doesn't exist), so it can't tell unplugged from uninstalled and would block after a plug-in | B. A + the `fstab` entries (for drives without automount; none here), C. the path only (can't tell the two apart, may freeze) |
| 2 | Where the state lives | **A. A field on the game**, worked out after every fill and on drive signals, never saved. Changed at piece 6: also a **read-only property** (decision 6b) | B. computed in `bind` (a lookup per drawn row), C. saved in `library.ini` (stale after an unplug with the hub closed) |
| 3 | Drive not connected vs Not installed | the mount point (from the kernel), then the game's own path | |
| 4 | The name shown | **A. The mount point's last part** (`/mnt/Steam2TB` → `Steam2TB`): known while unplugged. `drive` keeps the whole mount path (piece 6 needs it); the row shows what follows its last `/`. A drive GNOME mounts by itself under `/run/media/…` vanishes completely when unplugged, so its games would show Not installed (option 1B's case) | B. the filesystem label, remembered, C. no name |
| 5 | What can start | **A. Only Ready**, checked at the pick (`hub_library_activate`, which also covers a pick between games) and at Start (`hub_launch`, in case the drive went away on the plan page) | B. Drive not connected can be planned, C. Not installed opens `steam://install/<id>` (a possible extra next to Hide) |
| 6 | Live updates | **A. GVolumeMonitor signals → re-check from the mount list; on `volume-added` also open each waiting drive in the background**, then re-check | B. a full rescan on `volume-added` (freezes the window during the spin-up), C. re-check only (a plug-in waits for Refresh) |
| 6b | How a row learns its game changed (found while testing piece 6) | **A. `state` becomes a read-only property; `g_object_notify` after each check; each row listens to its game's `notify::state` from `bind` to `unbind`** | B. rebuild the store on every signal (`picked` would keep an old object), C. swap the view's model (jumps to the top) |

### The chain

```
startup and every rescan
├─ hub_steam_scan, hub_platforms_scan      their folder opens mount any drive that's plugged in
├─ hub_library_fill                        new games, state Ready by default
├─ hub_library_check(library)              mount list once
│  └─ each game: hub_game_check(game, mounts) + g_object_notify(game, "state")
│     ├─ no path → Ready
│     ├─ hub_state_mount(mounts, path, &point)       longest mount point, any non-autofs there?
│     │  └─ hub_state_under(path, mount path)        length if inside, else 0
│     ├─ FALSE → Drive not connected, drive = copy of point
│     └─ g_file_test(path, EXISTS) → Ready / Not installed
└─ hub_library_save

rows: bind → hub_row_state + connect notify::state → hub_row_notify → hub_row_state; unbind → disconnect

GVolumeMonitor (hub_drives_watch, once at startup)
├─ volume-removed, mount-added, mount-removed → hub_drives_changed → hub_library_check
└─ volume-added → hub_drive_added
   ├─ hub_library_check
   └─ each game: hub_drive_wake(seen, game, library)  Drive not connected and drive not in the set yet
      └─ g_file_enumerate_children_async(drive)  → systemd mounts it in GIO's worker thread
         └─ hub_drive_woken → result freed → hub_library_check → rows turn Ready
```

| Piece | What | Where |
| --- | --- | --- |
| `t_game_state`, `state`, `drive` | the enum; the field; the mount point of a missing drive (owned, `NULL` otherwise, freed in `finalize`) | `structs.h`, `hub_game.c` |
| gio-unix | `gio-unix-2.0` added to both `pkg-config` lines, `<gio/gunixmounts.h>` in `structs.h` (with `<fcntl.h>` and `<glib/gstdio.h>`, moved from `gaming_hub.h`). `GUnixMountEntry` is a **current** mount (mtab), `GUnixMountPoint` an `fstab` line: same-looking getters, different types, and `node->data` is a `gpointer`, so the compiler doesn't catch a mix-up | `Makefile`, `structs.h` |
| `hub_state_under` | `"/"` → 1; not a prefix → 0; the character after the mount path must be `/` or the end | `library_state.c` |
| `hub_state_mount` | walks the list with the `mounts` parameter itself (a copy of the pointer: the caller keeps the head), keeps the longest match in `*point` (borrowed from the entry), `real` reset on a longer match and set by a non-`autofs` entry at the same length, so the order of the two stacked entries doesn't matter | `library_state.c` |
| `hub_game_check` | the only place that touches the disk, and only after the mount check; `hub_keep` copies or clears `drive` | `library_state.c` |
| `hub_library_check` | `g_unix_mount_entries_get(NULL)` (list and entries owned) → each game (`g_list_model_get_item` gives a **new reference**, given back each turn) → `g_list_free_full(…, (GDestroyNotify)g_unix_mount_entry_free)` | `library_state.c` |
| `state` property | `g_param_spec_int`, `G_PARAM_READABLE` only, so `set_property` is never called for it; `get_property` reads the field. `g_object_notify` only announces: the field is written directly | `hub_game_props.c` |
| Row | a third label; `hub_row_state` resets the opacity to 1 first (rows are reused), then 0.5 for anything not Ready; `Plug in %s` with `ft_strrchr(drive, '/') + 1`; `bind` connects `notify::state` with the row as data, `unbind` disconnects it with `g_signal_handlers_disconnect_by_data(game, row)` | `library_rows.c`, `library_build.c` |
| Start refused | `HUB_NOT_READY` line; the pick gives back its new reference before returning; `hub_launch` returns `FALSE`, so Start stays on the plan page | `library_pick.c`, `launch.c` |
| Volume monitor | `g_volume_monitor_get` (one reference, kept in `t_library.volumes`); in `hub_free_hub` the handlers are disconnected **before** the unref, because the monitor is shared in the process | `library_drives.c`, `utils.c`, `inits_2.c` |
| Background open | `g_file_new_for_path` (doesn't touch the disk), `g_file_enumerate_children_async` (the operation keeps its own reference, so the `GFile` is unreffed at once), `_finish` in the callback: an enumerator to unref, or an error to free (an unrelated disk: `No such device`, quiet). A `GHashTable` set (`g_str_hash`, `g_str_equal`, keys borrowed from the games) opens each drive once, not 47 times | `library_drives.c` |

**Found on the way:** `g_list_model_items_changed(store, 0, n, n)` with the **same** objects doesn't redraw anything: GTK's list view keeps the rows of items it already has and doesn't call `bind` again. That's why a row has to listen to its own game (6b). Refresh did redraw, because it builds new objects from the library file.

**Tests:** unplugged at startup → 47 Steam rows dimmed with `Plug in Steam2TB`, 27 dumps normal; only `umount` without unplugging → still Ready (the scan mounts the drive again: it is connected); hub open, safe unplug (`sudo umount /mnt/Steam2TB; and udisksctl power-off -b /dev/sda`) → the rows dim at once; plugged back in → normal after the spin-up, the window responsive meanwhile; a fake `Test Game (Europe) [TEST-1].iso` → Ready, deleted + Refresh → `Not installed`, double-click → `Test Game: not ready, not started` (then its section removed from `library.ini` by hand); Portal picked, drive unplugged on the plan page → Start refused; `make norm` clean; **0.0–0.5 % CPU, ~116 MB** at rest.

**Noted:** the first start after the disk has spun down waits a few seconds (the startup scan reads Steam2TB's manifests): a background startup scan is a v2 item. smartd's "unable to open ATA device" notifications came from unplugging (the disk wasn't there at its check); `smartctl -H` says PASSED.

Bugs on the way: `g_str_has_prefix`'s and `g_file_test`'s answers thrown away, the length of the wrong string, the root case returning `0`, `g_unix_mount_point_get_mount_path` (an `fstab` getter) on a mount entry, the entry itself given to `g_strcmp0` instead of its type, 26 lines (`node` dropped), branch 2 falling through into the disk test, `state` never set, a list freed before the loop, `t_hube`, `"volumes-removed"`, a space before a tab, `make` forgotten before a test.

Code `gaming_hub` `05db59b` … `620e7d4`.

## Step 12: the grid and the list / grid toggle (28 Nov, ~2.3 h)

The library has a **List / Grid** switch now. The grid shows the same 74 games as simple tiles: a 160 × 240 block with the source icon, the name under it, the platform tag and the state line. Tiles dim with **Plug in Steam2TB** like the rows. Double-click or Enter on a tile picks the game exactly like the list. The last view is remembered in `settings.ini`. Switching views keeps the selected game, scrolls to it and gives it the keyboard focus. Since this step, the selected game also stays selected after every rescan (Back to library, Refresh, between games). 11 pieces: decisions, the selection and the list split, the rename, the tiles, the grid, one pick for both views, the stack and the switcher, focus, saving, loading, keeping the selection, plus a fix for an older freeze found while testing.

### Decisions (28 Nov)

| # | Question | Decided | Rejected |
| --- | --- | --- | --- |
| 1 | How both views share one selection | **A. One `GtkSingleSelection`**, `g_object_ref` once before the second view: `gtk_list_view_new` and `gtk_grid_view_new` both take their model with **transfer full**, so each view owns one reference; the last one destroyed frees the selection, which frees the store. The selected game stays when switching, and step 13's filters go in once | B. Two selections on the same store (the selection lost when switching, both selections wrapping step 13's filters) |
| 2 | Where the views live | **A. An inner `GtkStack`** in the library page, children `"list"` and `"grid"`, each a scrolled window (a view scrolls only as the direct child of a `GtkScrolledWindow`: it's a `GtkScrollable`); no transition (fps rule); the child's name is the value saved | B. One scrolled window swapping its child (replacing it destroys the old view), C. both in a box, one hidden |
| 3 | The toggle and where it sits | **A. A `GtkStackSwitcher`** on the inner stack (`gtk_stack_add_titled` gives it "List" / "Grid"; no switching code), at the start of a `GtkCenterBox` row, Refresh at the end | B. Two grouped toggle buttons, C. one button that flips |
| 4 | The tile | **A.** A **160 × 240 slot** (2:3: Steam's covers and Dolphin's 160 × 224 fit at step 17 without the grid changing size), a plain block with the source icon at 64 px (`steam`, from the RPM; `applications-games-symbolic`, Adwaita's, for emulator games), then the name (2 lines, "…"), the platform tag and the state line **last**; dimmed when not Ready; `max-columns` 20 (GTK's default is 7: cells would stretch) and each tile centred in its cell. Name and state **under** the slot so they stay readable on covers; the platform tag tells the source on a cover too | B. Each emulator's own icon now (`icon=` in `platforms.ini`: noted for the styling step), C. height from the content (the grid would jump at step 17) |
| 4b | When covers come (asked while deciding 4) | **Straight after step 12**: nothing in steps 13–16 is needed for them, only the tiles; they were last by priority, not by need. The numbers stay (step 17 before 13), so the docs keep their numbering | covers inside step 12 (two sets of new things in one step, ~4–5 h) |
| 5 | Does the tile reuse the row's state code | **B. Yes, renamed**: `hub_row_state` / `_notify` / `_unbind` → `hub_item_state` / `_notify` / `_unbind` (they only use the widget's last child and opacity, and a grid's factory gets the same `GtkListItem`s) | A. Reused with the old names, C. copies for the tiles |
| 6 | How the grid's `activate` reaches the pick | **A. One handler for both**: `hub_library_activate(GtkWidget *self, …)`, `self` unused, the game read from `hub->library.selection`, where `position` counts (after step 13's filters too, never from the store) | B. Two thin handlers + a shared function (`library_pick.c` full), C. a copy with `gtk_grid_view_get_model` |
| 7 | The settings key and when it's saved | **A. `[library]` `view=list` / `view=grid` in `settings.ini`, saved at each switch**: loaded fresh with `G_KEY_FILE_KEEP_COMMENTS`, one key set, saved atomically; a missing file is fine, a broken one left alone (saving would replace the timer values) | B. Saved on quit (lost when killed), C. the timer's key file kept in memory (overwrites hand edits) |
| 8 | Keyboard in the grid | **A.** GTK gives arrows, Enter, Tab; on each switch the selected game is **scrolled into view with focus** (`GTK_LIST_SCROLL_FOCUS`), else focus stays on the switcher | B. GTK's defaults only, C. A + a shortcut |
| 9 | Coming back to the library always selected the first game (found during the step, added the same day) | **The game selected before a rescan is kept** (`t_library.last`, one reference) and the new object that is the same game (`hub_game_same`: source, then `id`, else `name`, the rule of `hub_library_key`) is selected again, then focused. First kept at the pick, changed after the Refresh test: a game only clicked wasn't kept | keeping the pointer (the rescan builds new objects), keeping `picked` (Back clears it) |

### The chain

```
hub_build_library_page
├─ GtkCenterBox row: GtkStackSwitcher (start) · Refresh (end)
└─ hub_build_library
   ├─ store → library file loaded → drives watched
   ├─ selection = gtk_single_selection_new(store)       the one reference: the list takes it
   ├─ inner stack (views)
   │  ├─ "list": hub_build_list → row factory, gtk_list_view_new(selection)
   │  └─ "grid": hub_build_grid → tile factory, g_object_ref(selection), gtk_grid_view_new(selection)
   ├─ hub_view_load      settings.ini view=grid → grid shown
   └─ notify::visible-child-name → hub_view_changed → hub_view_save + hub_view_focus
   (switcher pointed at the stack last)

both views' activate → hub_library_activate(self unused) → game from the selection → picked / plan / launch

every rescan (library shown, Refresh)
├─ last = the selected game (g_set_object)
├─ scans (folders on unplugged drives skipped: hub_state_present), fill, check, save
└─ hub_library_reselect → the same game selected again (hub_game_same) → hub_view_focus

tile: [slot 160 × 240: icon] [name, 2 lines] [platform] [state, last child]
bind → icon, texts, hub_item_state + notify::state (data: tile); unbind → hub_item_unbind
```

### Pieces

| Piece | What | Where |
| --- | --- | --- |
| Fields | `selection` (`GtkSingleSelection *`, borrowed: the views own it), `views` (the inner stack, borrowed: the page owns it), `last` (one reference owned, `g_set_object` to assign, `g_clear_object` in `hub_free_hub`); the struct re-aligned (`GtkSingleSelection` is the longest type now) | `structs.h`, `inits_2.c`, `utils.c` |
| List split | `hub_build_library` was at 5 locals: the list's factory, view and scrolled window moved into `hub_build_list` | `library_build.c` |
| Rename | `hub_item_state(GtkWidget *widget, …)`, `hub_item_notify`, `hub_item_unbind`: shared by rows and tiles | `library_rows.c` |
| Icons, by hand | `steam` (RPM, `hicolor` up to 256 px), `applications-games-symbolic` (Adwaita SVG). Found: Steam's per-game `steam_icon_<appid>` (48 px, only games with a desktop shortcut), a possible small fallback for step 17 | |
| Tile | `hub_tile_slot` (the `card` block, `set_size_request`, a `GtkImage` with `vexpand`: a `GtkImage` draws its icon in the middle of its space), `hub_tile_setup` (halign centre; the name with `set_wrap`, `set_lines` (works only with `set_ellipsize`), `set_max_width_chars` (a wrapping label otherwise asks for its whole text on one line) and centred justify), `hub_tile_bind` (all borrowed: `get_item` and `get_child` are transfer none; the icon set on every bind, tiles are reused) | `library_tiles.c` |
| Grid | `hub_build_grid`: the extra `g_object_ref` **before** `gtk_grid_view_new`, `gtk_grid_view_set_max_columns` 20 | `library_tiles.c` |
| One pick | `hub_library_activate(GtkWidget *self, …)`: `G_CALLBACK` casts any handler and both views pass an object pointer, so one function serves both signals; `hub_library_plan` split out (norminette counts the declarations and the blank line in the 25) | `library_pick.c` |
| Stack + switcher | `gtk_stack_add_titled` (the first child is shown until told otherwise), the switcher keeps its own reference to the stack | `library_build.c` |
| Focus | `hub_view_focus`: the visible scrolled window's child, `GTK_IS_GRID_VIEW` to pick `gtk_grid_view_scroll_to` or `gtk_list_view_scroll_to` (GTK 4.12+) | `library_view.c` |
| Save / load | `hub_view_save` (`load_from_file(…, KEEP_COMMENTS, &error) || g_error_matches(…, NOENT)`, then `set_string`, `g_clear_error`, `save_to_file`), `hub_view_changed`, `hub_view_load` (connected **after** the load, so restoring doesn't save) | `library_view.c` |
| Keep the selection | `hub_library_rescan` first keeps `gtk_single_selection_get_selected_item` in `last` (transfer none; `g_set_object` takes its own); `hub_library_reselect` walks the selection (each `get_item` given back), `gtk_single_selection_set_selected`, then focus. A rebuilt store lost the selection and `autoselect` picked the first game | `library_store.c`, `hub_game_props.c` |

### Fix: the rescan froze the window with Steam2TB unplugged (older bug, ~0.15 h)

Found while testing the grid: plan page on a present game, Steam2TB unplugged, **Back to library** → the window froze and GNOME offered Force Quit. Cause, from steps 8 and 10: the rescan opens every Steam library folder in the main loop, and touching the unplugged automount waits for the disk (`time ls /mnt/Steam2TB/SteamLibrary`: **4.3 s**, then `No such device`; `x-systemd.device-timeout=5s` in `fstab`). Step 10's "fails at once" was measured after a `umount` with the disk still connected. Fixed: `hub_state_present(path)` (the kernel's mount list, no disk touched, the step 10 rule: a real non-`autofs` mount holds the path) at the start of `hub_steam_library` and `hub_platform_folder`; a skipped library's games stay in `library.ini` and show `Plug in Steam2TB`. The slow first start after a spin-down (v2, background startup scan) is a milder form of the same wait and stays as noted.

**Tests:** list and grid on the same selection, switch keeps the game and focus, arrows go on from it; tiles 160 px, icons, names on 2 lines, platform, state; double-click / arrows + Enter on a tile picks; `view=grid` → opens on the grid, `view=tiles` → list + one line, no key → list, quiet; `settings.ini`'s timer values untouched; Back to library and Refresh keep the selected game (after the fix), in both views; Steam2TB safely unplugged with the grid shown → 47 tiles dimmed with `Plug in Steam2TB`, a pick refused; Back to library while unplugged → instant (after the fix); plugged back → normal; `make norm` clean; **0.2 % CPU at rest, ~118 MB** (+2 MB: the second view).

Bugs on the way: norminette's 25 lines counted with the declarations and the blank line (Claude's count left them out: `hub_library_activate` at 26), the second `set_child` instead of `set_vexpand`, `last` kept only at the pick (Refresh lost a clicked game), a header line one space short after the rename, `///` in `library.h`.

Code `gaming_hub` `27bde89` … `e95f6d0`.

## Step 17: covers (28 Nov, ~1.6 h)

Every tile now shows its game's cover: **72 of 74 games**, fitted inside the 160 × 240 slot without stretching. The two French GameCube discs have no cover file and show my wife's controller, which since this step is also the hub's app icon. Each cover is loaded once per run, already scaled, and kept in memory, so rescans, Refresh and scrolling never load it again. 7 pieces: look by hand, decisions, the cover path, the slot, loading one cover, the cache, checks; plus the controller as placeholder and app icon (asked during the step).

### Piece 1: by hand

| Source | Covers | Size | Where |
| --- | --- | --- | --- |
| Steam | 47 / 47 | 43 are 300 × 450 JPEGs, 4 are 600 × 900 **PNGs named `.jpg`** (all 2:3) | `library_600x900.jpg` for 40 games (39 directly in `<appid>/`, 1 a hash folder down), `library_capsule.jpg` for 7 (always a hash folder down) |
| Dolphin | 9 / 11 | 160 × 224 (5:7) | `~/.var/app/org.DolphinEmu.dolphin-emu/cache/dolphin-emu/GameCovers/<ID>.png`; none for the French `GLZF69`, `GSMF52` |
| PrimeHack | 3 / 3 | PNG | its **own** `~/.var/app/io.github.shiiion.primehack/cache/dolphin-emu/GameCovers/<ID>.png`: empty until "Download Game Covers from GameTDB" was switched on in PrimeHack (Config → Interface, 28 Nov) |
| PCSX2 | 13 / 13 | 512 × 736 (about 5:7) | `~/.var/app/net.pcsx2.PCSX2/config/PCSX2/covers/<serial>.jpg`; the 13th (`SLES-54423`, dumped after 22 Nov) fetched with Tools → Cover Downloader on 28 Nov |

- The cover folder depends on the **emulator**, not the console (PrimeHack's Metroids use PrimeHack's folder).
- The format must come from the file's content, never its name.
- All covers are on the internal SSD, so they show while Steam2TB is unplugged. Steam's 48 px `steam_icon_<appid>` icons (found at step 12) aren't needed.
- `file` on a JPEG prints the print density (`density 72x72`) before the pixel size: the **last** `NxN` is the size.

### Decisions (28 Nov)

| # | Question | Decided | Rejected |
| --- | --- | --- | --- |
| 1 | Where a game's cover path is found | **A. At scan time, stored.** Steam: found from the app id; emulators: a **`cover=` pattern** per `platforms.ini` section with `%i` = the game's ID (like `%f` in `command=`). Saved as `cover=` in `library.ini` and a seventh property on the game. `bind` only reads a field, no emulator names in the code, a game on an unplugged drive keeps its last `cover=` | B. at `bind` (folder reads in the main loop while scrolling), C. when `library.ini` is read into the list (`platforms.ini` isn't known there) |
| 2 | The widget | **A.** A `GtkPicture` (`GTK_CONTENT_FIT_CONTAIN`) next to the `GtkImage` in the slot, one of them shown | B. the slot's child swapped at each bind, C. a picture only (the 64 px icon blown up to 160 px) |
| 3 | Loading and scaling | **A.** `gdk_pixbuf_new_from_file_at_scale` to fit 160 × 240 (shape kept, format read from the content), then `gdk_memory_texture_new` on the pixel bytes: ~150 KB per cover, ~11 MB for 72 | B. full-size textures (~50 MB), C. `gdk_texture_new_for_pixbuf`: **deprecated since GTK 4.20**, a warning, so `-Werror` stops the build, D. glycin (a new library) |
| 4 | Where loading runs | First A (a `GTask` per tile); **changed to B after measuring** piece 5: in the main loop, cached. On the NVMe SSD the first screenful and fast scrolling showed no delay, and starting on the list or on the grid felt the same (the ⅓ s at startup is the scan). Background loading is noted in v2 for slow disks | A. background `GTask` per tile (threads for a delay that can't be felt), C. all covers loaded in the background after each rescan |
| 5 | The in-memory cache | **A.** A `GHashTable` in `t_library`, path → texture, both owned by the table, kept all run (a rescan never empties it); a failed load stored as `NULL` so it isn't retried; freed at exit. Against it: a cover that changes on disk shows after a restart | B. the texture on the game (every rescan builds new games: each return to the library would reload everything, and late results would land on dead objects), C. a size-limited cache |
| 6 | A disk cache | **A. None**: the sources are read once per run | B. own thumbnails in `~/.cache/gaming_hub/covers/` (+0.5–1 h for no visible gain), C. GNOME's shared thumbnail cache (128 / 256 px only) |
| 7 | The details | (a) the key is `cover=`; (b) optional and quiet when missing; (c) the file is checked at scan time and `cover=` stored only when it exists, else the key is removed (so the two French discs never try, and a dump without an ID gets none); (d) Steam: `library_600x900.jpg` directly, then one folder down, then `library_capsule.jpg` the same two ways | `covers=`; a missing key skipped with a line; stored always |
| 8 | The placeholder (asked during the step) | **A.** My wife's controller for **every** tile without a cover, installed as the app's icon by `make install` (`ch.bitminded.GamingHub.svg` in `~/.local/share/icons/hicolor/scalable/apps`) and looked up by name; the `.desktop` file uses it too | B. compiled into the program (a GResource: the styling step), C. loaded from the repo's path (breaks once installed) |

### The chain

```
every rescan
├─ hub_steam_app_add → hub_steam_cover(id)            library_600x900.jpg, then library_capsule.jpg
│  └─ hub_steam_cover_find(dir, name)                  <appid>/<name>, else <appid>/<hash>/<name>
├─ hub_platform_add → hub_platform_cover(pattern, id)  cover= with %i replaced, kept only if the file exists
└─ hub_library_remember                                cover= written, or removed when NULL
fill: hub_library_entry                                cover= → game->cover

tile: [slot: controller | picture (contain)] [name] [platform] [state]
bind → hub_tile_cover(slot, game, covers)
       └─ hub_cover_get(covers, path)                  in the table → borrowed; else loaded once and stored
          └─ hub_cover_load(path)                      pixbuf at scale → memory texture
```

### Pieces

| Piece | What | Where |
| --- | --- | --- |
| `cover` property | a seventh string: struct field, `GAME_PROP_COVER`, `t_game_info.cover` (borrowed), `HUB_GAME_COVER`, init / finalize / new / install / set / get; written by `hub_library_remember`, read by `hub_library_entry`. **Trap (as with `command`):** both scanners must set `info.cover` | `structs.h`, `defaults.h`, `hub_game.c`, `hub_game_props.c`, `library_entry.c`, `library_file.c` |
| `hub_steam_cover_find` | the name directly in the folder, else in each entry one level down (an entry that is a file fails the test by itself); `g_clear_pointer` frees and clears in one call; the `GDir` closed on both ways out | `steam_cover.c` |
| `hub_steam_cover` | the app's folder under the home folder (`HUB_STEAM_COVERS`), the tall name first, then the capsule | `steam_cover.c` |
| `hub_platform_cover` | no pattern or no ID → `NULL`; C has no "replace", so `g_strsplit` at `%i` and `g_strjoinv` with the ID; kept only if `g_file_test` says it's a regular file. Called **after** the disc check, which can fill in the ID | `paths.c` |
| `t_platform.cover` | the section's pattern, owned, `~/` expanded, not required | `platforms.c` |
| Slot | a `GtkPicture` (contain, `vexpand`, hidden) as the slot's last child; the controller set once, at setup | `library_tiles.c` |
| `hub_tile_cover` | the texture from the cache when the game has a cover; the paintable set on **every** bind (`NULL` included, so a reused tile keeps nothing); icon or picture shown by whether there **is a texture**, so a failed load shows the controller | `library_tiles.c` |
| `hub_cover_load` | 25 lines, 5 locals: pixbuf at scale, `GDK_MEMORY_R8G8B8` or `R8G8B8A8` (`gdk_pixbuf_get_has_alpha`), `gdk_pixbuf_read_pixel_bytes`, `gdk_memory_texture_new` with the rowstride (a row can be padded); `bytes` and `pixbuf` unreffed; one line for a broken file | `covers.c` |
| `hub_cover_get` | `g_hash_table_lookup_extended` tells "not loaded yet" from "stored as `NULL`" (plain `lookup` can't); a miss loads and inserts a **copy** of the path; returned borrowed | `covers.c` |
| `hub_cover_free` | the table's value free (`GDestroyNotify`, so no cast), `NULL`-safe | `covers.c` |
| `t_library.covers` | `g_hash_table_new_full(g_str_hash, g_str_equal, g_free, hub_cover_free)` in `hub_build_library`, before the grid; the grid factory's `bind` user data; `g_hash_table_destroy` through `g_clear_pointer` at exit in `hub_gfree_hub` (the three `g_clear_object` moved there too, for the 25 lines) | `library_build.c`, `library_tiles.c`, `utils.c`, `inits_2.c` |
| App icon | `make install`: `remote_icon.svg` → `ch.bitminded.GamingHub.svg` (644), `gtk-update-icon-cache`, `Icon=ch.bitminded.GamingHub`; `make uninstall` removes it. `HUB_ICON_GAME` is the app id, `HUB_ICON_STEAM` removed. Replacing `remote_icon.svg` and running `make install` again changes the logo (no rebuild) | `Makefile`, `defaults.h` |

**Tests:** `cover=` lines in `library.ini`: 0 with the property only, 47 after Steam (the folder-down 600 × 900 and a capsule-only game checked), 72 after the emulators, none for `GLZF69`; the grid with covers fitted (screenshot `assets/historic/library_done/covers_showing.png`), the controller on the two French discs and in the app grid; no delay at startup (list and grid start alike), no stutter scrolling, Refresh clicked fast lags only a little (the rescan); `make norm` clean; **0.0–0.5 % CPU at rest, ~136 MB** (+18 MB: the 72 covers and the image loaders).

**Noted:** a cover that changes on disk shows after a hub restart (the cache is kept all run); background loading for slow disks is in the v2 plan; Heroic's covers when that source comes.

Bugs on the way: two spaces before an `=`, the visibility lines left after the `if` block (a failed load would show an empty card instead of the controller), `hub_tile_cover` called twice in `bind`, the header block named `library_steam_cover.c`. Claude's first size check read the JPEG density instead of the size.

Code `gaming_hub` `6e95109` … `9e1f608`.

## Step 15: add a game by hand (28 Nov, ~1.3 h)

A game the scanners can't find is added from the library page: **"Add a game…"** opens a small dialog (name, command, platform, cover), the game is saved as a `[manual:…]` section in `library.ini`, so it stays listed and survives every rescan, and it starts like an emulator game (`gamemoderun` in front, the process watched, back to Between Games when it closes). Jak and Daxter, Jak II and Jak 3 (OpenGOAL) are in the list and the grid with their box art: **77 games**. Done right after step 17 (decided 28 Nov, 22:41: nothing in steps 13–14 is needed for it); the step numbers stay.

| # | Piece | State |
| --- | --- | --- |
| 1 | Look by hand: OpenGOAL's install, the launcher's real command, cover art | done (~0.1 h) |
| 2 | Decisions | done (~0.2 h) |
| 3 | `hub_manual_save`: refuse a duplicate, write the game, rescan | done (~0.05 h) |
| 4 | The dialog window and its fields, the button on the library row | done (~0.4 h) |
| 5 | Getting the values back: the Add handler and its checks | done (~0.3 h) |
| 6 | The button on the library row | done inside piece 4 |
| 7 | Launching a manual game | done: no code change needed |
| 8 | The cover field: "Choose…" with a `GtkFileDialog` (+ the three covers downloaded) | done (~0.15 h) |
| 9 | Tests, `library.ini`, CPU / RAM, review | done (~0.1 h) |

### Piece 1: by hand

The launcher (AppImage 2.11.2, install folder `~/Emulation/ports/opengoal`, tooling v0.3.9) runs one program for all three games; its command line read from `/proc/<pid>/cmdline` while Jak 1 ran:

| # | Argument | Meaning |
| --- | --- | --- |
| 0 | `…/opengoal/active/bin/gk` | the launcher's **own copy** of the active tooling (plain files dated 5 Nov, not links): replaced when the launcher updates, so this path stays right; `versions/official/v0.3.9/gk` would go stale |
| 1 | `-v` | verbose: hundreds of `[debug]` lines |
| 2–3 | `--proj-path …/opengoal/active/jak1/data` | this game's build |
| 4–5 | `--game jak1` | which game (`jak2`, `jak3` for the others; checked by starting both from the hub) |
| 6–8 | `-- -boot -fakeiso` | `--` ends `gk`'s options; the game boots straight from the unpacked disc |

- Run from the terminal with `env -C ~ gamemoderun …` (another working folder, GameMode in front, no launcher): boots normally (settings and saves come from absolute paths in `~/.config/OpenGOAL/<game>/`), returns **when the game window closes** with exit code `0` (the game's own `GOAL Runtime Shutdown (code 2)` line is not the exit code). So the step 8 process watch fits, and the working folder doesn't matter.
- No file to open: no `%f`, no `path=` → always Ready (`hub_game_check`).
- No cover art on disk (the launcher's pictures are inside the AppImage). Covers downloaded by hand from the source PCSX2's Cover Downloader uses (`xlenore/ps2-covers`, `covers/default/<serial>.jpg`) into `~/Emulation/covers/opengoal/` (`SCES-50361`, `SCES-51608`, `SCES-52460`, the serials from the ISO names in `~/Emulation/roms/opengoal`): three 512 × 736 JPEGs, the same as the 13 PCSX2 covers.

### Decisions (piece 2, 28 Nov)

| # | Question | Decided | Rejected |
| --- | --- | --- | --- |
| 1 | Fields | **A.** name, command, platform tag, cover (optional) | B. name + command only (`Manual` tag, no cover), C. no cover until step 16 |
| 2 | Section key | **A.** `manual:` + the name escaped (`[manual:Jak%20II]`): `hub_library_key` already builds it when `id` is `NULL`; a duplicate is one `g_key_file_has_group`; step 16 edits values inside the section, never its name | B. a counter (`manual:1`), C. a random id (`g_uuid_string_random`): both hide duplicates |
| 3 | Checks at Add | **A.** (1) name, command, platform not empty (spaces alone = empty); (2) no section with that key; (3) the command splits (`g_shell_parse_argv`, the launch's own split) and its first word is a program (`g_find_program_in_path`: a full path, or a name in `PATH`); (4) a cover, when given, is a regular file. The message shows **in the dialog** (the hub usually runs from the app menu, no terminal), which stays open. `~` is **not** expanded (no shell): a `~` program fails check 3, a `~` argument passes and fails at launch, so the hint says "full path, no ~, no gamemoderun" | B. only (1) and (2), C. a test run of the command |
| 4 | The button | **B.** "Add a game…" in the top row's empty **centre** slot | A. next to Refresh (a box, a sixth local), C. under the list |
| 5 | The dialog | **A.** a plain modal `GtkWindow` (`GtkDialog` is deprecated since 4.10, and GTK 4 has no "run and wait"), **new at each click**, transient for the hub's window (`gtk_widget_get_root` on the clicked button), destroyed by Add / Cancel; borrowed widget pointers in a `t_manual` struct inside `t_library`; a **weak pointer** (`g_object_add_weak_pointer`) sets `t_manual.window` back to `NULL` however the window goes (the title bar's ✕ runs no code of ours) | B. built once, hidden / shown (`hide-on-close`), C. widgets hung on the window with `g_object_set_data` |
| 6 | The cover field | **B.** the entry + **"Choose…"**, a `GtkFileDialog` limited to images that writes the path into the entry | A. typed path only, C. picker only |
| 7 | Edit / remove | **A.** at step 16: its Edit game dialog edits any game, plus **Remove for manual games only**; until then `library.ini` by hand with the hub closed | B. Remove now, C. the Add dialog reused for editing |
| 8 | Details | (a) the platform is required (rows and tiles hand it to `gtk_label_set_text`); (b) commands typed **without `-v`**; (c) after saving, `hub_library_rescan` (fill, states, save, selection kept; the new game at the end of the list); (d) the message in a label between the fields and the buttons | |

### The chain

```
"Add a game…" (library row, centre)   → hub_manual_open(hub)
  window: modal, transient, weak pointer → t_manual.window, 600 px wide
  └─ hub_manual_build                     grid: hub_manual_entry × 4 (+ "Choose…" on the cover row), message label,
     └─ hub_manual_buttons                Cancel → hub_manual_close (destroy) | Add → hub_manual_add
"Choose…" → hub_manual_choose            GtkFileDialog, filter image/*, gtk_file_dialog_open(…, hub_manual_chosen)
            hub_manual_chosen            _finish → GFile → path → the cover entry (only if the window still exists)
Add → hub_manual_add
  ├─ hub_manual_read                      4 × hub_manual_text (trimmed owned copy, NULL when empty) + source / id / path
  ├─ hub_manual_problem                   checks 1, 3 (hub_program_exists), 4
  ├─ hub_manual_save                      check 2 (g_key_file_has_group) → hub_library_remember → hub_library_rescan
  ├─ hub_manual_forget                    the four copies freed on every path
  └─ message shown, dialog kept | gtk_window_destroy
Start → hub_launch → hub_launch_emulator  (unchanged: any source but Steam; no %f in the command, no path → Ready)
```

### Pieces

| Piece | What | Where |
| --- | --- | --- |
| `hub_manual_save` | the key built as the save will build it; known → `FALSE` before anything is written (`hub_library_remember` would overwrite an existing game's keys); else remember + rescan, `TRUE` | `library_entry.c` |
| `t_manual` | `window`, `name`, `command`, `platform`, `cover`, `message`: **borrowed** (GTK owns the window, the window its children), set to `NULL` in `hub_library_init`, nothing to free | `structs.h`, `inits_2.c` |
| `hub_manual_entry` | one `GtkGrid` row: label (right-aligned, column 0) + entry (placeholder hint, `hexpand`, column 1); returns the entry, borrowed (the grid owns both) | `manual_dialog.c` |
| `hub_manual_close` | Cancel: `gtk_window_destroy` | `manual_dialog.c` |
| `hub_manual_buttons` | Cancel / Add at the right, Add with the theme's `suggested-action` class; Cancel gets `&hub->library.manual`, Add the whole hub | `manual_dialog.c` |
| `hub_manual_build` | the vertical box: the grid (row and column spacing 6), "Choose…" in column 2 of the cover row, the message label (`gtk_label_new(NULL)`), the buttons | `manual_dialog.c` |
| `hub_manual_open` | the window (title `HUB_MANUAL_TITLE`, modal, transient for `gtk_widget_get_root(self)`, destroyed with its parent, 600 px default width), the weak pointer, 12 px margins, `gtk_window_present` | `manual_dialog.c` |
| Texts | `HUB_MANUAL_BUTTON`, `HUB_MANUAL_TITLE` (the plan's "Game not showing? Add it manually"), four `HUB_HINT_…`, four `HUB_MANUAL_…` messages | `defaults.h` |
| `hub_manual_text` | `gtk_editable_get_text` (borrowed) → `g_strdup` → `g_strstrip` (in place, same pointer); empty → freed, `NULL` | `manual_add.c` |
| `hub_manual_read` | all **seven** `t_game_info` fields set (the step 8 / 17 trap): `GAME_MANUAL`, `id` and `path` `NULL`, four owned copies in `const` fields | `manual_add.c` |
| `hub_manual_problem` | checks 1, 3, 4 in order (3 only once 1 says `command` isn't `NULL`); returns a string literal or `NULL` | `manual_add.c` |
| `hub_program_exists` | `g_shell_parse_argv` (count and error `NULL`; nothing allocated on failure) → `g_find_program_in_path(words[0])` → both freed | `paths.c` |
| `hub_manual_forget` | the four copies freed; `(gpointer)` casts because `g_free` would drop the `const` (a warning, so a failed build with `-Werror`) | `manual_add.c` |
| `hub_manual_add` | read, check, save, forget on every path, then the message (dialog kept, the typing too) or `gtk_window_destroy`; `info` a struct on the stack | `manual_add.c` |
| `hub_manual_chosen` | the `GAsyncReadyCallback`: `gtk_file_dialog_open_finish` (`NULL` error: a cancel is `GTK_DIALOG_ERROR_DISMISSED`), `g_file_get_path` (can be `NULL` for a non-local file), the entry set only if `t_manual.window` isn't `NULL` (the weak pointer), path freed, file unreffed | `manual_cover.c` |
| `hub_manual_choose` | `GtkFileDialog` titled "Choose a cover", a `GtkFileFilter` "Images" with `image/*` (`gtk_file_filter_add_pixbuf_formats` is **deprecated since GTK 4.20**, found by me while typing), set as the default filter and unreffed, opened modal over the Add dialog, unreffed (the running picker keeps its own reference) | `manual_cover.c` |
| The button | `HUB_MANUAL_BUTTON` in the `GtkCenterBox`'s centre slot, `clicked` → `hub_manual_open` with the hub (`hub_build_library_page` 21 lines, 5 locals) | `library_build.c` |

Three new files (`manual_dialog.c` 5 functions, `manual_add.c` 5, `manual_cover.c` 2) in the Makefile; `paths.c` 3, `library_entry.c` 4.

My three entries:

```ini
[manual:Jak%20and%20Daxter%20-%20The%20Precursor%20Legacy]
source=2
name=Jak and Daxter - The Precursor Legacy
platform=OpenGOAL
command=/home/tomswb/Emulation/ports/opengoal/active/bin/gk --proj-path /home/tomswb/Emulation/ports/opengoal/active/jak1/data --game jak1 -- -boot -fakeiso
cover=/home/tomswb/Emulation/covers/opengoal/SCES-50361.jpg
```

(`[manual:Jak%20II%20-%20Renegade]` and `[manual:Jak%203]` the same with `jak2` / `jak3` and their covers.) No `id=` and no `path=`: removed by `hub_library_set` for `NULL`.

**Tests:** the dialog (screenshot `assets/historic/library_done/first_add_game_window.png`), modal over the hub, fresh fields at each open, Cancel and ✕ close it; every check fails with its message and the dialog kept (all empty, spaces only, a `~` program, a missing cover file, then Jak 3 a second time); the picker (cancel leaves the entry, a pick fills the path); Jak 1, II and 3 added with covers → 77 games, box art in the grid, each started from the hub (plan page → Start → game → closed → Between Games), still listed with covers after a restart; no `CRITICAL`; `make norm` clean; **0.0 % CPU at rest, ~132 MiB** (unchanged).

**Noted:** Enter in a field doesn't press Add yet (`gtk_window_set_default_widget` + `gtk_entry_set_activates_default`) and the message isn't red (the theme's `error` class): styling step or step 16. The duplicate check only compares manual names: a manual "Portal" next to Steam's Portal is allowed (two sources). A cover file moved away shows the controller (the load fails once, stored as `NULL`).

Bugs on the way: `hub_manual_text`'s test the wrong way round (`== '\0'`: a typed name would have read as empty); `gtk_file_filter_add_pixbuf_formats` deprecated (caught by me before compiling).

Code `gaming_hub` `4e238a1`.

## Step 13: search, filters, A–Z sort (29 Nov, ~1.8 h)

A second row under the top row finds a game fast in the list and the grid: a **search box** (case and accents ignored, each typed word starts a word of the name), three drop-downs (**platform**, built from the games; **source**; **state**) and **Reset filters**; every game sorted **A–Z**. Typing anywhere on the library page goes into the search box. The search and the three choices are remembered in `settings.ini` next to `view=`, so the list comes back filtered the same way after the plan page or a restart. Games join or leave the list live when a drive is plugged in or out. Screenshot: `assets/historic/library_done/filters_done.png`.

| # | Piece | State |
| --- | --- | --- |
| 1 | Decisions (the model chain + 8 questions) | done 29 Nov, 00:03–00:14 |
| 2 | The chain with A–Z: `hub_library_chain` | done (from 08:33) |
| 3 | The second row with the search box, typing caught on the page | done |
| 4 | The search filter (`hub_search_match`, `hub_filters_apply`) | done (a crash fixed: below) |
| 5 | The Source drop-down and the reusable `hub_build_choice` | done |
| 6 | The State drop-down | done |
| 7 | The list follows state changes (drives) | done |
| 8 | The Platform drop-down, built from the games at each rescan | done |
| 9 | The picked platform kept by name across a rescan | done |
| 10 | Saving: `hub_view_save` → `hub_settings_save` (five keys) | done |
| 11 | Loading at startup | done |
| 12 | Reset filters | done |
| 13 | Scrolling to the selected game after a filter change, focus left alone | done |
| 14 | Review, clean-up | done |

### Decisions (29 Nov, 00:03–00:14 and during the pieces)

| # | Question | Decided | Rejected |
| --- | --- | --- | --- |
| 0 | Model chain | **A.** `GListStore` → `GtkFilterListModel` (a `GtkEveryFilter`) → `GtkSortListModel` → the shared `GtkSingleSelection`: the sorter only orders what passes, and step 16's group-by sorter replaces only the sorter at the end | B. sort, then filter (same result, all 77 sorted every time) |
| 1 | Where the controls go | **A.** a second row: the search box stretching on the left, then the drop-downs, Reset at the end | B. squeezed into the full top row |
| 2 | Search match | **A.** a custom filter with `g_str_match_string` on the name: case and accents ignored ("asterix" finds "Astérix"), each typed word must start a word of the name ("jak", "mario gal"; not "rix") | B. `GtkStringFilter` (anywhere in the name, case only) |
| 3 | Drop-down choices | **A.** platforms built from the games at each rescan (OpenGOAL, PrimeHack appear by themselves), source and state from fixed lists; "All …" first | B. all fixed |
| 4 | A–Z | **A.** a `GtkStringSorter` on `name`, case ignored, no special handling for "The" or numbers ("007 – Nightfire" first) | B. articles skipped, numbers by value |
| 5 | Remember? | **B.** the search and the three choices saved in `settings.ini` like `view=`, **plus a Reset filters button**; the search text saved too. Steps 14 and 16 add one key and one Reset line per new filter. Coming back from the plan page needs nothing: the widgets live as long as the hub | A. start unfiltered at each launch |
| 6 | Selected game filtered out | **A.** GTK selects a nearby game, then it is scrolled into view | B. remember it and select it again when it reappears |
| 7 | A state changes (drive) | **A.** the list follows at once: one `gtk_filter_changed` after each check round | B. only at the next rescan |
| 8 | Typing to search | **A.** `gtk_search_entry_set_key_capture_widget` on the library page | B. click into the box first |

Also decided on the way: a `GtkSearchEntry` in a plain row, not a `GtkSearchBar` (the bar slides in and out: it would hide the drop-downs, and a remembered filter would be invisible); the handlers connected with **`g_signal_connect_swapped`**, so one function (`hub_filters_apply`) is the handler of the search box and of all three drop-downs and Reset needs only to set values; choices saved **by name** (readable, a new source at the end in v2 doesn't break anything, and one find-by-name serves the three drop-downs).

### The chain

```
library.games (GListStore, filled by the rescan)
└─ GtkFilterListModel  ← library.filters (GtkEveryFilter, borrowed): search, platform, source, state (custom filters)
   └─ GtkSortListModel ← GtkStringSorter on "name"     library.sorted (borrowed; step 16 swaps the sorter)
      └─ GtkSingleSelection (library.selection) → list view + grid view

second row (hub_build_library_tools, inserted after the top row once the chain exists)
  search entry   "search-changed"   ─┐
  Platform / Source / State           ├─ swapped → hub_filters_apply(library)
    "notify::selected"               ─┘     gtk_filter_changed(every, DIFFERENT) → hub_settings_save → hub_view_focus(NONE)
  Reset filters  "clicked" → hub_filters_reset: the three drop-downs to 0, search emptied (their own signals apply + save)
hub_library_check (drives, rescan)  → gtk_filter_changed only (no save, no scroll)
hub_library_rescan                  → … check → hub_platforms_list (rebuilt, the picked name kept) → save → reselect
startup: hub_filters_load           → settings.ini read once into a GKeyFile, then the four values set
```

Positions now count in the filtered, sorted list. Nothing had to change for that: `hub_library_activate`, `hub_library_reselect` and `hub_view_focus` already went through the selection.

### Pieces

| Piece | What | Where |
| --- | --- | --- |
| `t_library` | `filters` (`GtkEveryFilter *`), `sorted` (`GtkSortListModel *`), `search`, `platform`, `source`, `state` (`GtkWidget *`): all **borrowed** (the filter model owns the filter, the selection the sort model, the row the widgets), `NULL` in `hub_library_init` (now 24 lines: the next field needs a second init function) | `structs.h`, `inits_2.c` |
| `hub_library_chain` | empty `GtkEveryFilter` (lets everything through) → `gtk_filter_list_model_new` (takes the store and the filter) → `gtk_property_expression_new(hub_game_get_type(), NULL, "name")` → `gtk_string_sorter_new` (takes the expression; ignores case by default) → `gtk_sort_list_model_new` (takes both) → `gtk_single_selection_new` (takes the sort model). No unref: each object belongs to the next | `library_build.c` (full at 5) |
| `hub_build_library_tools` | the row: search entry (`hexpand`, placeholder `HUB_SEARCH_HINT`, key capture on the page), its custom filter appended to `filters`, the three drop-downs, Reset, then `hub_filters_load`. Inserted with `gtk_box_insert_child_after` **after** `hub_build_library`, because the filters must exist (24 lines) | `library_tools.c` |
| `hub_search_match` | a `GtkCustomFilterFunc`: the entry's text (borrowed), empty → `TRUE`, else `g_str_match_string(text, name, TRUE)` | `library_tools.c` |
| `hub_filters_apply` | the one handler (connected swapped): `gtk_filter_changed` on the every filter (`GTK_FILTER_CHANGE_DIFFERENT`: typing narrows, deleting widens), save, scroll | `library_tools.c` |
| `hub_filters_load` | `settings.ini` loaded once; `hub_choice_pick` × 3, then the search text with `gtk_editable_set_text`. The saves fired while setting are harmless: the values come from the `GKeyFile` in memory | `library_tools.c` |
| `hub_build_choice` | a drop-down from a `;` list (`g_strsplit` → `gtk_drop_down_new_from_strings`, which copies → `g_strfreev`), stored in a slot (4th parameter), its custom filter (data: the drop-down, borrowed) appended, `notify::selected` connected swapped | `library_choices.c` |
| `hub_source_match`, `hub_state_match` | choice 0 → `TRUE`; else `(guint)field + 1 == picked` (the cast for `-Wsign-compare`); the texts in `HUB_SOURCE_CHOICES` / `HUB_STATE_CHOICES` must follow the enums' order | `library_choices.c` |
| `hub_choice_name` | the picked choice's text, borrowed (`""` when nothing is picked: `g_key_file_set_string` refuses `NULL`) | `library_choices.c` |
| `hub_choice_pick` | a saved name found with `gtk_string_list_find` (GTK 4.18+; `G_MAXUINT` when missing) and selected; with `add` (platform only) a missing name is appended as a placeholder, because the platform list is still empty at startup | `library_choices.c` (full at 5) |
| `hub_platform_match` | choice 0 or nothing picked → `TRUE`; else the game's platform equals the picked string | `library_platforms.c` |
| `hub_platforms_names` | every game's platform once (`g_ptr_array_find_with_equal_func` + `g_str_equal`), A–Z with `g_ptr_array_sort_values` + `g_strcmp0`, `NULL`-ended; the strings **borrowed** from the games (the store keeps them alive), the array the caller's | `library_platforms.c` |
| `hub_platforms_list` | after each rescan: the picked name copied, everything after "All platforms" replaced in one `gtk_string_list_splice`, the name found again (missing → 0). Without the copy it only seemed to work: the drop-down keeps a **position**, right only while the list before it doesn't change (tested with a manual "AmigaTest" on platform "Amiga") | `library_platforms.c` |
| `hub_filters_reset`, `hub_build_reset` | the three drop-downs to 0, the search to `""`; the button connected swapped | `library_reset.c` |
| `hub_settings_save` / `hub_settings_put` | `hub_view_save` renamed: one write for the whole `[library]` section, `view`, `search`, `platform`, `source`, `state` (choices by name) | `library_view.c` (full at 5) |
| `hub_view_focus` | a `GtkListScrollFlags` parameter: `GTK_LIST_SCROLL_FOCUS` for the view switch and the rescan, `GTK_LIST_SCROLL_NONE` after a filter change (scrolls without taking the focus out of the search box); nothing selected → focus only when asked | `library_view.c` |
| `hub_library_check` | one `gtk_filter_changed` after the loop: a filter model doesn't watch its items' properties, so `notify::state` alone never re-filters | `library_state.c` |
| Texts and keys | `HUB_SEARCH_HINT`, `HUB_SOURCE_CHOICES`, `HUB_STATE_CHOICES`, `HUB_NOTIFY_CHOICE`, `HUB_PLATFORM_ALL`, `HUB_RESET_LABEL`, `HUB_SEARCH_KEY`, `HUB_PLATFORM_KEY`, `HUB_SOURCE_KEY`, `HUB_STATE_KEY` | `defaults.h` |

Four new files (`library_tools.c` 4 functions, `library_choices.c` 5, `library_platforms.c` 3, `library_reset.c` 2) in the Makefile.

```ini
[library]
view=grid
search=jak
platform=PS2
source=All sources
state=Ready
```

**Tests:** A–Z in both views ("007 – Agent Under Fire" first); "jak", "mario gal", "asterix" (finds Astérix), "rix" (nothing); each drop-down alone and combined with the others and a search; unplugging Steam2TB with "Ready" picked (its games leave and come back live); the picked platform kept after Refresh, the plan page and a new manual platform; `settings.ini` written with the five keys, timer values and comment kept; a restart restores everything; `platform=Amiga` and `source=Bogus` fall back to "All"; no `[library]` section → all "All", list view; Reset; typing anywhere goes into the box, the focus stays there while the list shrinks; `make norm` clean.

**Bugs on the way:** the search box connected with `g_signal_connect` instead of `_swapped` (the handler got the entry as its `t_library *`: a crash on the first search; the drop-down, connected swapped, worked), a leftover `gtk_box_append(row, hub->library.platform)` before the platform drop-down existed (a `CRITICAL` at each start), the enum-order comments placed under the wrong define.

Code `gaming_hub` `021e69a`, `6893ef2`, `d5fdc6b`, `2afa477`.

## Step 14: Hide + Show hidden (29 Nov, ~0.8 h)

Games I don't want to see can be hidden without losing their entry. **Hide** (in the second row, after Reset filters) acts on the selected game and only works on a **Not installed** one; **Show hidden** brings hidden games back into the list, dimmed with "Hidden" on their state line, and the same button then reads **Unhide**. Hiding writes `hidden=true` into the game's section of `library.ini` instead of deleting it (Steam would bring it back after a reinstall, and a rescan never touches the key); a hidden game found **Ready** again unhides itself. Show hidden is remembered in `settings.ini` and cleared by Reset filters. Screenshot: `assets/historic/library_done/hidden_button_in.png`.

| # | Piece | State |
| --- | --- | --- |
| 1 | Decisions (10 questions) | done 29 Nov, 10:21–10:30 |
| 2 | The flag: `hidden` on the game, read from `library.ini` | done |
| 3 | Room in `t_library` (`hub_manual_init` split out), the hidden filter, the Show hidden check button | done |
| 4 | "Hidden" on the state line | done |
| 5 | Show hidden saved and loaded, cleared by Reset | done |
| 6 | `hub_hide_set`, the Hide button and its handler | done |
| 7 | The button follows the selection (Hide / Unhide, on / greyed out) | done |
| 8 | Automatic unhide when a hidden game is Ready again | done |
| 9 | Clean-up, checks, review | done |

### Decisions (29 Nov, 10:21–10:30)

| # | Question | Decided | Rejected |
| --- | --- | --- | --- |
| 1 | Where Hide lives | **A.** one button in the second row, after Reset, acting on the selected game, greyed out unless it's Not installed (mouse and keyboard) | B. a right-click menu on rows and tiles (`GtkPopoverMenu`, a gesture in both factories, an action): a step of its own; C. the Delete key (invisible, and reads as removing: step 16's Remove is the real one) |
| 2 | Unhide | **A.** the same button reads "Unhide" for a hidden game, whatever its state | B. a separate button |
| 3 | The flag in the file | **A.** `hidden=true` only while hidden, the key removed when unhidden; `hub_library_remember` never writes it, so rescans keep it | B. `hidden=false` on every game |
| 4 | Field or property | **A.** a `gboolean` field only; after a hide / unhide the rows are redrawn with `g_object_notify(game, "state")` (the state line is what changes), so the full `hub_game_props.c` stays as it is | B. a read-only `hidden` property with its own notify (two more connects, `hub_game_install_props` at 25 lines) |
| 5 | Filter and toggle | **A.** a custom filter in the every filter, a `GtkCheckButton` "Show hidden" at the end of the row | B. a `GtkToggleButton` (two lookalike buttons next to each other) |
| 6 | Remembered, Reset | **A.** `hidden=true/false` in `[library]`, Reset unticks it | B. not saved / not reset |
| 7 | Look when shown | **A.** dimmed (never Ready), "Hidden" on the state line | B. "Hidden · Not installed" |
| 8 | Automatic unhide | **A.** in `hub_library_check`, after each game's check: hidden + Ready → unhidden and saved at once (every rescan and drive change); an unplugged drive keeps it hidden | B. only at rescan |
| 9 | Platform list | **A.** counts every game, hidden ones too (as before) | B. skip hidden games (rebuilt at each hide, unhide and toggle) |
| 10 | Selection after Hide | **A.** GTK picks a nearby game (step 13's 6A), scrolled into view **with focus** (the button may turn grey under the pointer) | B. without focus |

### The chain

```
library.ini  [steam:400]  … hidden=true          (only while hidden; remember never writes it)
   └─ hub_library_entry → game->hidden (g_key_file_get_boolean, missing → FALSE)

second row: … Reset filters │ [Hide/Unhide] [☐ Show hidden]     (hub_build_hidden, one box)
  Show hidden "toggled"         ─ swapped → hub_filters_apply   (re-filter, save settings, scroll)
  hidden filter (in the every filter): not hidden, or Show hidden ticked
  Hide "clicked"                ─ swapped → hub_hide_clicked
       selected game, NULL / visible-and-not-Not-installed → nothing
       → hub_hide_set(library, game, !hidden) → hub_view_focus(FOCUS)
  selection "notify::selected-item" ─ swapped → hub_hide_update  (label, sensitive)

hub_hide_set: section name (hub_library_key) → key set / removed → field → library.ini saved
              → g_object_notify("state") (rows redraw) → gtk_filter_changed → hub_hide_update
hub_library_check: per game, after hub_game_check: hidden && Ready → hub_hide_set(FALSE);
                   after the loop: gtk_filter_changed, hub_hide_update
```

### Pieces

| Piece | What | Where |
| --- | --- | --- |
| `t_hub_game.hidden` | `gboolean`, `FALSE` in `hub_game_init`, read in `hub_library_entry` with `g_key_file_get_boolean` (missing or unreadable → `FALSE`) | `structs.h`, `hub_game.c`, `library_file.c` |
| `t_library.hidden`, `.hide` | the check button and the button, borrowed (the row owns them); `NULL` in `hub_library_init`, whose six `manual.` lines moved to the new `hub_manual_init` (called at its end) | `structs.h`, `inits_2.c` |
| `hub_hidden_match` | the custom filter: a visible game passes; a hidden one only while Show hidden is ticked | `library_hide.c` |
| `hub_build_hidden` | a box: the Hide button (`clicked` swapped), the selection's `notify::selected-item` connected swapped, the button set once, then the check button with its filter appended and `toggled` swapped to `hub_filters_apply`. One box so `hub_build_library_tools` grows by one line (25) | `library_hide.c` |
| `hub_hide_set` | the one place that hides or unhides: a zeroed `t_game_info` with source, name, id → `hub_library_key` → `g_key_file_set_boolean` / `g_key_file_remove_key` → field → `hub_library_save` → `g_object_notify(…, "state")` → `gtk_filter_changed` → `hub_hide_update`. No scrolling: a drive plugged in mustn't move the focus | `library_hide.c` |
| `hub_hide_clicked` | the button's handler: the selected game (borrowed), refused when nothing is selected or the game is visible and not Not installed, flipped, then scrolled to with focus | `library_hide.c` |
| `hub_hide_update` | "Unhide" for a hidden game, else "Hide"; on only for a hidden or Not installed game. Called on the selection's notify, after `hub_hide_set` and after each state round (the selected game's state can change without a selection change) | `library_hide.c` (full at 5) |
| `hub_item_state` | after the dimming: hidden → "Hidden" (`HUB_HIDDEN`), return | `library_rows.c` |
| Settings | `hidden=` as a boolean in `hub_settings_put`, read in `hub_filters_load` (missing → unticked), unticked in `hub_filters_reset` | `library_view.c`, `library_tools.c`, `library_reset.c` |
| `hub_library_check` | the automatic unhide in the loop, `hub_hide_update` after it | `library_state.c` |
| Texts and keys | `HUB_GAME_HIDDEN`, `HUB_HIDDEN_LABEL`, `HUB_HIDE_LABEL`, `HUB_UNHIDE_LABEL`, `HUB_HIDDEN`, `HUB_HIDDEN_KEY` | `defaults.h` |

One new file (`library_hide.c`, 5 functions) in the Makefile.

```ini
# library.ini
[emulator:SLES-99999]
source=1
name=Hide Test
…
hidden=true

# settings.ini
[library]
…
hidden=false
```

**Tests:** `hidden=true` added by hand → the game gone, back with Show hidden, still hidden after Refresh; "Hidden" dimmed in the list and the grid; Show hidden saved, restored after a restart, cleared by Reset; with no Not installed game on the laptop, a fake PS2 dump (`Hide Test (Europe) [SLES-99999].iso`: created, Refresh → Ready, deleted, Refresh → Not installed): Hide → gone, a nearby game selected with focus, `hidden=true` in the file; Show hidden + Unhide → back, key removed; a Ready game → the button greyed out and the handler refuses; an empty list → greyed out; the file created again + Refresh → Ready, unhidden by itself, key gone; then the fake game's section removed (backup first, 77 sections); closing the window: no warnings; `make norm` clean; **0.0 % CPU at rest, ~133 MiB** (136 384 KiB RES).

**Review:** no bugs. Every new connect is swapped (`clicked`, `toggled`, `notify::selected-item`); every pointer borrowed except `group` (freed in `hub_hide_set`). Noted: `hub_hide_set` rebuilds the section name from source + id (or the name when there's no id), the same rule the scanners use. Only manual games are keyed by name, and they're always Ready, so they can't be hidden: step 16's renaming in the Edit game dialog doesn't affect hiding.

Code `gaming_hub` `89d9802`, `1f9031a`.

## Step 16a: the Edit game dialog (29 Nov, ~2.3 h)

Step 16 was split in two on 29 Nov: **16a** gives every game a universe, series, year and tags and an **Edit game** dialog to fill them; **16b** groups the library by them (section headers, Group by, the new filters). In 16a, **"Edit game…"** next to "Add a game…" opens a modal dialog on the selected game: **Name** (a fixed name for any game), **Universe** and **Series** (each with a "Pick…" list of the names already used), **Year** and two tag boxes (**Crossover**, **Local multiplayer**). For a **manual** game it also edits **Command**, **Platform** and **Cover** (with "Choose…") and has **Remove**, which asks for a second click. Save writes into the game's own `library.ini` section and rescans; both dialogs now press Add / Save on Enter and show their messages in red.

| # | Piece | State |
| --- | --- | --- |
| 1 | Decisions (12 questions) | done 29 Nov, 11:32–11:45 |
| 2 | The section name kept on the game (`key`); `hub_hide_set` and the reselect use it, `hub_game_same` deleted | done |
| 3 | The new keys read (`universe`, `series`, `year`, `tags`, `title`) | done |
| 4 | "Edit game…" beside "Add a game…", greyed out with nothing selected | done |
| 5 | One window helper for both dialogs (`hub_dialog_new`), the Edit window and its rows, filled from the game | done |
| 6 | "Pick…" lists of the universes and series already used | done |
| 7 | Save: universe, series, year, then the name (`title=` / `name=`) and the tags | done (a fill bug fixed: below) |
| 8 | Manual games: Command, Platform, Cover, checked like Add | done |
| 9 | Remove (manual only), second click to confirm | done |
| 10 | Enter presses Add / Save, messages in red | done |
| 11 | Checks, review | done |

### Decisions (29 Nov, 11:32–11:45)

| # | Question | Decided | Rejected |
| --- | --- | --- | --- |
| 1 | Split | **A.** 16a (data + Edit dialog), then 16b (grouping + headers + Group by + filters) | B. one long step |
| 2 | How the values reach the game | **A.** plain fields (`universe`, `series` owned strings, `year` a `gint`, 0 = none, `tags` an owned `gchar **`), read in `hub_library_entry`; 16b sorts with a `GtkCustomSorter` reading the fields, so the full `hub_game_props.c` stays as it is. (`title` became no field at all: it replaces `name` when the game is built, see 4) | B. new properties (`hub_game_install_props` past 25 lines) |
| 3 | The game's section name | **A.** kept on the game: `key`, a copy of the section name, so a renamed game stays the same game | B. rebuilt from source + id / name (wrong after a rename) |
| 4 | Fixing a name | **A.** Steam / emulator games: `title=`, read before `name=` and never touched by a scan (a rescan rewrites `name=`); empty or the scanned name again → removed. Manual games: `name=` itself; the section name never changes | B. `name=` for all, scanners told to skip it |
| 5 | Year and tags | **A.** `year=` a number (`g_key_file_set_integer`, empty → removed, digits only, 1970–2100); `tags=` a list (`g_key_file_set_string_list`) set by two check boxes | B. tags typed as free text |
| 6 | Where Edit opens | **A.** "Edit game…" beside "Add a game…" in the top row's centre (one helper box), on the selected game | B. the full second row, C. a right-click menu |
| 7 | The dialog | **A.** a plain modal `GtkWindow`, new at each click, sharing `t_manual` with Add (both modal: never open together), so the entry helper, Cancel, the text reader and the cover picker work unchanged; own build and save functions | B. one dialog for both with a mode flag |
| 8 | Existing universes / series | **A.** the entry + a `GtkDropDown` beside it ("Pick…" first); picking fills the entry, typing a new name still works. `GtkEntryCompletion` and `GtkComboBoxText` are deprecated since 4.10 | B. drop-down only, C. entry only |
| 9 | Save | **A.** keys written into `library.file` (`hub_library_set` removes a key for `NULL`), `hub_library_rescan`, dialog closed | B. the game object edited without a rescan |
| 10 | Manual-only fields | **A.** Command, Platform, Cover rows only for manual games, checked with `hub_manual_problem` | B. shown greyed out for every game |
| 11 | Remove | **A.** manual only, `destructive-action`, the first click relabels it "Click again to remove", the second removes the section (`g_key_file_remove_group`), rescans, closes; GTK selects a nearby game | B. a `GtkAlertDialog`, C. no confirmation |
| 12 | Enter + red message (noted at step 15) | **A.** both dialogs: `gtk_window_set_default_widget` + `gtk_entry_set_activates_default`, the theme's `error` class on the message | B. the styling step |

Found while deciding: **`GtkGridView` has no section headers** (no header factory, also in GTK 4.24's docs): only the list view will show them in 16b (`gtk_list_view_set_header_factory` + `gtk_sort_list_model_set_section_sorter`, GTK 4.12+).

### The chain

```
library.ini  [emulator:SB4P01]  … universe=Mario  series=Super Mario Galaxy  year=2010
                                  tags=Crossover;  title=…     (never written by a scan)
   └─ hub_library_entry → game->key (copy of the section name) → hub_game_extras:
        universe, series, year (0 = none), tags (NULL = none); title → replaces name

top row centre: hub_build_game_buttons  [Add a game…] [Edit game…]
  selection "notify::selected-item" ─ swapped → hub_edit_update (Edit on / greyed out)
"Edit game…" → hub_edit_open(button, hub)
  selected game (borrowed) → hub_manual_init (t_manual reset) → manual.game
  → hub_dialog_new(button, manual, title, hub_edit_build(hub))   shared with Add since 16a
       hub_edit_build: Name, Universe + hub_edit_pick, Series + hub_edit_pick, Year,
                       hub_edit_tags, [manual: hub_edit_manual], message, hub_edit_buttons,
                       hub_edit_fill
  window "destroy" ─ swapped → g_object_unref(game)   (the window holds one reference)
Pick… "notify::selected" → hub_edit_picked(drop-down, pspec, entry): text copied, back to "Pick…"
Save (or Enter) → hub_edit_save
  hub_edit_check: year (hub_edit_year) ; manual: hub_manual_read → hub_manual_problem
  → hub_edit_write: universe, series, year, hub_edit_tags_save, hub_edit_name,
                    [manual: hub_edit_manual_save]
  → hub_library_rescan (fill, states, save, same key selected) → window destroyed
Remove (manual) → hub_edit_remove: 1st click relabel ; 2nd: g_key_file_remove_group → rescan → destroy
```

### Pieces

| Piece | What | Where |
| --- | --- | --- |
| `t_hub_game.key`, `.universe`, `.series`, `.year`, `.tags` | owned (`tags` freed with `g_strfreev`), `NULL` / 0 in `hub_game_init`, freed in `hub_game_finalize` | `structs.h`, `hub_game.c` |
| `hub_library_entry` | `key` = `g_strdup(group)` (the group belongs to the fill's strv), then `hub_game_extras` (20 lines) | `library_file.c` |
| `hub_game_extras` | the four keys read (`g_key_file_get_integer`: missing → 0; `g_key_file_get_string_list`: missing → `NULL`); a `title=` frees the scanned name and takes its place | `library_file.c` (full at 5) |
| `hub_hide_set` | writes into `game->key`: no `t_game_info`, no rebuilt key, nothing freed | `library_hide.c` |
| `hub_game_same` | deleted; `hub_library_reselect` compares `key`s with `g_strcmp0` (the source is part of the key) | `hub_game_props.c` (now 4), `library_store.c` |
| `hub_names_list` | was `hub_platforms_names`: every value of **one field** once, A–Z, the field given as `G_STRUCT_OFFSET(t_hub_game, …)` and read with `G_STRUCT_MEMBER(gchar *, game, offset)`; used for Platform and both Pick… lists | `library_platforms.c` |
| `hub_build_game_buttons`, `hub_edit_update` | the centre box (Add, Edit; built after the chain because it needs the selection), Edit greyed out when nothing is selected; `t_library.edit` borrowed | `edit_dialog.c` |
| `hub_dialog_new` | the shared window: title, modal, transient, destroyed with its parent, `HUB_DIALOG_WIDTH`, `HUB_DIALOG_MARGIN` margins, the weak pointer, the default widget (`t_manual.confirm`), the `error` class on the message, presented; `hub_manual_open` is now 4 lines | `edit_dialog.c` |
| `hub_edit_open`, `hub_edit_build` | the Edit handler (selected game, struct reset, one reference held by the window through `destroy` → `g_object_unref`); the rows (`hub_edit_build` at 25 lines) | `edit_dialog.c` (full at 5) |
| `hub_edit_tags`, `hub_edit_buttons`, `hub_game_has_tag`, `hub_edit_fill` | the Tags row; Remove (manual) / Cancel / Save; is a tag in the game's list (`g_strv_contains`, guarded against `NULL`; reused by 16b's tag filter); the fields filled from the game | `edit_fields.c` |
| `hub_edit_pick`, `hub_edit_picked` | the Pick… drop-down in column 2 of a row (`hub_names_list` + "Pick…" inserted first with `g_ptr_array_insert`; the row's entry found with `gtk_grid_get_child_at`); its handler copies the name and goes back to "Pick…" | `edit_choices.c` |
| `hub_edit_year`, `hub_edit_write`, `hub_edit_save`, `hub_edit_name`, `hub_edit_tags_save` | the year (`g_ascii_string_to_unsigned`, 1970–2100, empty = none); the keys written; the Save handler; the name rule (manual → `name=`, else `title=` unless empty or equal to the scanned `name=`, with `g_clear_pointer`); the tags list (a 2-element array on the stack) | `edit_save.c` (full at 5) |
| `hub_edit_manual`, `hub_edit_check`, `hub_edit_manual_save`, `hub_edit_remove_button`, `hub_edit_remove` | the three manual rows with "Choose…", filled; year + Add's checks; command / platform / cover written; the red Remove button; its handler (the label is the state) | `edit_manual.c` (full at 5) |
| `t_manual` | `universe`, `series`, `year`, `crossover`, `local`, `game`, `confirm`: all borrowed (`game` is kept alive by the window's reference), `NULL` in `hub_manual_init` | `structs.h`, `inits_2.c` |
| `hub_manual_entry` | `gtk_entry_set_activates_default` on every field of both dialogs | `manual_dialog.c` |
| Texts | `HUB_MANUAL_BUTTON` without the space before "…", `HUB_EDIT_…`, `HUB_HINT_UNIVERSE` / `_SERIES` / `_YEAR`, `HUB_TAG_…`, `HUB_YEAR_LOWEST` / `_HIGHEST`, `HUB_DIALOG_…`, `HUB_CSS_ERROR`, `HUB_GAME_UNIVERSE` / `_SERIES` / `_YEAR` / `_TAGS` / `_TITLE` | `defaults.h` |

Five new files (`edit_dialog.c` 5 functions, `edit_fields.c` 4, `edit_choices.c` 2, `edit_save.c` 5, `edit_manual.c` 5) in the Makefile.

```ini
[emulator:SB4P01]
source=1
name=Super Mario Galaxy 2
…
universe=Mario
```

**Tests:** a title by hand (`title=Portal Test`: shown, searchable, kept by a rescan); the dialog filled from hand-written keys (Portal: universe, series, 2007, Crossover); Edit greyed out on an empty search; Add unchanged after the window helper; Pick… lists Mario, Sonic and Super Mario Galaxy, a pick fills the entry; Save on Super Mario Galaxy 2 (keys written, game still selected, Mario offered next time; `abc` and `3000` refused with the dialog kept; empty series / year remove their keys; kept by Refresh); a name for Portal (`title=`, removed again by typing "Portal"); tags (one, both, none); Jak 3 renamed (section `[manual:Jak%203]` unchanged, still starts); manual checks (empty name, empty command, `~/gk`, a missing cover, a bad year) with the dialog kept, Choose…, a new platform appearing in the drop-down; Edit after Add (no `CRITICAL`); Remove on a throwaway manual game (first click only relabels, Cancel resets, second click removes; back to 77 sections; its platform gone); Enter in both dialogs, the messages red. **0.0 % CPU at rest, ~133 MiB** (136 480 KiB RES); `make norm` clean.

**Review:** no bugs in the final code. Every connect fits its handler (plain for handlers taking the widget first: Edit, Save, Cancel, Remove, Choose…, the Pick… notify; swapped: the selection's notify, `destroy` → `g_object_unref`). Noted: Save rewrites `tags=` from the two boxes, so a tag typed into the file by hand is lost at the next Save; `hub_edit_build` is at 25 lines.

**Bugs on the way:** in `hub_edit_fill` the universe and series lines were merged (`if (game->universe)` filling the series entry): the universe never showed, a universe without a series gave a `CRITICAL` (`gtk_editable_set_text` with `NULL`), and the next Save would have erased a series shown nowhere. Fixed the same minute.

Code `gaming_hub` `be6d74d`, `fcc0f3c`.

## Step 16b: grouping, section headers, Group by (29 Nov, ~2.1 h)

The library is now **grouped**: by default universe → series → "Other <universe> games" → Standalone, with a bold **header** above each group in the list view (the grid keeps the same order without headers: `GtkGridView` has none). A **Group by** drop-down (Universe → series, Platform, Source, None) sits in a third row with two new filters, **Universe** and **Tag**; all three are remembered in `settings.ini`, Reset clears the two filters but not Group by. My whole library got its universes, series, years and tags in one go (a script I checked, below). Screenshot: `assets/historic/library_done/universe_serie_grouping.png`.

| # | Piece | State |
| --- | --- | --- |
| 1 | Decisions (12 questions) | done 29 Nov, 16:20–16:24 |
| 2a | The counts: series per universe, real series, others (one `GHashTable`) | done |
| 2b | Each game's `group`, `section` and `order` keys (the rules) | done |
| 3 | Two custom sorters: `order`, and `section` as the section sorter | done |
| 4 | The header factory on the list view | done |
| 5a | The Group by drop-down (third row), its modes, saved | done |
| 5b | "None" without headers (the factory kept, switched off) | done |
| 6 | Universe and Tag filters, saved, cleared by Reset | done |
| 7 | Real data for the 77 games (`apply_groups.py`, checked by me) | done |
| 8 | Checks, review (a leak fixed: below) | done |

### Decisions (29 Nov, 16:20–16:24, all A)

| # | Question | Decided | Rejected |
| --- | --- | --- | --- |
| 1 | How to sort | **A.** keys built once per game at each rescan and Group by change: `group` (the header text), `section` (equal for one group), `order` (section + year + name); names through `g_utf8_casefold` + `g_utf8_collate_key` (the same A–Z as before); one `GtkCustomSorter` on `order` replaces the `GtkStringSorter`, one on `section` is the section sorter; every comparison is one `g_strcmp0` | B. a chain of sorters per mode, swapped |
| 2 | Header levels | **A.** one header per group: "Mario · Super Mario Galaxy", "Other Mario games", "Standalone"; a universe with no real series, or with one and nothing else (Jak & Daxter), or a series named like its universe → just the universe; "Other …" only next to a real series | B. universe headers only |
| 3 | Order in a group | **A.** real series by year (none → after), then A–Z; every other group A–Z | B. by year everywhere |
| 4 | What the rules count | **A.** every game in the library (hidden and filtered-out ones too): headers don't change while searching | B. the games shown |
| 5 | Grid | **A.** the same order, no headers (`GtkGridView` has no header factory, also in GTK 4.24) | B. the grid A–Z |
| 6 | None | **A.** no headers: the list's header factory set to `NULL` (kept in `t_library.headers`, put back for the other modes), A–Z | B. one empty header |
| 7 | Group by | **A.** a drop-down saved by name as `group=`, not cleared by Reset (a view choice like List / Grid) | B. cleared by Reset |
| 8 | New filters | **A.** Universe (built from the games, like Platform) and Tag (fixed list); no Series filter | B. + Series, C. none |
| 9 | Crossovers | **A.** under their own universe only; Tag → Crossover lists them all (one universe per game in the file) | B. under every universe |
| 10 | Where | **A.** a third row: Group by · Universe · Tag (the second row is as wide as half the screen and `hub_build_library_tools` at 25 lines) | B. the second row, C. Group by in the top row |
| 11 | Collapsible groups | **A.** not now (v2 note) | B. in 16b |
| 12 | Header look | **A.** a left-aligned bold label (the theme's `heading` class), 12 px above; styled later | B. with a game count |

### The chain

```
hub_library_rescan: scans → fill → hub_groups_update → check → hub_choice_refresh (Platform, Universe) → save → reselect
hub_groups_update(library)
├─ counts: GHashTable, keys owned (g_free), values GINT_TO_POINTER counts, keys joined with a tab:
│    hub_groups_pass(TRUE):  series⇥U⇥S += 1 per game
│    hub_groups_pass(FALSE): hub_group_kind: series⇥U⇥S >= 2 → real⇥U⇥S (+ reals⇥U on its first game) ; else others⇥U
├─ every game: hub_game_group_by(library, game, counts) by the Group by position (t_group_by):
│    UNIVERSE → hub_game_group: no universe → "Standalone" / section "1"
│                               else hub_game_header (the rules) + hub_group_section ("0⇥u⇥0⇥s" or "0⇥u⇥1")
│    PLATFORM → platform / casefolded platform   SOURCE → the Source filter's own name / "%d"   NONE → NULL / ""
│    → hub_game_keys: group, section owned by the game; order = section⇥year⇥collate(casefold(name))
│         year: 0000 outside a real series, the year inside it, 9999 when it has none
└─ gtk_sorter_changed on both sorters → the model sorts again, the sections follow

store → GtkFilterListModel (every filter: search, platform, source, state, hidden, universe, tag)
      → GtkSortListModel (sorter: order ; section sorter: section) → shared selection → list (+ header factory) / grid
header factory: hub_header_setup (label, heading, start, 12 px top) ; hub_header_bind (the section's first game's group)
third row (hub_build_group_row, built before the filters row so the saved choices can be restored)
  Group by "notify::selected" ─ swapped → hub_group_changed: factory on / NULL → hub_groups_update → save → scroll
  Universe, Tag: hub_build_choice (filter appended, swapped → hub_filters_apply)
```

### Pieces

| Piece | What | Where |
| --- | --- | --- |
| `t_hub_game.group`, `.section`, `.order` | owned, never saved; `NULL` in `hub_game_init`, freed in `hub_game_finalize` (the frees were missing at first: below) and replaced by `hub_game_keys` | `structs.h`, `hub_game.c` |
| `t_group_by` | `GROUP_UNIVERSE`, `GROUP_PLATFORM`, `GROUP_SOURCE`, `GROUP_NONE`: the order of `HUB_GROUP_CHOICES` | `structs.h` |
| `hub_group_key`, `hub_group_add`, `hub_group_get` | one key (`g_strjoin`: a `NULL` series ends it); +1 (the table takes the key: `g_hash_table_insert` frees a duplicate); read and free the key, so `hub_group_key(…)` can be passed straight in | `group_count.c` |
| `hub_group_kind`, `hub_groups_pass` | the second pass for one game; one walk over the store, first or second pass | `group_count.c` (full at 5) |
| `hub_groups_update` | the table, both passes, every game's keys, the table destroyed, both sorters told | `group_keys.c` |
| `hub_game_keys`, `hub_group_section`, `hub_game_header`, `hub_game_group` | the three keys; the section key; the header text; universe → series mode for one game | `group_keys.c` (full at 5) |
| `hub_sort_order`, `hub_sort_section` | the two `GCompareDataFunc`s (plain `const` casts: `hub_game_cast` would drop the `const`) | `group_sort.c` |
| `hub_header_setup`, `hub_header_bind` | the header factory; `gtk_list_header_get_item` = the section's first game (borrowed) | `group_sort.c` |
| `hub_game_group_by` | the mode → one game's keys; Source names read from the Source filter's `GtkStringList` (position + 1) | `group_sort.c` (full at 5) |
| `hub_library_chain` | `gtk_sort_list_model_new` takes the order sorter (transfer full); the section sorter set (transfer none) then unreffed | `library_build.c` |
| `hub_build_list` | the header factory: `t_library.headers` keeps its first reference (freed in `hub_gfree_hub`), `t_library.list` the view | `library_build.c`, `utils.c` |
| `hub_build_library_page` | the third row inserted after the top row, then the filters row after it (so the filters row lands in the middle and the Group by drop-down exists when `hub_filters_load` runs) | `library_build.c` |
| `hub_build_group_row`, `hub_group_changed`, `hub_tag_match` | the row (Group by, Universe, Tag); the Group by handler; the tag filter (`hub_game_has_tag`) | `group_row.c` |
| `hub_choice_refresh` | was `hub_platforms_list`: any drop-down built from one field (drop-down, store, offset), the choice kept by name; called for Platform and Universe | `library_platforms.c` |
| `hub_universe_match` | the universe filter (a game without one never matches a picked universe) | `library_platforms.c` |
| `hub_filters_pick` | the six saved drop-downs restored (out of `hub_filters_load`, which is back to 21 lines) | `library_tools.c` (full at 5) |
| Settings, Reset | `group=`, `universe=`, `tag=` by name in `hub_settings_put`; Reset sets Universe and Tag to "All" | `library_view.c`, `library_reset.c` |
| `hub_widget_init` | the library's widget pointers (out of `hub_library_init`, which was full at 25) | `inits_2.c` |
| Texts and keys | `HUB_GROUP_SEP`, `HUB_COUNT_…`, `HUB_SERIES_MIN`, `HUB_STANDALONE`, `HUB_GROUP_SERIES` / `_OTHER`, `HUB_SECTION_FIRST` / `_LAST`, `HUB_ORDER_FORMAT`, `HUB_YEAR_UNKNOWN`, `HUB_HEADER_CSS`, `HUB_GROUP_LABEL` / `_CHOICES` / `_KEY`, `HUB_UNIVERSE_ALL` / `_KEY`, `HUB_TAG_CHOICES` / `_KEY` | `defaults.h` |

Four new files (`group_count.c` 5 functions, `group_keys.c` 5, `group_sort.c` 5, `group_row.c` 3) in the Makefile.

**My library's data (piece 7):** the 77 sections listed with an `awk` one-liner, a universe / series / year / tags proposal for each game written by Claude and checked by me (Donkey Kong inside Mario, DC with a "Batman: Arkham" series and Justice League Heroes under Other DC games, Tomb Raider as two trilogies, one-game franchises Standalone, "Asterix" without the accent so the group sorts right, seven cleaner `title=`s without ™ / ®), applied with a Python script with the hub closed (backup `library.ini.bak-16b`, only those keys touched). The result: 22 groups and Standalone (15 games); 17 games tagged Local multiplayer, one Crossover.

```ini
# settings.ini
[library]
…
group=Universe → series
universe=All universes
tag=All tags
```

**Tests:** the counts printed and checked by hand (piece 2a), then the header of every game (2b); the list and the grid sorted by group, series by year (Jak 2001 → 2005); headers bold with space above; a search keeping only its groups' headers; a series emptied → its games moving to "Other Mario games" and back; Platform (GameCube … Wii), Source (Steam, Emulator, Manual), None (no header, A–Z); Group by remembered and kept by Reset; the whole library's groups after the script; Universe (Mario, Tomb Raider), Tag (Crossover: 1, Local multiplayer: 17), combined with each other and a search; saved, restored, reset, kept by Refresh. **0.0–0.5 % CPU at rest, ~135 MiB** (138 252 KiB RES, +2 MiB); `make norm` clean.

**Review:** every connect fits its handler; ownership as in the table. **Bug:** `group`, `section` and `order` were set to `NULL` in `init` and replaced by `hub_game_keys`, but not freed in `finalize`: three strings per game lost at every rescan, growing all evening. Fixed (`97530f2`). Rule kept: an owned field needs its `NULL` in `init`, a free when replaced, and a free in `finalize`.

**Noted:** the group names sort by character codes after `g_utf8_casefold` (an accented first letter would sort after "z"; names keep the right A–Z through their collate key); collapsible groups and grid headers are v2 ideas. **Next (extra, decided 29 Nov):** cover thumbnails in the list rows, before step 18.

Code `gaming_hub` `97b71e3`, `97530f2`.

## Extra: list thumbnails, two-line rows, wrapping controls (29 Nov, ~1.2 h)

Asked for after 16b: the list looked plain next to the grid. Every **list row now starts with a wide 96 × 45 thumbnail** (Steam's 460 × 215 header shape), then the name with the platform under it in grey (the name ends with "…" when there's no room, with the full name as a tooltip), then the state. The two GameCube discs without a cover got one, so all 77 games have box art in the grid. The three control rows now **wrap** onto more lines in a narrow window, and the window can get much narrower than before.

### Look by hand

- Covers: only `[emulator:GLZF69]` (007 – Bons Baisers de Russie) and `[emulator:GSMF52]` (Spider-Man) had no `cover=` (Spider-Man 2 has one).
- Steam's wide image: **460 × 215** for every game that has one, named `header.jpg` (older cache layout) or `library_header.jpg` one hash-named folder down (newer layout, e.g. Portal 2, Assassin's Creed); also there: `library_hero.jpg` (1920 × 620, usually without the title) and `logo.png`. (`file`'s first "NxN" is the JPEG's density, not its size: the size follows "precision 8".)
- Dolphin, PrimeHack and PCSX2 only download tall covers: nothing wide on disk for the dumps or the OpenGOAL games.

### Decisions (29 Nov, all A)

| # | Question | Decided | Rejected |
| --- | --- | --- | --- |
| 1 | Size in the row | **A.** 96 × 45 at the start of the row | B. 128 × 60, C. 64 × 30 |
| 2 | Steam | **A.** found at scan time: `header.jpg`, else `library_header.jpg`, directly or one hash folder down (`hub_steam_cover_find`); saved as `wide=` in `library.ini` | B. looked up at every bind |
| 3 | Emulators | **A.** a `wide=` pattern per `platforms.ini` section (`%i` = the ID, kept only when the file exists), pointing at `~/Emulation/covers/wide/<ID>.jpg` | B. the discs' own banners (tiny, none for PS2) |
| 4 | Manual games | **A.** `wide=` written into their sections once (no scan rewrites a manual game; Add sets none, Edit leaves it alone) | B. a "Wide image" field in Add / Edit |
| 5 | Where the art comes from | **A.** SteamGridDB (its 920 × 430 "horizontal" grids are Steam's header shape), fetched **once, outside the hub**, by a Python script on my laptop (`fetch_art.py`, written by Claude) with my free API key in `~/.config/gaming_hub/sgdb_key` (`chmod 600`, never in a repo); the images stay out of the repo | B. libretro's title screens, C. the hub fetching (network code: v2) |
| 6 | The two missing covers | **A.** fetched by the same script (600 × 900) into Dolphin's `GameCovers` folder as `<ID>.png` (so the existing `cover=` pattern and Dolphin both find them), with a copy in `~/Emulation/covers/gamecube/` | B. a new folder and pattern |
| 7 | No wide image | **A.** the tall cover, small and centred in the slot, else the controller | B. the controller only |
| 8 | Decoding | **A.** once at 96 × 45 into a second table (`t_library.thumbs`); `hub_cover_load` / `hub_cover_get` take the size | B. the tile-size texture scaled (taller rows) |
| 9 | Grid | **A.** unchanged | B. wide tiles |

Then, after seeing it: the gap between name and platform and the window's minimum width disliked → **two-line rows** (name over platform, the name ellipsized) and **wrapping control rows** (`GtkFlowBox`); the window's minimum width came from the **stack** too (a `GtkStack` is as wide as its widest page by default: `gtk_stack_set_hhomogeneous(…, FALSE)`). The wrapping rows look odd on a wide screen: noted for the styling step.

### The fetch (outside the hub)

`fetch_art.py`: searches each of the 30 non-Steam games on SteamGridDB by name (`/search/autocomplete`), takes the top-voted static 920 × 430 or 460 × 215 image (no NSFW or joke art), saves it as `~/Emulation/covers/wide/<ID>.jpg` (the Jak games by disc serial), fetches the two tall covers, writes `wide=` into the three `[manual:Jak…]` sections (hub closed, backup `library.ini.bak-wide`), skips files that exist. First run: 32 of 32, but three Bond games matched a game called just "James Bond 007"; a `--search` mode (ids and years) and an `IDS` table pinning a file to a SteamGridDB game id fixed them (From Russia with Love 34277, Nightfire 12863, Everything or Nothing 38844, Spider-Man (2002) 33572). GdkPixbuf reads by content, so a PNG saved as `.jpg` loads too.

### The chain

```
scan: Steam  hub_steam_app_add → hub_steam_wide(id) → info.wide
      emulator hub_platform_read → hub_platform_patterns (cover=, wide=, ~ expanded)
               hub_platform_add  → hub_platform_cover(plat->wide, id) → info.wide
      → hub_library_remember: wide= (removed when NULL)      manual: wide= from the fetch, never rescanned
fill: hub_library_entry → game->wide
list row (setup): [hub_tile_slot(96, 45, 32)] [hub_row_text: name (ellipsized) / platform (dim-label)] [state]
list row (bind):  hub_row_cover(slot, game, thumbs): wide, else cover, decoded at 96 × 45 (hub_cover_get on t_library.thumbs)
                  → picture or controller; name + tooltip, platform; hub_item_state (last child, dims the whole row)
controls: three hub_flow_new rows (GtkFlowBox, no selection, up to 20 per line, 6 px): top (List / Grid, Add + Edit, Refresh),
          filters (search, three drop-downs, Reset, Hide + Show hidden), group (Group by + its label, Universe, Tag)
window: the page stack no longer as wide as its widest page (hhomogeneous FALSE)
```

### Pieces

| Piece | What | Where |
| --- | --- | --- |
| `t_hub_game.wide`, `t_game_info.wide`, `t_platform.wide` | owned / borrowed / owned; `NULL` in `hub_game_init`, freed in `hub_game_finalize`; set in all three `t_game_info` fills (Steam, platforms, `hub_manual_read`: `NULL`) | `structs.h`, `hub_game.c`, `manual_add.c` |
| `hub_steam_wide` | `header.jpg`, else `library_header.jpg`, through `hub_steam_cover_find` | `steam_cover.c` |
| `hub_platform_patterns` | a section's optional `cover=` and `wide=` read and `~/`-expanded (out of `hub_platform_read`, at 23 lines now) | `paths.c` |
| `hub_platform_add`, `hub_steam_app_add` | the wide path into `info.wide`, freed after `hub_library_remember` (`hub_platform_add` at 5 locals) | `platforms.c`, `steam_app.c` |
| `hub_library_remember`, `hub_library_entry` | `wide=` written / read | `library_entry.c`, `library_file.c` |
| `hub_cover_load`, `hub_cover_get` | the box to decode into as parameters (tiles: 160 × 240, rows: 96 × 45) | `covers.c` |
| `t_library.thumbs` | the second texture table (owns paths and textures), made in `hub_build_library`, `NULL` in `hub_library_init`, destroyed in `hub_gfree_hub`; the row factory's `bind` data | `structs.h`, `library_build.c`, `inits_2.c`, `utils.c` |
| `hub_tile_slot` | width, height and icon size as parameters: the same slot for tiles and rows | `library_tiles.c` |
| `hub_row_cover` | the row's picture: wide, else tall, else the controller; the paintable set on every bind (`NULL` included) | `covers.c` |
| `hub_row_text`, `hub_flow_new` | the name / platform box (name ellipsized, platform `dim-label`, the box stretching); one wrapping row | `library_list.c` (new) |
| `hub_row_setup`, `hub_row_bind` | slot, text box, state label; bind fills them (+ the tooltip), state unchanged (last child) | `library_rows.c` |
| Control rows | `hub_build_library_page` (top row: a flow box instead of the `GtkCenterBox`, Refresh appended after Add + Edit), `hub_build_library_tools` (the search no longer stretches: 24 lines), `hub_build_group_row` (Group by and its label in one box so they wrap together) | `library_build.c`, `library_tools.c`, `group_row.c` |
| `hub_build_box` | `gtk_stack_set_hhomogeneous(stack, FALSE)` | `main_build.c` |
| Texts | `HUB_GAME_WIDE`, `HUB_PLAT_WIDE`, `HUB_STEAM_WIDE` / `_NEW`, `HUB_THUMB_WIDTH` / `_HEIGHT` / `_ICON`, `HUB_DIM_CSS`, `HUB_FLOW_MAX` | `defaults.h` |
| `platforms.example.ini` | `wide=~/Emulation/covers/wide/%i.jpg` after each `cover=` (my own `platforms.ini` too) | repo |

**Tests:** 77 `wide=` lines after a rescan, none missing; the two new covers in the grid (77 of 77 covered); every row with its wide image, dimmed rows dimmed with their thumbnail; fast scrolling with no image on the wrong game; SSX 3's wide image moved away → its tall cover small and centred, back after Refresh; two-line rows, names ellipsized with a tooltip; the window narrowing until the controls wrap, every control still working; **0.0 % CPU at rest** (5 % then 1.5 % for ~4 s after maximizing, while new rows decode and the controls re-wrap), **~136 MiB** (+1 MiB); `make norm` clean.

**Review:** no bugs; the new field in all three places and all three `t_game_info` fills; the thumbs table made, `NULL`ed and freed like the covers'.

Code `gaming_hub` `7643487`, `6122af0`.

## Step 18: wrap-up (29 Nov, ~0.4 h + the benchmark runs)

| # | Piece | State |
| --- | --- | --- |
| 1 | `hub_game_new` (no caller since step 9) deleted; `t_game_info` and the properties stay (every scanner, Add and `hub_library_key` use the struct; `notify::state` needs the `state` property) | done |
| 2 | Three texts noted on the way: the State comment's stray full stop, `HUB_HINT_PLATFORM` without the space before "…", `HUB_MANUAL_DUPLICATE` → "A manual game already has this name." (the check only compares manual games; shortened to fit 80 columns, a `#define` can't be split) | done |
| 3 | `make re` with `-Wall -Wextra -Werror`: no warning; `make norm`: every file OK | done |
| 4 | `glmark2`, charger in, Balanced, `gnome-session-inhibit --inhibit idle:suspend`, the hub on the library grid beside it | done |
| 5 | CPU / RAM, review, docs | done |

**fps cost:** a first pair (without, then with) gave 3937 / 3604 (−8.5 %), but the second run started on a chip still hot from the first. With a cool-down and the order reversed: **3893 with the hub, 3927 without: −0.9 %**, noise, the same as at milestone 2 (−1.0 % on 10 Nov). The higher baseline (≈ 3930 against 3581 on 10 Nov) is most likely the fan cleaned on 19 Nov. Lesson kept: run the "with" case first, or let the chip cool between runs.

**At rest:** 0.0 % CPU (a few seconds of 1.5–5 % after maximizing, while new rows decode their thumbnails and the controls re-wrap), ~136 MiB.

**Review:** no bugs; `hub_game.c` now 4 functions.

Code `gaming_hub` `3648400`.

**Milestone 7 in numbers:** 17 steps (step 11 moved to v2) plus the list-thumbnails extra, 22–29 Nov 2026, ~34.5 h for an estimate of 36.5–54 h; 77 games (47 Steam, 27 disc dumps on four platforms, 3 added by hand), every one with a cover and a wide thumbnail; 0.0 % CPU at rest, ~136 MiB, no measurable fps cost. Left for later: Heroic (GOG / Epic) when I buy a game there; v2 ideas: play history and "recently played", background cover loading for slow disks, live folder watching, collapsible groups, headers in the grid, fetching art from the hub.
