/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   library_view.c                           :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/28 17:52:06 by TomSwb                                   */
/*   Updated: 2026/11/28 17:52:06 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

void	hub_view_focus(t_library *library, GtkListScrollFlags flags)
{
	GtkWidget	*view;
	guint		position;

	view = gtk_scrolled_window_get_child(GTK_SCROLLED_WINDOW(
				gtk_stack_get_visible_child(GTK_STACK(library->views))));
	position = gtk_single_selection_get_selected(library->selection);
	if (position == GTK_INVALID_LIST_POSITION
		&& g_list_model_get_n_items(G_LIST_MODEL(library->selection)) > 0)
		position = 0;
	if (position != GTK_INVALID_LIST_POSITION && GTK_IS_GRID_VIEW(view))
		gtk_grid_view_scroll_to(GTK_GRID_VIEW(view), position, flags, NULL);
	else if (position != GTK_INVALID_LIST_POSITION)
		gtk_list_view_scroll_to(GTK_LIST_VIEW(view), position, flags, NULL);
	else if (flags & GTK_LIST_SCROLL_FOCUS)
		gtk_widget_grab_focus(view);
}

void	hub_settings_save(t_library *library)
{
	gchar		*path;
	GKeyFile	*file;
	GError		*error;

	path = g_build_filename(g_get_user_config_dir(), HUB_CONFIG_DIR,
			HUB_SETTINGS_FILE, NULL);
	file = g_key_file_new();
	error = NULL;
	if (g_key_file_load_from_file(file, path, G_KEY_FILE_KEEP_COMMENTS,
			&error) || g_error_matches(error, G_FILE_ERROR, G_FILE_ERROR_NOENT))
	{
		hub_settings_put(file, library);
		g_clear_error(&error);
		g_key_file_save_to_file(file, path, &error);
	}
	if (error)
		g_printerr("%s: %s - settings not saved\n", path, error->message);
	g_clear_error(&error);
	g_key_file_free(file);
	g_free(path);
}

void	hub_view_changed(GObject *self, GParamSpec *pspec, gpointer user_data)
{
	(void)pspec;
	(void)self;
	hub_settings_save(user_data);
	hub_view_focus(user_data, GTK_LIST_SCROLL_FOCUS);
}

void	hub_view_load(t_library *library)
{
	gchar		*path;
	GKeyFile	*file;
	gchar		*view;

	path = g_build_filename(g_get_user_config_dir(), HUB_CONFIG_DIR,
			HUB_SETTINGS_FILE, NULL);
	file = g_key_file_new();
	view = NULL;
	if (g_key_file_load_from_file(file, path, G_KEY_FILE_NONE, NULL))
		view = g_key_file_get_string(file, HUB_VIEW_GROUP, HUB_VIEW_KEY, NULL);
	if (g_strcmp0(view, HUB_VIEW_GRID) == 0)
		gtk_stack_set_visible_child_name(GTK_STACK(library->views),
			HUB_VIEW_GRID);
	else if (view && g_strcmp0(view, HUB_VIEW_LIST) != 0)
		g_printerr("%s: %s=%s unknown - using %s\n", HUB_SETTINGS_FILE,
			HUB_VIEW_KEY, view, HUB_VIEW_LIST);
	g_free(view);
	g_key_file_free(file);
	g_free(path);
}

void	hub_settings_put(GKeyFile *file, t_library *library)
{
	g_key_file_set_string(file, HUB_VIEW_GROUP, HUB_VIEW_KEY,
		gtk_stack_get_visible_child_name(GTK_STACK(library->views)));
	g_key_file_set_string(file, HUB_VIEW_GROUP, HUB_SEARCH_KEY,
		gtk_editable_get_text(GTK_EDITABLE(library->search)));
	g_key_file_set_string(file, HUB_VIEW_GROUP, HUB_PLATFORM_KEY,
		hub_choice_name(library->platform));
	g_key_file_set_string(file, HUB_VIEW_GROUP, HUB_SOURCE_KEY,
		hub_choice_name(library->source));
	g_key_file_set_string(file, HUB_VIEW_GROUP, HUB_STATE_KEY,
		hub_choice_name(library->state));
	g_key_file_set_boolean(file, HUB_VIEW_GROUP, HUB_HIDDEN_KEY,
		gtk_check_button_get_active(GTK_CHECK_BUTTON(library->hidden)));
	g_key_file_set_string(file, HUB_VIEW_GROUP, HUB_GROUP_KEY,
		hub_choice_name(library->group));
	g_key_file_set_string(file, HUB_VIEW_GROUP, HUB_UNIVERSE_KEY,
		hub_choice_name(library->universe));
	g_key_file_set_string(file, HUB_VIEW_GROUP, HUB_TAG_KEY,
		hub_choice_name(library->tag));
}
