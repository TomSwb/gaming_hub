/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   edit_fields.c                            :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 14:23:36 by TomSwb                                   */
/*   Updated: 2026/11/29 14:23:36 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

void	hub_edit_tags(GtkWidget *grid, t_manual *manual, gint row)
{
	GtkWidget	*label;
	GtkWidget	*box;

	label = gtk_label_new("Tags");
	gtk_widget_set_halign(label, GTK_ALIGN_END);
	box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
	manual->crossover = gtk_check_button_new_with_label(HUB_TAG_CROSSOVER);
	manual->local = gtk_check_button_new_with_label(HUB_TAG_LOCAL);
	gtk_box_append(GTK_BOX(box), manual->crossover);
	gtk_box_append(GTK_BOX(box), manual->local);
	gtk_grid_attach(GTK_GRID(grid), label, 0, row, 1, 1);
	gtk_grid_attach(GTK_GRID(grid), box, 1, row, 1, 1);
}

GtkWidget	*hub_edit_buttons(t_hub *hub)
{
	GtkWidget	*row;
	GtkWidget	*cancel;
	GtkWidget	*save;

	row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
	gtk_widget_set_halign(row, GTK_ALIGN_END);
	cancel = gtk_button_new_with_label("Cancel");
	save = gtk_button_new_with_label(HUB_EDIT_SAVE);
	hub->library.manual.confirm = save;
	gtk_widget_add_css_class(save, "suggested-action");
	g_signal_connect(cancel, "clicked",
		G_CALLBACK(hub_manual_close), &hub->library.manual);
	g_signal_connect(save, "clicked", G_CALLBACK(hub_edit_save), hub);
	if (hub->library.manual.game->source == GAME_MANUAL)
		gtk_box_append(GTK_BOX(row), hub_edit_remove_button(hub));
	gtk_box_append(GTK_BOX(row), cancel);
	gtk_box_append(GTK_BOX(row), save);
	return (row);
}

gboolean	hub_game_has_tag(const t_hub_game *game, const gchar *tag)
{
	if (game->tags == NULL)
		return (FALSE);
	return (g_strv_contains((const gchar * const *)game->tags, tag));
}

void	hub_edit_fill(t_manual *manual)
{
	t_hub_game	*game;
	gchar		*year;

	game = manual->game;
	gtk_editable_set_text(GTK_EDITABLE(manual->name), game->name);
	if (game->universe)
		gtk_editable_set_text(GTK_EDITABLE(manual->universe), game->universe);
	if (game->series)
		gtk_editable_set_text(GTK_EDITABLE(manual->series), game->series);
	if (game->year > 0)
	{
		year = g_strdup_printf("%d", game->year);
		gtk_editable_set_text(GTK_EDITABLE(manual->year), year);
		g_free(year);
	}
	gtk_check_button_set_active(GTK_CHECK_BUTTON(manual->crossover),
		hub_game_has_tag(game, HUB_TAG_CROSSOVER));
	gtk_check_button_set_active(GTK_CHECK_BUTTON(manual->local),
		hub_game_has_tag(game, HUB_TAG_LOCAL));
}
