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
	const gchar	*key;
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
	hub_edit_tags_save(file, manual);
	hub_edit_name(file, manual);
	if (manual->game->source == GAME_MANUAL)
		hub_edit_manual_save(file, manual);
}

void	hub_edit_save(GtkButton *self, gpointer user_data)
{
	t_hub		*hub;
	t_manual	*manual;
	gint		year;
	const gchar	*problem;

	(void)self;
	hub = user_data;
	manual = &hub->library.manual;
	problem = hub_edit_check(manual, &year);
	if (problem)
	{
		gtk_label_set_text(GTK_LABEL(manual->message), problem);
		return ;
	}
	hub_edit_write(hub->library.file, manual, year);
	hub_library_rescan(hub);
	gtk_window_destroy(GTK_WINDOW(manual->window));
}

void	hub_edit_name(GKeyFile *file, t_manual *manual)
{
	const t_hub_game	*game;
	gchar				*name;
	gchar				*scanned;

	game = manual->game;
	name = hub_manual_text(manual->name);
	if (game->source == GAME_MANUAL)
	{
		if (name)
			hub_library_set(file, game->key, HUB_GAME_NAME, name);
		g_free(name);
		return ;
	}
	scanned = g_key_file_get_string(file, game->key, HUB_GAME_NAME, NULL);
	if (g_strcmp0(name, scanned) == 0)
		g_clear_pointer(&name, g_free);
	hub_library_set(file, game->key, HUB_GAME_TITLE, name);
	g_free(scanned);
	g_free(name);
}

void	hub_edit_tags_save(GKeyFile *file, t_manual *manual)
{
	const gchar	*tags[2];
	gsize		n;

	n = 0;
	if (gtk_check_button_get_active(GTK_CHECK_BUTTON(manual->crossover)))
	{
		tags[n] = HUB_TAG_CROSSOVER;
		n++;
	}
	if (gtk_check_button_get_active(GTK_CHECK_BUTTON(manual->local)))
	{
		tags[n] = HUB_TAG_LOCAL;
		n++;
	}
	if (n == 0)
		g_key_file_remove_key(file, manual->game->key, HUB_GAME_TAGS, NULL);
	else
		g_key_file_set_string_list(file, manual->game->key, HUB_GAME_TAGS,
			tags, n);
}
