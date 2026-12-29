/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   defaults.h                               :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/11 08:45:19 by TomSwb                                   */
/*   Updated: 2026/11/23 22:01:33 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#ifndef DEFAULTS_H
# define DEFAULTS_H

// === Settings === //

# define HUB_DEF_SESSION 120
# define HUB_SESSION_LOWEST 5
# define HUB_SESSION_HIGHEST 360
# define HUB_SESSION_STEP 5

# define HUB_BAT_LOW 25

# define HUB_DEF_WIND_DOWN 10
# define HUB_WIND_DOWN_LOWEST 1
# define HUB_WIND_DOWN_HIGHEST 30
# define HUB_WIND_DOWN_STEP 1

# define HUB_DEF_BREAK_EVERY 50
# define HUB_BREAK_MIN_EVERY 5 // MIN = minimum
# define HUB_BREAK_MAX_EVERY 90
# define HUB_BREAK_STEP 5

# define HUB_DEF_EYE_CUE_MIN 20
# define HUB_DEF_EYE_CUE_LENGTH 20

# define HUB_SOUND "/usr/share/sounds/freedesktop/stereo/bell.oga"
# define HUB_DEF_POPUPS TRUE
# define HUB_DEF_SOUND TRUE

# define HUB_BLUEZ_NAME "org.bluez"
# define HUB_BLUEZ_DEVICE "org.bluez.Device1"
# define HUB_BLUEZ_BATTERY "org.bluez.Battery1"
# define HUB_PA_BT_ADDRESS "api.bluez5.address"
# define HUB_PA_SHORT_NAME "device.profile.description"
# define HUB_PA_KEY "sink"
# define HUB_PA_ADDR "address"

# define HUB_PPD_NAME "org.freedesktop.UPower.PowerProfiles"
# define HUB_PPD_PATH "/org/freedesktop/UPower/PowerProfiles"
# define HUB_PPD_IFACE "org.freedesktop.UPower.PowerProfiles"
# define HUB_PPD_ACTIVE "ActiveProfile"
# define HUB_PPD_PROFILES "Profiles"
# define HUB_PPD_KEY "profile"
# define HUB_PPD_METH_NAME "org.freedesktop.DBus.Properties.Set"

# define HUB_GAME_TYPE_NAME "HubGame"
# define HUB_GAME_NAME "name"
# define HUB_GAME_SOURCE "source"
# define HUB_GAME_PLATFORM "platform"
# define HUB_GAME_ID "id"
# define HUB_GAME_PATH "path"
# define HUB_GAME_COMMAND "command"
# define HUB_GAME_COVER "cover"
# define HUB_GAME_STATE "state"
# define HUB_GAME_HIDDEN "hidden"
# define HUB_NOTIFY_STATE "notify::state"
# define HUB_NOTIFY_VIEW "notify::visible-child-name"
# define HUB_GAME_UNIVERSE "universe"
# define HUB_GAME_SERIES "series"
# define HUB_GAME_YEAR "year"
# define HUB_GAME_TAGS "tags"
# define HUB_GAME_TITLE "title"

# define HUB_STEAM_PATH "path"
# define HUB_STEAM_ROOT "libraryfolders"
# define HUB_STEAM_FOLDERS ".local/share/Steam/steamapps/libraryfolders.vdf"
# define HUB_STEAM_APPS "steamapps"
# define HUB_STEAM_PREFIX "appmanifest_"
# define HUB_STEAM_SUFFIX ".acf"
# define HUB_STEAM_ID "appid"
# define HUB_STEAM_NAME "name"
# define HUB_STEAM_DIR "installdir"
# define HUB_STEAM_OWNER "LastOwner"
# define HUB_STEAM_SKIP "228980;4099820;1391110;4183110"
# define HUB_STEAM_NO_OWNER "0"
# define HUB_STEAM_SEP ";"
# define HUB_STEAM_COMMON "common"
# define HUB_STEAM_PLATFORM "Steam"
# define HUB_STEAM_STATE "AppState"
# define HUB_STEAM_RUN "steam://rungameid/%s"
# define HUB_STEAM_COVERS ".local/share/Steam/appcache/librarycache"
# define HUB_STEAM_COVER_TALL "library_600x900.jpg"
# define HUB_STEAM_COVER_SMALL "library_capsule.jpg"

# define HUB_CONFIG_DIR "gaming_hub"
# define HUB_PLATFORMS_FILE "platforms.ini"
# define HUB_PLAT_FOLDER "folder"
# define HUB_PLAT_EXTS "extensions"
# define HUB_PLAT_COMMAND "command"
# define HUB_PLAT_COVER "cover"
# define HUB_HOME_PREFIX "~/"
# define HUB_ROOT_DIR '/'
# define HUB_ROOT_PATH "/"
# define HUB_AUTOFS "autofs"
# define HUB_HOME_PREFIX_L 2
# define HUB_DATA_DIR "gaming_hub"
# define HUB_LIBRARY_FILE "library.ini"
# define HUB_BROKEN_SUFFIX ".broken"
# define HUB_KEY_STEAM "steam:%s"
# define HUB_KEY_EMULATOR "emulator:%s"
# define HUB_KEY_MANUAL "manual:%s"

# define HUB_SEARCH_HINT "Search games"
// order must follow t_game_source ("All" first)
# define HUB_SOURCE_CHOICES "All sources;Steam;Emulator;Manual"
// order must follow t_game_state ("All" first)
# define HUB_STATE_CHOICES "All states;Ready;Drive not connected;Not installed"
# define HUB_NOTIFY_CHOICE "notify::selected"
# define HUB_PLATFORM_ALL "All platforms"
# define HUB_RESET_LABEL "Reset filters"
# define HUB_HIDDEN_LABEL "Show hidden"
# define HUB_HIDE_LABEL "Hide"
# define HUB_UNHIDE_LABEL "Unhide"

# define HUB_MANUAL_BUTTON "Add a game…"
# define HUB_EDIT_BUTTON "Edit game…"
# define HUB_EDIT_TITLE "Edit game"
# define HUB_EDIT_SAVE "Save"
# define HUB_HINT_UNIVERSE "Mario, Sonic… (empty: Standalone)"
# define HUB_HINT_SERIES "Super Mario Galaxy…"
# define HUB_HINT_YEAR "Release year, e.g. 2007"
# define HUB_TAG_CROSSOVER "Crossover"
# define HUB_TAG_LOCAL "Local multiplayer"
# define HUB_EDIT_PICK "Pick…"
# define HUB_YEAR_LOWEST 1970
# define HUB_YEAR_HIGHEST 2100
# define HUB_EDIT_BAD_YEAR "Year: a number from 1970 to 2100, or empty."
# define HUB_MANUAL_TITLE "Game not showing? Add it manually"
# define HUB_EDIT_REMOVE "Remove"
# define HUB_EDIT_SURE "Click again to remove"
# define HUB_DIALOG_WIDTH 600
# define HUB_DIALOG_MARGIN 12
# define HUB_HINT_NAME "Jak II"
# define HUB_HINT_COMMAND "Full path and arguments (no ~, no gamemoderun)"
# define HUB_HINT_PLATFORM "PS2, PC…"
# define HUB_HINT_COVER "Optional: an image, ideally 2:3"
# define HUB_MANUAL_EMPTY "Name, command and platform are needed."
# define HUB_MANUAL_NO_PROGRAM "Program not found: give full path, without ~."
# define HUB_MANUAL_NO_COVER "No image file at that cover path."
# define HUB_MANUAL_DUPLICATE "A manual game already has this name."

# define HUB_DISC_HEADER 32
# define HUB_DISC_ID_LEN 6
# define HUB_WII_OFFSET 24
# define HUB_WII_MAGIC "\x5D\x1C\x9E\xA3"
# define HUB_GC_OFFSET 28
# define HUB_GC_MAGIC "\xC2\x33\x9F\x3D"
# define HUB_MAGIC_LEN 4

# define HUB_STARTING "Starting ..."
# define HUB_PLAYING "Playing"
# define HUB_PLUG_IN "Plug in %s"
# define HUB_NOT_INSTALLED "Not installed"
# define HUB_HIDDEN "Hidden"
# define HUB_ROW_DIM 0.5
# define HUB_NOT_READY "%s: not ready, not started\n"

# define HUB_ICON_GAME "ch.bitminded.GamingHub"
# define HUB_TILE_WIDTH 160
# define HUB_TILE_HEIGHT 240
# define HUB_TILE_ICON 64
# define HUB_TILE_LINES 2
# define HUB_TILE_CHARS 18
# define HUB_GRID_COLUMNS 20
# define HUB_VIEW_LIST "list"
# define HUB_VIEW_GRID "grid"
# define HUB_SETTINGS_FILE "settings.ini"
# define HUB_VIEW_GROUP "library"
# define HUB_VIEW_KEY "view"
# define HUB_SEARCH_KEY "search"
# define HUB_PLATFORM_KEY "platform"
# define HUB_SOURCE_KEY "source"
# define HUB_STATE_KEY "state"
# define HUB_HIDDEN_KEY "hidden"

# define HUB_GAMEMODE "gamemoderun"
# define HUB_FILE_MARK "%f"
# define HUB_ID_MARK "%i"

# define HUB_GROUP_SEP "\t"
# define HUB_COUNT_SERIES "series"
# define HUB_COUNT_REAL "real"
# define HUB_COUNT_REALS "reals"
# define HUB_COUNT_OTHERS "others"
# define HUB_SERIES_MIN 2
# define HUB_STANDALONE "Standalone"
# define HUB_GROUP_SERIES "%s · %s"
# define HUB_GROUP_OTHER "Other %s games"
# define HUB_SECTION_FIRST "0"
# define HUB_SECTION_LAST "1"
# define HUB_ORDER_FORMAT "%s\t%04d\t%s"
# define HUB_YEAR_UNKNOWN 9999
# define HUB_GROUP_LABEL "Group by"
# define HUB_GROUP_CHOICES "Universe → series;Platform;Source;None"
# define HUB_GROUP_KEY "group"
# define HUB_UNIVERSE_ALL "All universes"
# define HUB_TAG_CHOICES "All tags;Crossover;Local multiplayer"
# define HUB_UNIVERSE_KEY "universe"
# define HUB_TAG_KEY "tag"

# define HUB_GAME_WIDE "wide"
# define HUB_PLAT_WIDE "wide"
# define HUB_STEAM_WIDE "header.jpg"
# define HUB_STEAM_WIDE_NEW "library_header.jpg"
# define HUB_THUMB_WIDTH 96
# define HUB_THUMB_HEIGHT 45
# define HUB_THUMB_ICON 32
# define HUB_FLOW_MAX 20

# define HUB_TILE_CSS "hub-tile"
# define HUB_CSS_ERROR "hub-warning"
# define HUB_HEADER_CSS "hub-heading"
# define HUB_DIM_CSS "hub-dim"
# define HUB_CSS_PATH "/ch/bitminded/GamingHub/style.css"
# define HUB_CARD_CSS "hub-card"
# define HUB_CALM_CSS "hub-calm"
# define HUB_COUNT_CSS "hub-countdown"
# define HUB_STAT_CSS "hub-stat"
# define HUB_TAG_CSS "hub-tag"
# define HUB_EYE_CSS "hub-eye"
# define HUB_SECTIONS_WIDTH 600
# define HUB_STRETCH_ICON "hub-stretch"
# define HUB_ROLL_NECK_ICON "hub-neck"
# define HUB_DRINK_WATER_ICON "hub-water"
# define HUB_ICON_EYE "hub-eye"
# define HUB_TIMER_ICON "hub-time"
# define HUB_EYE_SIZE 32
# define HUB_VIEWS_CSS "hub-views"
# define HUB_LIST_WIDTH 700

#endif
