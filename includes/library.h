/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   library.h                                :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/23 10:06:23 by TomSwb                                   */
/*   Updated: 2026/11/23 10:06:23 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBRARY_H
# define LIBRARY_H

// === Library === //

# include "structs.h"

// === Functions === //

// sources/library/

// hub_game.c
GType		hub_game_get_type(void);
void		hub_game_class_init(gpointer klass, gpointer data);
void		hub_game_init(GTypeInstance *instance, gpointer klass);
void		hub_game_finalize(GObject *object);
t_hub_game	*hub_game_new(const t_game_info *info);

// hub_game_props.c
void		hub_game_install_props(GObjectClass *object_class);
void		hub_game_set_property(GObject *object, guint prop_id,
				const GValue *value, GParamSpec *pspec);
void		hub_game_get_property(GObject *object, guint prop_id,
				GValue *value, GParamSpec *pspec);
t_hub_game	*hub_game_cast(gpointer object);

// library_store.c
void		hub_library_rescan(t_hub *hub);
void		hub_library_reselect(t_library *library);

// library_rows.c
void		hub_row_setup(GtkSignalListItemFactory *self, GObject *object,
				gpointer user_data);
void		hub_row_bind(GtkSignalListItemFactory *self, GObject *object,
				gpointer user_data);
void		hub_item_state(GtkWidget *widget, const t_hub_game *game);
void		hub_item_notify(GObject *self, GParamSpec *pspec,
				gpointer user_data);
void		hub_item_unbind(GtkSignalListItemFactory *self, GObject *object,
				gpointer user_data);

// library_build.c
GtkWidget	*hub_build_library(t_hub *hub);
GtkWidget	*hub_build_list(t_hub *hub);
GtkWidget	*hub_build_library_page(t_hub *hub);
void		hub_library_refresh(GtkButton *self, gpointer user_data);
void		hub_library_chain(t_library *library);

// keyvalues.c
gboolean	hub_kv_enter(t_kv_cursor *cursor, const gchar *key);
t_kv_token	hub_kv_next(t_kv_cursor *cursor, gchar **text);
void		hub_kv_skip_space(t_kv_cursor *cursor);
t_kv_token	hub_kv_read_string(t_kv_cursor *cursor, gchar **text);
gboolean	hub_kv_skip_block(t_kv_cursor *cursor);

// keyvalues_2.c
gchar		*hub_kv_load(const gchar *path, t_kv_cursor *cursor);
t_kv_token	hub_kv_pair(t_kv_cursor *cursor, gchar **name,
				gchar **value);
void		hub_kv_take(gchar **slot, gchar **value);

// steam.c
void		hub_steam_scan(GKeyFile *file);
gboolean	hub_steam_folders(GKeyFile *file, t_kv_cursor *cursor);
void		hub_steam_library(GKeyFile *file, const gchar *lib);
gchar		*hub_steam_lib_path(t_kv_cursor *cursor);
void		hub_steam_app_free(t_steam_app *app);

// steam_app.c
void		hub_steam_app(GKeyFile *file, const gchar *folder,
				const gchar *name);
void		hub_steam_app_keep(t_steam_app *app, const gchar *key,
				gchar **value);
gboolean	hub_steam_app_read(t_kv_cursor *cursor, t_steam_app *app);
gboolean	hub_steam_app_skip(const t_steam_app *app);
void		hub_steam_app_add(GKeyFile *file, t_steam_app *app,
				const gchar *folder);

// platforms.c
void		hub_platforms_scan(GKeyFile *file);
void		hub_platform_read(GKeyFile *file, GKeyFile *platform,
				const gchar *group);
gboolean	hub_platform_ext_ok(const gchar *name, gchar **extensions);
void		hub_platform_folder(GKeyFile *file, const t_platform *plat);
void		hub_platform_add(GKeyFile *file, const t_platform *plat,
				const gchar *name);

// paths.c
void		hub_path_expand(gchar **path);
gchar		*hub_platform_cover(const gchar *pattern, const gchar *id);
gboolean	hub_program_exists(const gchar *command);
void		hub_platform_patterns(GKeyFile *platform, t_platform *plat);

// names.c
void		hub_name_clear(t_dump_name *dump);
gboolean	hub_name_split(const gchar *file, gsize len, t_dump_name *dump);
gboolean	hub_name_parse(const gchar *file, t_dump_name *dump);

// disc.c
gboolean	hub_disc_id(const gchar *path, gchar *id);
void		hub_disc_check(const gchar *path, t_dump_name *dump);

// library_pick.c
void		hub_library_activate(GtkWidget *self, guint position,
				gpointer user_data);
void		hub_library_plan(t_hub *hub);
GtkWidget	*hub_build_plan_page(t_hub *hub);
void		hub_library_back(GtkButton *self, gpointer user_data);

// library_file.c
void		hub_library_load(t_library *library);
void		hub_library_entry(GListStore *store, GKeyFile *file,
				const gchar *group);
void		hub_library_fill(t_library *library);
void		hub_library_save(t_library *library);
void		hub_game_extras(t_hub_game *game, GKeyFile *file,
				const gchar *group);

// library_entry.c
gchar		*hub_library_key(const t_game_info *info);
void		hub_library_set(GKeyFile *file, const gchar *group,
				const gchar *key, const gchar *value);
void		hub_library_remember(GKeyFile *file, const t_game_info *info);
gboolean	hub_manual_save(t_hub *hub, const t_game_info *info);

// library_state.c
gsize		hub_state_under(const gchar *path, const gchar *point);
gboolean	hub_state_mount(GList *mounts, const gchar *path,
				const gchar **point);
void		hub_game_check(t_hub_game *game, GList *mounts);
void		hub_library_check(t_library *library);
gboolean	hub_state_present(const gchar *path);

// library_drives.c
void		hub_drives_changed(GVolumeMonitor *self, gpointer object,
				gpointer user_data);
void		hub_drives_watch(t_hub *hub);
void		hub_drive_woken(GObject *source, GAsyncResult *result,
				gpointer user_data);
void		hub_drive_wake(GHashTable *seen, t_hub_game *game,
				t_library *library);
void		hub_drive_added(GVolumeMonitor *self, GVolume *volume,
				gpointer user_data);

// library_tiles.c
GtkWidget	*hub_tile_slot(gint width, gint height, gint icon);
void		hub_tile_setup(GtkSignalListItemFactory *self, GObject *object,
				gpointer user_data);
void		hub_tile_bind(GtkSignalListItemFactory *self, GObject *object,
				gpointer user_data);
GtkWidget	*hub_build_grid(t_hub *hub);
void		hub_tile_cover(GtkWidget *slot, const t_hub_game *game,
				GHashTable *covers);

// library_view.c
void		hub_view_focus(t_library *library, GtkListScrollFlags flags);
void		hub_settings_save(t_library *library);
void		hub_view_changed(GObject *self,
				GParamSpec *pspec, gpointer user_data);
void		hub_view_load(t_library *library);
void		hub_settings_put(GKeyFile *file, t_library *library);

// steam_cover.c
gchar		*hub_steam_cover_find(const gchar *dir, const gchar *name);
gchar		*hub_steam_cover(const gchar *id);
gchar		*hub_steam_wide(const gchar *id);

// covers.c
GdkTexture	*hub_cover_load(const gchar *path, gint width, gint height);
void		hub_cover_free(gpointer texture);
GdkTexture	*hub_cover_get(GHashTable *covers, const gchar *path, gint width,
				gint height);
void		hub_row_cover(GtkWidget *slot, const t_hub_game *game,
				GHashTable *thumbs);

// manual_dialog.c
GtkWidget	*hub_manual_entry(GtkWidget *grid, const gchar *text,
				const gchar *hint, gint row);
void		hub_manual_close(GtkButton *self, gpointer user_data);
GtkWidget	*hub_manual_buttons(t_hub *hub);
GtkWidget	*hub_manual_build(t_hub *hub);
void		hub_manual_open(GtkButton *self, gpointer user_data);

// manual_add.c
gchar		*hub_manual_text(GtkWidget *entry);
void		hub_manual_read(t_manual *manual, t_game_info *info);
const gchar	*hub_manual_problem(const t_game_info *info);
void		hub_manual_forget(t_game_info *info);
void		hub_manual_add(GtkButton *self, gpointer user_data);

// manual_cover.c
void		hub_manual_chosen(GObject *source, GAsyncResult *result,
				gpointer user_data);
void		hub_manual_choose(GtkButton *self, gpointer user_data);

// library_tools.c
GtkWidget	*hub_build_library_tools(t_hub *hub, GtkWidget *page);
gboolean	hub_search_match(gpointer item, gpointer user_data);
void		hub_filters_apply(t_library *library);
void		hub_filters_load(t_library *library);
void		hub_filters_pick(GKeyFile *file, t_library *library);

// library_choices.c
GtkWidget	*hub_build_choice(t_library *library, const gchar *choices,
				GtkCustomFilterFunc match, GtkWidget **slot);
gboolean	hub_source_match(gpointer item, gpointer user_data);
gboolean	hub_state_match(gpointer item, gpointer user_data);
const gchar	*hub_choice_name(GtkWidget *choice);
void		hub_choice_pick(GKeyFile *file, const gchar *key, GtkWidget *choice,
				gboolean add);

// library_platforms.c
gboolean	hub_platform_match(gpointer item, gpointer user_data);
GPtrArray	*hub_names_list(GListModel *games, glong offset);
void		hub_choice_refresh(GtkWidget *choice, GListModel *games,
				glong offset);
gboolean	hub_universe_match(gpointer item, gpointer user_data);

// library_reset.c
void		hub_filters_reset(t_library *library);
GtkWidget	*hub_build_reset(t_library *library);

// library_hide.c
gboolean	hub_hidden_match(gpointer item, gpointer user_data);
GtkWidget	*hub_build_hidden(t_library *library);
void		hub_hide_set(t_library *library, t_hub_game *game, gboolean hidden);
void		hub_hide_clicked(t_library *library);
void		hub_hide_update(t_library *library);

// edit_dialog.c
GtkWidget	*hub_build_game_buttons(t_hub *hub);
void		hub_edit_update(t_library *library);
GtkWidget	*hub_dialog_new(GtkButton *self, t_manual *manual,
				const gchar *title, GtkWidget *box);
void		hub_edit_open(GtkButton *self, gpointer user_data);
GtkWidget	*hub_edit_build(t_hub *hub);

// edit_fields.c
void		hub_edit_tags(GtkWidget *grid, t_manual *manual, gint row);
GtkWidget	*hub_edit_buttons(t_hub *hub);
gboolean	hub_game_has_tag(const t_hub_game *game, const gchar *tag);
void		hub_edit_fill(t_manual *manual);

// edit_choices.c
void		hub_edit_pick(t_hub *hub, GtkWidget *grid, glong offset, gint row);
void		hub_edit_picked(GObject *self, GParamSpec *pspec,
				gpointer user_data);

// edit_save.c
gboolean	hub_edit_year(GtkWidget *entry, gint *year);
void		hub_edit_write(GKeyFile *file, t_manual *manual, gint year);
void		hub_edit_save(GtkButton *self, gpointer user_data);
void		hub_edit_name(GKeyFile *file, t_manual *manual);
void		hub_edit_tags_save(GKeyFile *file, t_manual *manual);

// edit_manual.c
void		hub_edit_manual(GtkWidget *grid, t_manual *manual);
const gchar	*hub_edit_check(t_manual *manual, gint *year);
void		hub_edit_manual_save(GKeyFile *file, t_manual *manual);
GtkWidget	*hub_edit_remove_button(t_hub *hub);
void		hub_edit_remove(GtkButton *self, gpointer user_data);

// group_count.c
gchar		*hub_group_key(const gchar *kind, const gchar *universe,
				const gchar *series);
void		hub_group_add(GHashTable *counts, gchar *key);
gint		hub_group_get(GHashTable *counts, gchar *key);
void		hub_group_kind(GHashTable *counts, const t_hub_game *game);
void		hub_groups_pass(GListModel *games, GHashTable *counts,
				gboolean first);

// group_keys.c
void		hub_groups_update(t_library *library);
void		hub_game_keys(t_hub_game *game, gchar *group, gchar *section,
				gboolean dated);
gchar		*hub_group_section(const gchar *universe, const gchar *series);
gchar		*hub_game_header(const t_hub_game *game, GHashTable *counts,
				gboolean real);
void		hub_game_group(t_hub_game *game, GHashTable *counts);

// group_sort.c
gint		hub_sort_order(gconstpointer a, gconstpointer b,
				gpointer user_data);
gint		hub_sort_section(gconstpointer a, gconstpointer b,
				gpointer user_data);
void		hub_header_setup(GtkSignalListItemFactory *self, GObject *object,
				gpointer user_data);
void		hub_header_bind(GtkSignalListItemFactory *self, GObject *object,
				gpointer user_data);
void		hub_game_group_by(t_library *library, t_hub_game *game,
				GHashTable *counts);

// group_row.c
GtkWidget	*hub_build_group_row(t_library *library);
void		hub_group_changed(t_library *library);
gboolean	hub_tag_match(gpointer item, gpointer user_data);

// library_list.c
GtkWidget	*hub_row_text(void);
GtkWidget	*hub_flow_new(void);

#endif
