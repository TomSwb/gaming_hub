/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   edit_dialog.c                            :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 14:06:14 by TomSwb                                   */
/*   Updated: 2026/11/29 14:06:14 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

GtkWidget	*hub_build_game_buttons(t_hub *hub)
{
	GtkWidget	*box;
	GtkWidget	*add;
	GtkWidget	*edit;

	box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
	add = gtk_button_new_with_label(HUB_MANUAL_BUTTON);
	g_signal_connect(add, "clicked", G_CALLBACK(hub_manual_open), hub);
	edit = gtk_button_new_with_label(HUB_EDIT_BUTTON);
	hub->library.edit = edit;
	g_signal_connect(edit, "clicked", G_CALLBACK(hub_edit_open), hub);
	g_signal_connect_swapped(hub->library.selection, "notify::selected-item",
		G_CALLBACK(hub_edit_update), &hub->library);
	hub_edit_update(&hub->library);
	gtk_box_append(GTK_BOX(box), add);
	gtk_box_append(GTK_BOX(box), edit);
	return (box);
}

void	hub_edit_update(t_library *library)
{
	gtk_widget_set_sensitive(library->edit,
		gtk_single_selection_get_selected_item(library->selection) != NULL);
}

GtkWidget	*hub_dialog_new(GtkButton *self, t_manual *manual,
				const gchar *title, GtkWidget *box)
{
	GtkWidget	*window;

	window = gtk_window_new();
	manual->window = window;
	g_object_add_weak_pointer(G_OBJECT(window), (gpointer *)&manual->window);
	gtk_window_set_title(GTK_WINDOW(window), title);
	gtk_window_set_modal(GTK_WINDOW(window), TRUE);
	gtk_window_set_transient_for(GTK_WINDOW(window),
		GTK_WINDOW(gtk_widget_get_root(GTK_WIDGET(self))));
	gtk_window_set_destroy_with_parent(GTK_WINDOW(window), TRUE);
	gtk_window_set_default_size(GTK_WINDOW(window), HUB_DIALOG_WIDTH, -1);
	gtk_widget_set_margin_top(box, HUB_DIALOG_MARGIN);
	gtk_widget_set_margin_bottom(box, HUB_DIALOG_MARGIN);
	gtk_widget_set_margin_start(box, HUB_DIALOG_MARGIN);
	gtk_widget_set_margin_end(box, HUB_DIALOG_MARGIN);
	gtk_window_set_child(GTK_WINDOW(window), box);
	gtk_window_set_default_widget(GTK_WINDOW(window), manual->confirm);
	gtk_widget_add_css_class(manual->message, HUB_CSS_ERROR);
	gtk_window_present(GTK_WINDOW(window));
	return (window);
}

void	hub_edit_open(GtkButton *self, gpointer user_data)
{
	t_hub		*hub;
	t_hub_game	*game;
	GtkWidget	*window;

	hub = user_data;
	game = gtk_single_selection_get_selected_item(hub->library.selection);
	if (!game)
		return ;
	hub_manual_init(hub);
	hub->library.manual.game = game;
	window = hub_dialog_new(self, &hub->library.manual, HUB_EDIT_TITLE,
			hub_edit_build(hub));
	g_signal_connect_swapped(window, "destroy", G_CALLBACK(g_object_unref),
		g_object_ref(game));
}

GtkWidget	*hub_edit_build(t_hub *hub)
{
	GtkWidget	*box;
	GtkWidget	*grid;
	t_manual	*manual;

	manual = &hub->library.manual;
	box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
	grid = gtk_grid_new();
	gtk_grid_set_row_spacing(GTK_GRID(grid), 6);
	gtk_grid_set_column_spacing(GTK_GRID(grid), 6);
	manual->name = hub_manual_entry(grid, "Name", HUB_HINT_NAME, 0);
	manual->universe = hub_manual_entry(grid, "Universe",
			HUB_HINT_UNIVERSE, 1);
	manual->series = hub_manual_entry(grid, "Series", HUB_HINT_SERIES, 2);
	hub_edit_pick(hub, grid, G_STRUCT_OFFSET(t_hub_game, universe), 1);
	hub_edit_pick(hub, grid, G_STRUCT_OFFSET(t_hub_game, series), 2);
	manual->year = hub_manual_entry(grid, "Year", HUB_HINT_YEAR, 3);
	hub_edit_tags(grid, manual, 4);
	if (manual->game->source == GAME_MANUAL)
		hub_edit_manual(grid, manual);
	manual->message = gtk_label_new(NULL);
	gtk_box_append(GTK_BOX(box), grid);
	gtk_box_append(GTK_BOX(box), manual->message);
	gtk_box_append(GTK_BOX(box), hub_edit_buttons(hub));
	hub_edit_fill(manual);
	return (box);
}
