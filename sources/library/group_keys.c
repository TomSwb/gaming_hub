/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   group_keys.c                             :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 16:42:54 by TomSwb                                   */
/*   Updated: 2026/11/29 16:42:54 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

void	hub_groups_update(t_library *library)
{
	GHashTable	*counts;
	guint		n;
	guint		i;
	t_hub_game	*game;

	counts = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, NULL);
	hub_groups_pass(G_LIST_MODEL(library->games), counts, TRUE);
	hub_groups_pass(G_LIST_MODEL(library->games), counts, FALSE);
	n = g_list_model_get_n_items(G_LIST_MODEL(library->games));
	i = 0;
	while (i < n)
	{
		game = hub_game_cast(g_list_model_get_item(
					G_LIST_MODEL(library->games), i));
		hub_game_group_by(library, game, counts);
		g_object_unref(game);
		i++;
	}
	g_hash_table_destroy(counts);
	gtk_sorter_changed(gtk_sort_list_model_get_sorter(library->sorted),
		GTK_SORTER_CHANGE_DIFFERENT);
	gtk_sorter_changed(gtk_sort_list_model_get_section_sorter(
			library->sorted), GTK_SORTER_CHANGE_DIFFERENT);
}

void	hub_game_keys(t_hub_game *game, gchar *group, gchar *section,
			gboolean dated)
{
	gchar	*fold;
	gchar	*name;
	gint	year;

	g_free(game->group);
	game->group = group;
	g_free(game->section);
	game->section = section;
	year = 0;
	if (dated && game->year > 0)
		year = game->year;
	else if (dated)
		year = HUB_YEAR_UNKNOWN;
	fold = g_utf8_casefold(game->name, -1);
	name = g_utf8_collate_key(fold, -1);
	g_free(game->order);
	game->order = g_strdup_printf(HUB_ORDER_FORMAT, section, year, name);
	g_free(fold);
	g_free(name);
}

gchar	*hub_group_section(const gchar *universe, const gchar *series)
{
	gchar	*fold_u;
	gchar	*fold_s;
	gchar	*section;

	fold_u = g_utf8_casefold(universe, -1);
	fold_s = NULL;
	if (series)
		fold_s = g_utf8_casefold(series, -1);
	if (series)
		section = g_strjoin(HUB_GROUP_SEP, HUB_SECTION_FIRST, fold_u,
				HUB_SECTION_FIRST, fold_s, NULL);
	else
		section = g_strjoin(HUB_GROUP_SEP, HUB_SECTION_FIRST, fold_u,
				HUB_SECTION_LAST, NULL);
	g_free(fold_u);
	g_free(fold_s);
	return (section);
}

gchar	*hub_game_header(const t_hub_game *game, GHashTable *counts,
			gboolean real)
{
	gint		reals;
	gint		others;

	reals = hub_group_get(counts, hub_group_key(HUB_COUNT_REALS,
				game->universe, NULL));
	others = hub_group_get(counts, hub_group_key(HUB_COUNT_OTHERS,
				game->universe, NULL));
	if (real && (reals > 1 || others > 0)
		&& g_strcmp0(game->universe, game->series) != 0)
		return (g_strdup_printf(HUB_GROUP_SERIES, game->universe,
				game->series));
	if (!real && reals > 0)
		return (g_strdup_printf(HUB_GROUP_OTHER, game->universe));
	return (g_strdup(game->universe));
}

void	hub_game_group(t_hub_game *game, GHashTable *counts)
{
	gboolean	real;
	const gchar	*series;

	if (game->universe == NULL)
	{
		hub_game_keys(game, g_strdup(HUB_STANDALONE),
			g_strdup(HUB_SECTION_LAST), FALSE);
		return ;
	}
	real = game->series && hub_group_get(counts,
			hub_group_key(HUB_COUNT_REAL, game->universe, game->series)) > 0;
	series = NULL;
	if (real)
		series = game->series;
	hub_game_keys(game, hub_game_header(game, counts, real),
		hub_group_section(game->universe, series), real);
}
