/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   library_hide.c                           :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 10:41:46 by TomSwb                                   */
/*   Updated: 2026/11/29 10:41:46 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

gboolean	hub_hidden_match(gpointer item, gpointer user_data)
{
	if (!hub_game_cast(item)->hidden)
		return (TRUE);
	return (gtk_check_button_get_active(GTK_CHECK_BUTTON(user_data)));
}

GtkWidget	*hub_build_hidden(t_library *library)
{
	GtkWidget	*box;
	GtkWidget	*check;

	box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
	library->hide = gtk_button_new_with_label(HUB_HIDE_LABEL);
	g_signal_connect_swapped(library->hide, "clicked",
		G_CALLBACK(hub_hide_clicked), library);
	gtk_box_append(GTK_BOX(box), library->hide);
	g_signal_connect_swapped(library->selection, "notify::selected-item",
		G_CALLBACK(hub_hide_update), library);
	hub_hide_update(library);
	check = gtk_check_button_new_with_label(HUB_HIDDEN_LABEL);
	library->hidden = check;
	gtk_multi_filter_append(GTK_MULTI_FILTER(library->filters),
		GTK_FILTER(gtk_custom_filter_new(hub_hidden_match, check, NULL)));
	g_signal_connect_swapped(check, "toggled",
		G_CALLBACK(hub_filters_apply), library);
	gtk_box_append(GTK_BOX(box), check);
	return (box);
}

void	hub_hide_set(t_library *library, t_hub_game *game, gboolean hidden)
{
	t_game_info	info;
	gchar		*group;

	ft_bzero(&info, sizeof(info));
	info.source = game->source;
	info.name = game->name;
	info.id = game->id;
	group = hub_library_key(&info);
	if (hidden)
		g_key_file_set_boolean(library->file, group, HUB_GAME_HIDDEN, TRUE);
	else
		g_key_file_remove_key(library->file, group, HUB_GAME_HIDDEN, NULL);
	g_free(group);
	game->hidden = hidden;
	hub_library_save(library);
	g_object_notify(G_OBJECT(game), HUB_GAME_STATE);
	gtk_filter_changed(GTK_FILTER(library->filters),
		GTK_FILTER_CHANGE_DIFFERENT);
	hub_hide_update(library);
}

void	hub_hide_clicked(t_library *library)
{
	t_hub_game	*game;

	game = gtk_single_selection_get_selected_item(library->selection);
	if (game == NULL || (!game->hidden && game->state != GAME_NOT_INSTALLED))
		return ;
	hub_hide_set(library, game, !game->hidden);
	hub_view_focus(library, GTK_LIST_SCROLL_FOCUS);
}

void	hub_hide_update(t_library *library)
{
	t_hub_game	*game;

	game = gtk_single_selection_get_selected_item(library->selection);
	if (game && game->hidden)
		gtk_button_set_label(GTK_BUTTON(library->hide), HUB_UNHIDE_LABEL);
	else
		gtk_button_set_label(GTK_BUTTON(library->hide), HUB_HIDE_LABEL);
	gtk_widget_set_sensitive(library->hide, game && (game->hidden
			|| game->state == GAME_NOT_INSTALLED));
}
