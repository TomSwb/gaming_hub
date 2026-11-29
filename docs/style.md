# The look (styling step)

My wife's palette and icons on every page, and the layout fixes noted during milestones 6–7. **Done 29 Nov 2026** in one evening (~2.7 h, estimate 2–3 h). Back to the [README](../README.md). Plan: "Look and branding" in [`game-dashboard.md`](https://github.com/TomSwb/set_up/blob/main/docs/gaming-hub/game-dashboard.md) in my set_up repo.

## The palette

Five colours by my wife (`assets/branding/`: four squares in `IMG_8038.JPG`, the fifth in the circle of `Untitled_Artwork 32.jpg`), as variables at the top of `assets/style/style.css`:

| Variable | Hex | Role |
| --- | --- | --- |
| `--ink` | `#072B3D` | window and title bar background, text fields |
| `--navy` | `#3A5294` | buttons, the selected row, the tile slots, slider tracks |
| `--sky` | `#B4E0F4` | text and numbers |
| `--green` | `#ADD18E` | accent: headings, pressed toggles, platform tags, checkboxes, the focus ring |
| `--orchid` | `#A167A5` | warnings ("Plug in Steam2TB", dialog errors), always bold |

Contrast (measured): sky on ink 10.5, green on ink 8.6, sky on navy 5.3, orchid on ink 3.5 (bold only), navy on ink 2.0 (edges and surfaces, never text). Changing a colour = one line in `style.css` and `make`; no C change.

**Calm while playing.** Anything I can see while a game runs must not pull the eye: the session page and the three sections (Sound, power, stats) carry the class `hub-calm`. There a pressed toggle is navy with a 3 px green line along its bottom edge (`box-shadow: inset 0 -3px`) instead of a green block, headings are sky, the sliders a muted sky-navy, and the eye cue is green pulled 30 % toward the ink (contrast 5.0 instead of 8.6). The library and plan pages keep the full green; the break page is meant to get my attention.

## How the stylesheet gets in

- **A resource bundle.** `assets/gaming_hub.gresource.xml` lists `style.css` and five of her icons. The Makefile runs `glib-compile-resources --generate-source` on it, which writes `objs/resources.c` (the files as bytes, plus code that registers the bundle when the program starts), compiles and links it. The binary carries everything, so it works the same from the repo folder or installed, and `make install` didn't change. `gresource list gaming_hub` shows what's inside. `--generate-dependencies` makes `make` rebuild the bundle whenever `style.css` or an icon changes. The generated file lives in `objs/`, so `make norm` never sees it and `make clean` removes it.
- **Loading** (`sources/style.c`, `hub_style_load`, called first in `hub_setting_hub`): a `GtkCssProvider` loads `/ch/bitminded/GamingHub/style.css` from the bundle and is attached to the whole display with `gtk_style_context_add_provider_for_display` at `GTK_STYLE_PROVIDER_PRIORITY_APPLICATION`, above the theme, so every window of the hub (dialogs included) gets it. Neither call is deprecated in GTK 4.20 (`gtk_css_provider_load_from_data` is). A mistake in the CSS doesn't stop the hub: GTK prints a "Theme parser" warning with the line.
- **Dark only.** The same function sets `gtk-interface-color-scheme` to dark on the display's settings, so the parts I don't style myself (drop-down lists, popovers) are dark too. The old `gtk-application-prefer-dark-theme` is deprecated since GTK 4.20 and would break the `-Werror` build.
- **Icons by name.** GtkApplication adds `<app path>/icons` from the bundle to the icon theme by itself, so her SVGs under `/ch/bitminded/GamingHub/icons/scalable/actions/` are icon names like any other: `hub-stretch`, `hub-neck`, `hub-water` (break page), `hub-eye` (eye cue), `hub-time` (plan page). They aren't "-symbolic", so GTK draws them in her colours. The controller stays the installed app icon (`ch.bitminded.GamingHub`, `HUB_ICON_GAME`), used on the session page and for tiles without a cover.

## The CSS, in short

- **Variables** (`:root { --name: value; }`, used with `var(--name)`) instead of `@define-color`, which is deprecated since GTK 4.16. Mixed shades come from her colours with `color-mix(in srgb, …)` (button hover, the calm slider, the eye cue, the scrollbar).
- **GTK's own widgets by name:** `window`, `headerbar` (the title bar; its `windowcontrols > button` keep GNOME's round look), `listview`, `gridview` and their selected `row` / `child`, `button` (`:hover`, `:checked`, `:disabled`), `entry` and `spinbutton` (`:focus-within`), `scale` (`trough`, `highlight`, `slider`), `check`, `scrollbar` (`trough`, `slider`: thin and dim).
- **The hub's classes** (set in C with `gtk_widget_add_css_class`, names in `defaults.h`, all prefixed `hub-` so they never clash with Adwaita's):

| Class | On | Look |
| --- | --- | --- |
| `hub-card` | the Sound, power and stats boxes | padding only (outlines tried, then dropped) |
| `hub-calm` | the sections box, the session page, the plan's columns | the calm rules above |
| `hub-countdown` | the session countdown | 1.75em, bold, tabular digits |
| `hub-stat` | the stats box, the Between Games countdown | 1.2em, tabular digits (`font-feature-settings: "tnum"`: the numbers don't jump sideways every second) |
| `hub-heading` | "Sound:", the library's group headers | bold green (sky inside `hub-calm`) |
| `hub-tag` | the platform under a tile | green |
| `hub-dim` | the platform line in list rows | orchid, bold, at 60 % opacity |
| `hub-warning` | "Plug in <drive>", dialog errors | bold orchid |
| `hub-tile` | the 160 × 240 slot of a tile | navy, rounded; ink when its cell is selected |
| `hub-eye` | the eye-cue text | the dimmed green |
| `hub-views` | the library's list / grid stack | 1em side margins |

**A missing drive is a call to action, not a greyed-out game.** `hub_item_state` (`library_rows.c`) now dims rows and tiles only for Hidden and Not installed; a game whose drive isn't connected stays at full opacity with its state line in `hub-warning`. Rows and tiles are reused while scrolling, so the class is removed first on every bind.

## Layout

- **One gap, in the middle of the window.** The page stack used to take all the spare height on every page (the library's list asks to expand, and a stack expands if any page does), leaving an empty block above the Sound section. Now `hub_page_changed` sets the stack's `vexpand` only on the library page, and puts the outer box's `valign` at CENTER on every other page: the timer page and the sections form one block in the middle of the window, with equal space above and below that grows with the window.
- **Timer pages:** the session page's box is no longer homogeneous (that made five rows as tall as the big countdown); the plan's three columns aren't either, 48 px apart, the whole plan centred under "Back to library" (now on top, centred) and "Game: …".
- **The sections** (`hub_build_sections`) are a centred 600 px column (`HUB_SECTIONS_WIDTH`); the Mute buttons are centred instead of stretched.
- **The library:** the three control rows are centred (`hub_flow_new`, still wrapping when narrow); the list is a centred 700 px column (`HUB_LIST_WIDTH`), so a row's state stays next to its name on a wide screen; the grid keeps the full width.
- **Half-screen snap works** (it didn't on 27 Nov): with the stack expanding only on the library page, the hub's minimum height is small enough for GNOME's Super+←/→.
- **Opens with no game selected, at the top** (asked during the step): the selection's `autoselect` is off and `can-unselect` on, so GTK no longer picks the first game; `hub_view_focus` scrolls to position 0 when nothing is selected. Without it the list opened scrolled down to Sonic Rumble Party: the store is filled in `library.ini`'s order and sorted afterwards, and GTK keeps the item that was on top in view while items move in above it. Side effect: a search that hides the selected game leaves nothing selected (Edit and Hide grey out) instead of picking a neighbour.

## Checks

- `make re` with `-Wall -Wextra -Werror` (the generated `resources.c` included): no warning; `make norm`: every file OK.
- At rest on the library page: **0.0–0.5 % CPU, ~139 MiB** (+3 MiB for the stylesheet and her icons).
- **fps cost** (`glmark2`, charger in, Balanced, `gnome-session-inhibit --inhibit idle:suspend`, the hub on the library grid beside it, run with the hub first on a rested chip): **3906 with the hub, 3912 without: −0.2 %**, noise (10 Nov −1.0 %, 29 Nov after milestone 7 −0.9 %).
- Not seen yet: the eye cue with its icon (built, needs a real session).
