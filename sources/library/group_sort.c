/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   group_sort.c                             :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 17:08:28 by TomSwb                                   */
/*   Updated: 2026/11/29 17:08:28 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

gint	hub_sort_order(gconstpointer a, gconstpointer b, gpointer user_data)
{
	(void)user_data;
	return (g_strcmp0(((const t_hub_game *)a)->order,
			((const t_hub_game *)b)->order));
}

gint	hub_sort_section(gconstpointer a, gconstpointer b, gpointer user_data)
{
	(void)user_data;
	return (g_strcmp0(((const t_hub_game *)a)->section,
			((const t_hub_game *)b)->section));
}

void	hub_header_setup(GtkSignalListItemFactory *self, GObject *object,
				gpointer user_data)
{
	GtkWidget	*label;

	(void)self;
	(void)user_data;
	label = gtk_label_new(NULL);
	gtk_widget_set_halign(label, GTK_ALIGN_START);
	gtk_widget_add_css_class(label, HUB_HEADER_CSS);
	gtk_widget_set_margin_top(label, HUB_DIALOG_MARGIN);
	gtk_list_header_set_child(GTK_LIST_HEADER(object), label);
}

void	hub_header_bind(GtkSignalListItemFactory *self, GObject *object,
				gpointer user_data)
{
	GtkListHeader	*header;
	t_hub_game		*game;

	(void)self;
	(void)user_data;
	header = GTK_LIST_HEADER(object);
	game = hub_game_cast(gtk_list_header_get_item(header));
	if (game->group)
		gtk_label_set_text(GTK_LABEL(gtk_list_header_get_child(header)),
			game->group);
}

void	hub_game_group_by(t_library *library, t_hub_game *game,
			GHashTable *counts)
{
	guint			mode;
	GtkStringList	*sources;

	mode = gtk_drop_down_get_selected(GTK_DROP_DOWN(library->group));
	sources = GTK_STRING_LIST(gtk_drop_down_get_model(
				GTK_DROP_DOWN(library->source)));
	if (mode == GROUP_UNIVERSE)
		hub_game_group(game, counts);
	else if (mode == GROUP_PLATFORM)
		hub_game_keys(game, g_strdup(game->platform),
			g_utf8_casefold(game->platform, -1), FALSE);
	else if (mode == GROUP_SOURCE)
		hub_game_keys(game, g_strdup(gtk_string_list_get_string(
					sources, game->source + 1)), g_strdup_printf("%d",
				game->source), FALSE);
	else
		hub_game_keys(game, NULL, g_strdup(""), FALSE);
}
