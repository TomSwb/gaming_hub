/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   edit_manual.c                            :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 15:21:19 by TomSwb                                   */
/*   Updated: 2026/11/29 15:21:19 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

void	hub_edit_manual(GtkWidget *grid, t_manual *manual)
{
	t_hub_game	*game;
	GtkWidget	*choose;

	game = manual->game;
	manual->command = hub_manual_entry(grid, "Command", HUB_HINT_COMMAND, 5);
	manual->platform = hub_manual_entry(grid, "Platform",
			HUB_HINT_PLATFORM, 6);
	manual->cover = hub_manual_entry(grid, "Cover", HUB_HINT_COVER, 7);
	choose = gtk_button_new_with_label("Choose…");
	g_signal_connect(choose, "clicked", G_CALLBACK(hub_manual_choose), manual);
	gtk_grid_attach(GTK_GRID(grid), choose, 2, 7, 1, 1);
	if (game->command)
		gtk_editable_set_text(GTK_EDITABLE(manual->command), game->command);
	if (game->platform)
		gtk_editable_set_text(GTK_EDITABLE(manual->platform), game->platform);
	if (game->cover)
		gtk_editable_set_text(GTK_EDITABLE(manual->cover), game->cover);
}

const gchar	*hub_edit_check(t_manual *manual, gint *year)
{
	t_game_info	info;
	const gchar	*problem;

	if (!hub_edit_year(manual->year, year))
		return (HUB_EDIT_BAD_YEAR);
	if (manual->game->source != GAME_MANUAL)
		return (NULL);
	hub_manual_read(manual, &info);
	problem = hub_manual_problem(&info);
	hub_manual_forget(&info);
	return (problem);
}

void	hub_edit_manual_save(GKeyFile *file, t_manual *manual)
{
	t_game_info	info;

	hub_manual_read(manual, &info);
	hub_library_set(file, manual->game->key, HUB_GAME_COMMAND, info.command);
	hub_library_set(file, manual->game->key, HUB_GAME_PLATFORM, info.platform);
	hub_library_set(file, manual->game->key, HUB_GAME_COVER, info.cover);
	hub_manual_forget(&info);
}

GtkWidget	*hub_edit_remove_button(t_hub *hub)
{
	GtkWidget	*button;

	button = gtk_button_new_with_label(HUB_EDIT_REMOVE);
	gtk_widget_add_css_class(button, "destructive-action");
	g_signal_connect(button, "clicked", G_CALLBACK(hub_edit_remove), hub);
	return (button);
}

void	hub_edit_remove(GtkButton *self, gpointer user_data)
{
	t_hub		*hub;
	t_manual	*manual;

	hub = user_data;
	manual = &hub->library.manual;
	if (g_strcmp0(gtk_button_get_label(self), HUB_EDIT_REMOVE) == 0)
	{
		gtk_button_set_label(self, HUB_EDIT_SURE);
		return ;
	}
	g_key_file_remove_group(hub->library.file, manual->game->key, NULL);
	hub_library_rescan(hub);
	gtk_window_destroy(GTK_WINDOW(manual->window));
}
