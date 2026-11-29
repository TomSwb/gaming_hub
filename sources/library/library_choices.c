/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   library_choices.c                        :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 08:57:35 by TomSwb                                   */
/*   Updated: 2026/11/29 08:57:35 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

GtkWidget	*hub_build_choice(t_library *library, const gchar *choices,
				GtkCustomFilterFunc match)
{
	gchar		**names;
	GtkWidget	*choice;

	names = g_strsplit(choices, ";", -1);
	choice = gtk_drop_down_new_from_strings((const gchar * const *)names);
	g_strfreev(names);
	gtk_multi_filter_append(GTK_MULTI_FILTER(library->filters),
		GTK_FILTER(gtk_custom_filter_new(match, choice, NULL)));
	g_signal_connect_swapped(choice, HUB_NOTIFY_CHOICE,
		G_CALLBACK(hub_filters_apply), library);
	return (choice);
}

gboolean	hub_source_match(gpointer item, gpointer user_data)
{
	guint	picked;

	picked = gtk_drop_down_get_selected(GTK_DROP_DOWN(user_data));
	if (picked == 0)
		return (TRUE);
	return ((guint)hub_game_cast(item)->source + 1 == picked);
}
