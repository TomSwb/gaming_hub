/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   library_platforms.c                      :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 09:17:58 by TomSwb                                   */
/*   Updated: 2026/11/29 09:17:58 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

gboolean	hub_platform_match(gpointer item, gpointer user_data)
{
	GtkDropDown		*choice;
	GtkStringObject	*picked;

	choice = GTK_DROP_DOWN(user_data);
	picked = gtk_drop_down_get_selected_item(choice);
	if (picked == NULL || gtk_drop_down_get_selected(choice) == 0)
		return (TRUE);
	return (g_strcmp0(hub_game_cast(item)->platform,
			gtk_string_object_get_string(picked)) == 0);
}

GPtrArray	*hub_names_list(GListModel *games, glong offset)
{
	GPtrArray	*names;
	guint		n;
	guint		i;
	t_hub_game	*game;
	gchar		*name;

	names = g_ptr_array_new();
	n = g_list_model_get_n_items(games);
	i = 0;
	while (i < n)
	{
		game = hub_game_cast(g_list_model_get_item(games, i));
		name = G_STRUCT_MEMBER(gchar *, game, offset);
		if (name && !g_ptr_array_find_with_equal_func(names,
				name, g_str_equal, NULL))
			g_ptr_array_add(names, name);
		g_object_unref(game);
		i++;
	}
	g_ptr_array_sort_values(names, (GCompareFunc)g_strcmp0);
	g_ptr_array_add(names, NULL);
	return (names);
}

void	hub_choice_refresh(GtkWidget *choice, GListModel *games, glong offset)
{
	GtkStringList	*list;
	GPtrArray		*names;
	gchar			*old;
	guint			pos;

	list = GTK_STRING_LIST(gtk_drop_down_get_model(
				GTK_DROP_DOWN(choice)));
	old = g_strdup(gtk_string_list_get_string(list,
				gtk_drop_down_get_selected(GTK_DROP_DOWN(choice))));
	names = hub_names_list(games, offset);
	gtk_string_list_splice(list, 1,
		g_list_model_get_n_items(G_LIST_MODEL(list)) - 1,
		(const char *const *)names->pdata);
	g_ptr_array_unref(names);
	pos = 0;
	if (old)
		pos = gtk_string_list_find(list, old);
	if (pos == G_MAXUINT)
		pos = 0;
	gtk_drop_down_set_selected(GTK_DROP_DOWN(choice), pos);
	g_free(old);
}

gboolean	hub_universe_match(gpointer item, gpointer user_data)
{
	GtkDropDown		*choice;
	GtkStringObject	*picked;

	choice = GTK_DROP_DOWN(user_data);
	picked = gtk_drop_down_get_selected_item(choice);
	if (picked == NULL || gtk_drop_down_get_selected(choice) == 0)
		return (TRUE);
	return (g_strcmp0(hub_game_cast(item)->universe,
			gtk_string_object_get_string(picked)) == 0);
}
