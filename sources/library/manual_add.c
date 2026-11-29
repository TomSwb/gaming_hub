/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   manual_add.c                             :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/28 23:24:21 by TomSwb                                   */
/*   Updated: 2026/11/28 23:24:21 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

gchar	*hub_manual_text(GtkWidget *entry)
{
	gchar	*text;

	text = g_strstrip(g_strdup(gtk_editable_get_text(GTK_EDITABLE(entry))));
	if (text[0] != '\0')
		return (text);
	g_free(text);
	return (NULL);
}

void	hub_manual_read(t_manual *manual, t_game_info *info)
{
	info->source = GAME_MANUAL;
	info->id = NULL;
	info->path = NULL;
	info->name = hub_manual_text(manual->name);
	info->command = hub_manual_text(manual->command);
	info->platform = hub_manual_text(manual->platform);
	info->cover = hub_manual_text(manual->cover);
	info->wide = NULL;
}

const gchar	*hub_manual_problem(const t_game_info *info)
{
	if (!info->name || !info->command || !info->platform)
		return (HUB_MANUAL_EMPTY);
	if (!hub_program_exists(info->command))
		return (HUB_MANUAL_NO_PROGRAM);
	if (info->cover && !g_file_test(info->cover, G_FILE_TEST_IS_REGULAR))
		return (HUB_MANUAL_NO_COVER);
	return (NULL);
}

void	hub_manual_forget(t_game_info *info)
{
	g_free((gpointer)info->name);
	g_free((gpointer)info->command);
	g_free((gpointer)info->platform);
	g_free((gpointer)info->cover);
}

void	hub_manual_add(GtkButton *self, gpointer user_data)
{
	t_hub		*hub;
	t_manual	*manual;
	t_game_info	info;
	const gchar	*problem;

	(void)self;
	hub = user_data;
	manual = &hub->library.manual;
	hub_manual_read(manual, &info);
	problem = hub_manual_problem(&info);
	if (!problem && !hub_manual_save(hub, &info))
		problem = HUB_MANUAL_DUPLICATE;
	hub_manual_forget(&info);
	if (problem)
		gtk_label_set_text(GTK_LABEL(manual->message), problem);
	else
		gtk_window_destroy(GTK_WINDOW(manual->window));
}
