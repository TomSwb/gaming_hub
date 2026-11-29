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
				GtkCustomFilterFunc match, GtkWidget **slot)
{
	gchar		**names;
	GtkWidget	*choice;

	names = g_strsplit(choices, ";", -1);
	choice = gtk_drop_down_new_from_strings((const gchar * const *)names);
	*slot = choice;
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

gboolean	hub_state_match(gpointer item, gpointer user_data)
{
	guint	picked;

	picked = gtk_drop_down_get_selected(GTK_DROP_DOWN(user_data));
	if (picked == 0)
		return (TRUE);
	return ((guint)hub_game_cast(item)->state + 1 == picked);
}

const gchar	*hub_choice_name(GtkWidget *choice)
{
	gpointer	picked;

	picked = gtk_drop_down_get_selected_item(GTK_DROP_DOWN(choice));
	if (picked == NULL)
		return ("");
	return (gtk_string_object_get_string(picked));
}

void	hub_choice_pick(GKeyFile *file, const gchar *key, GtkWidget *choice,
			gboolean add)
{
	gchar			*name;
	GtkStringList	*list;
	guint			pos;

	name = g_key_file_get_string(file, HUB_VIEW_GROUP, key, NULL);
	if (!name)
		return ;
	list = GTK_STRING_LIST(gtk_drop_down_get_model(GTK_DROP_DOWN(choice)));
	pos = gtk_string_list_find(list, name);
	if (pos == G_MAXUINT && add)
	{
		gtk_string_list_append(list, name);
		pos = g_list_model_get_n_items(G_LIST_MODEL(list)) - 1;
	}
	if (pos != G_MAXUINT)
		gtk_drop_down_set_selected(GTK_DROP_DOWN(choice), pos);
	g_free(name);
}
