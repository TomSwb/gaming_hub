/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   edit_save.c                              :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 14:54:51 by TomSwb                                   */
/*   Updated: 2026/11/29 14:54:51 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

gboolean	hub_edit_year(GtkWidget *entry, gint *year)
{
	gchar		*text;
	guint64		value;
	gboolean	ok;

	*year = 0;
	text = hub_manual_text(entry);
	if (!text)
		return (TRUE);
	ok = g_ascii_string_to_unsigned(text, 10, HUB_YEAR_LOWEST,
			HUB_YEAR_HIGHEST, &value, NULL);
	if (ok)
		*year = (gint)value;
	g_free(text);
	return (ok);
}

void	hub_edit_write(GKeyFile *file, t_manual *manual, gint year)
{
	const char	*key;
	gchar		*text;

	key = manual->game->key;
	text = hub_manual_text(manual->universe);
	hub_library_set(file, key, HUB_GAME_UNIVERSE, text);
	g_free(text);
	text = hub_manual_text(manual->series);
	hub_library_set(file, key, HUB_GAME_SERIES, text);
	g_free(text);
	if (year)
		g_key_file_set_integer(file, key, HUB_GAME_YEAR, year);
	else
		g_key_file_remove_key(file, key, HUB_GAME_YEAR, NULL);
}

void	hub_edit_save(GtkButton *self, gpointer user_data)
{
	t_hub		*hub;
	t_manual	*manual;
	gint		year;

	(void)self;
	hub = user_data;
	manual = &hub->library.manual;
	if (!hub_edit_year(manual->year, &year))
	{
		gtk_label_set_text(GTK_LABEL(manual->message), HUB_EDIT_BAD_YEAR);
		return ;
	}
	hub_edit_write(hub->library.file, manual, year);
	hub_library_rescan(hub);
	gtk_window_destroy(GTK_WINDOW(manual->window));
}
