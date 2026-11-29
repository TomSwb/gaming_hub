/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   library_tools.c                          :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 08:36:42 by TomSwb                                   */
/*   Updated: 2026/11/29 08:36:42 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

GtkWidget	*hub_build_library_tools(t_hub *hub, GtkWidget *page)
{
	GtkWidget	*row;
	GtkWidget	*search;

	row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
	search = gtk_search_entry_new();
	hub->library.search = search;
	gtk_widget_set_hexpand(search, TRUE);
	gtk_search_entry_set_placeholder_text(GTK_SEARCH_ENTRY(search),
		HUB_SEARCH_HINT);
	gtk_search_entry_set_key_capture_widget(GTK_SEARCH_ENTRY(search), page);
	gtk_multi_filter_append(GTK_MULTI_FILTER(hub->library.filters),
		GTK_FILTER(gtk_custom_filter_new(hub_search_match, search, NULL)));
	g_signal_connect_swapped(search, "search-changed",
		G_CALLBACK(hub_filters_apply), &hub->library);
	gtk_box_append(GTK_BOX(row), search);
	gtk_box_append(GTK_BOX(row), hub_build_choice(&hub->library,
			HUB_PLATFORM_ALL, hub_platform_match, &hub->library.platform));
	gtk_box_append(GTK_BOX(row), hub_build_choice(&hub->library,
			HUB_SOURCE_CHOICES, hub_source_match, &hub->library.source));
	gtk_box_append(GTK_BOX(row), hub_build_choice(&hub->library,
			HUB_STATE_CHOICES, hub_state_match, &hub->library.state));
	gtk_box_append(GTK_BOX(row), hub_build_reset(&hub->library));
	gtk_box_append(GTK_BOX(row), hub_build_hidden(&hub->library));
	hub_filters_load(&hub->library);
	return (row);
}

gboolean	hub_search_match(gpointer item, gpointer user_data)
{
	const gchar	*text;

	text = gtk_editable_get_text(GTK_EDITABLE(user_data));
	if (text[0] == '\0')
		return (TRUE);
	return (g_str_match_string(text, hub_game_cast(item)->name, TRUE));
}

void	hub_filters_apply(t_library *library)
{
	gtk_filter_changed(GTK_FILTER(library->filters),
		GTK_FILTER_CHANGE_DIFFERENT);
	hub_settings_save(library);
	hub_view_focus(library, GTK_LIST_SCROLL_NONE);
}

void	hub_filters_load(t_library *library)
{
	gchar		*path;
	GKeyFile	*file;
	gchar		*search;

	path = g_build_filename(g_get_user_config_dir(), HUB_CONFIG_DIR,
			HUB_SETTINGS_FILE, NULL);
	file = g_key_file_new();
	if (g_key_file_load_from_file(file, path, G_KEY_FILE_NONE, NULL))
	{
		hub_filters_pick(file, library);
		gtk_check_button_set_active(GTK_CHECK_BUTTON(library->hidden),
			g_key_file_get_boolean(file, HUB_VIEW_GROUP,
				HUB_HIDDEN_KEY, NULL));
		search = g_key_file_get_string(file, HUB_VIEW_GROUP, HUB_SEARCH_KEY,
				NULL);
		if (search)
			gtk_editable_set_text(GTK_EDITABLE(library->search), search);
		g_free(search);
	}
	g_key_file_free(file);
	g_free(path);
}

void	hub_filters_pick(GKeyFile *file, t_library *library)
{
	hub_choice_pick(file, HUB_PLATFORM_KEY, library->platform, TRUE);
	hub_choice_pick(file, HUB_UNIVERSE_KEY, library->universe, TRUE);
	hub_choice_pick(file, HUB_SOURCE_KEY, library->source, FALSE);
	hub_choice_pick(file, HUB_STATE_KEY, library->state, FALSE);
	hub_choice_pick(file, HUB_TAG_KEY, library->tag, FALSE);
	hub_choice_pick(file, HUB_GROUP_KEY, library->group, FALSE);
}
