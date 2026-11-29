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
	g_signal_connect(search, "search-changed",
		G_CALLBACK(hub_filters_apply), &hub->library);
	gtk_box_append(GTK_BOX(row), search);
	gtk_box_append(GTK_BOX(row), hub_build_choice(&hub->library,
			HUB_SOURCE_CHOICES, hub_source_match));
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
}
