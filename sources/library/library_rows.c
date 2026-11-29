/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   library_rows.c                           :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/23 16:27:16 by TomSwb                                   */
/*   Updated: 2026/11/23 16:27:16 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

void	hub_row_setup(GtkSignalListItemFactory *self, GObject *object,
			gpointer user_data)
{
	GtkWidget	*row;

	(void)self;
	(void)user_data;
	row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
	gtk_box_append(GTK_BOX(row), hub_tile_slot(HUB_THUMB_WIDTH,
			HUB_THUMB_HEIGHT, HUB_THUMB_ICON));
	gtk_box_append(GTK_BOX(row), hub_row_text());
	gtk_box_append(GTK_BOX(row), gtk_label_new(NULL));
	gtk_list_item_set_child(GTK_LIST_ITEM(object), row);
}

void	hub_row_bind(GtkSignalListItemFactory *self, GObject *object,
			gpointer user_data)
{
	GtkListItem	*item;
	t_hub_game	*game;
	GtkWidget	*row;
	GtkWidget	*slot;
	GtkWidget	*text;

	(void)self;
	(void)user_data;
	item = GTK_LIST_ITEM(object);
	game = hub_game_cast(gtk_list_item_get_item(item));
	row = gtk_list_item_get_child(item);
	slot = gtk_widget_get_first_child(row);
	text = gtk_widget_get_next_sibling(slot);
	hub_row_cover(slot, game, user_data);
	gtk_label_set_text(GTK_LABEL(gtk_widget_get_first_child(text)),
		game->name);
	gtk_widget_set_tooltip_text(gtk_widget_get_first_child(text), game->name);
	gtk_label_set_text(GTK_LABEL(gtk_widget_get_last_child(text)),
		game->platform);
	hub_item_state(row, game);
	g_signal_connect(game, HUB_NOTIFY_STATE, G_CALLBACK(hub_item_notify), row);
}

void	hub_item_state(GtkWidget *widget, const t_hub_game *game)
{
	GtkWidget	*label;
	gchar		*text;

	label = gtk_widget_get_last_child(widget);
	gtk_widget_set_opacity(widget, HUB_ROW_DIM);
	gtk_widget_remove_css_class(label, HUB_CSS_ERROR);
	if (game->state == GAME_READY)
		text = g_strdup("");
	else if (game->hidden)
		text = g_strdup(HUB_HIDDEN);
	else if (game->state == GAME_NOT_INSTALLED)
		text = g_strdup(HUB_NOT_INSTALLED);
	else
		text = g_strdup_printf(HUB_PLUG_IN, ft_strrchr(game->drive, '/') + 1);
	if (game->state == GAME_READY || (!game->hidden
			&& game->state == GAME_DRIVE_NOT_CONNECTED))
		gtk_widget_set_opacity(widget, 1.0);
	if (!game->hidden && game->state == GAME_DRIVE_NOT_CONNECTED)
		gtk_widget_add_css_class(label, HUB_CSS_ERROR);
	gtk_label_set_text(GTK_LABEL(label), text);
	g_free(text);
}

void	hub_item_notify(GObject *self, GParamSpec *pspec,
			gpointer user_data)
{
	(void)pspec;
	hub_item_state(user_data, hub_game_cast(self));
}

void	hub_item_unbind(GtkSignalListItemFactory *self, GObject *object,
			gpointer user_data)
{
	GtkListItem	*item;

	(void)self;
	(void)user_data;
	item = GTK_LIST_ITEM(object);
	g_signal_handlers_disconnect_by_data(gtk_list_item_get_item(item),
		gtk_list_item_get_child(item));
}
