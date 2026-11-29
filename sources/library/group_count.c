/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   group_count.c                            :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 16:35:27 by TomSwb                                   */
/*   Updated: 2026/11/29 16:35:27 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

gchar	*hub_group_key(const gchar *kind, const gchar *universe,
			const gchar *series)
{
	return (g_strjoin(HUB_GROUP_SEP, kind, universe, series, NULL));
}

void	hub_group_add(GHashTable *counts, gchar *key)
{
	gint	count;

	count = GPOINTER_TO_INT(g_hash_table_lookup(counts, key));
	g_hash_table_insert(counts, key, GINT_TO_POINTER(count + 1));
}

gint	hub_group_get(GHashTable *counts, gchar *key)
{
	gint	count;

	count = GPOINTER_TO_INT(g_hash_table_lookup(counts, key));
	g_free(key);
	return (count);
}

void	hub_group_kind(GHashTable *counts, const t_hub_game *game)
{
	if (game->series && hub_group_get(counts, hub_group_key(HUB_COUNT_SERIES,
				game->universe, game->series)) >= HUB_SERIES_MIN)
	{
		if (hub_group_get(counts, hub_group_key(HUB_COUNT_REAL,
					game->universe, game->series)) == 0)
			hub_group_add(counts, hub_group_key(HUB_COUNT_REALS,
					game->universe, NULL));
		hub_group_add(counts, hub_group_key(HUB_COUNT_REAL,
				game->universe, game->series));
	}
	else
		hub_group_add(counts, hub_group_key(HUB_COUNT_OTHERS,
				game->universe, NULL));
}

void	hub_groups_pass(GListModel *games, GHashTable *counts, gboolean first)
{
	guint		n;
	guint		i;
	t_hub_game	*game;

	n = g_list_model_get_n_items(games);
	i = 0;
	while (i < n)
	{
		game = hub_game_cast(g_list_model_get_item(games, i));
		if (first && game->universe && game->series)
			hub_group_add(counts, hub_group_key(HUB_COUNT_SERIES,
					game->universe, game->series));
		else if (!first && game->universe)
			hub_group_kind(counts, game);
		g_object_unref(game);
		i++;
	}
}
