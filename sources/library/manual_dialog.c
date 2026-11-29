/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   manual_dialog.c                          :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/28 23:03:06 by TomSwb                                   */
/*   Updated: 2026/11/28 23:03:06 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

GtkWidget	*hub_manual_entry(GtkWidget *grid, const gchar *text,
				const gchar *hint, gint row)
{
	GtkWidget	*label;
	GtkWidget	*entry;

	label = gtk_label_new(text);
	gtk_widget_set_halign(label, GTK_ALIGN_END);
	entry = gtk_entry_new();
	gtk_entry_set_placeholder_text(GTK_ENTRY(entry), hint);
	gtk_widget_set_hexpand(entry, TRUE);
	gtk_entry_set_activates_default(GTK_ENTRY(entry), TRUE);
	gtk_grid_attach(GTK_GRID(grid), label, 0, row, 1, 1);
	gtk_grid_attach(GTK_GRID(grid), entry, 1, row, 1, 1);
	return (entry);
}

void	hub_manual_close(GtkButton *self, gpointer user_data)
{
	t_manual	*manual;

	(void)self;
	manual = user_data;
	gtk_window_destroy(GTK_WINDOW(manual->window));
}

GtkWidget	*hub_manual_buttons(t_hub *hub)
{
	GtkWidget	*row;
	GtkWidget	*cancel;
	GtkWidget	*add;

	row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
	gtk_widget_set_halign(row, GTK_ALIGN_END);
	cancel = gtk_button_new_with_label("Cancel");
	add = gtk_button_new_with_label("Add");
	hub->library.manual.confirm = add;
	gtk_widget_add_css_class(add, "suggested-action");
	g_signal_connect(cancel, "clicked",
		G_CALLBACK(hub_manual_close), &hub->library.manual);
	g_signal_connect(add, "clicked", G_CALLBACK(hub_manual_add), hub);
	gtk_box_append(GTK_BOX(row), cancel);
	gtk_box_append(GTK_BOX(row), add);
	return (row);
}

GtkWidget	*hub_manual_build(t_hub *hub)
{
	GtkWidget	*box;
	GtkWidget	*grid;
	GtkWidget	*choose;
	t_manual	*manual;

	manual = &hub->library.manual;
	box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
	grid = gtk_grid_new();
	gtk_grid_set_row_spacing(GTK_GRID(grid), 6);
	gtk_grid_set_column_spacing(GTK_GRID(grid), 6);
	manual->name = hub_manual_entry(grid, "Name", HUB_HINT_NAME, 0);
	manual->command = hub_manual_entry(grid, "Command", HUB_HINT_COMMAND, 1);
	manual->platform = hub_manual_entry(grid, "Platform",
			HUB_HINT_PLATFORM, 2);
	manual->cover = hub_manual_entry(grid, "Cover", HUB_HINT_COVER, 3);
	manual->message = gtk_label_new(NULL);
	choose = gtk_button_new_with_label("Choose…");
	g_signal_connect(choose, "clicked", G_CALLBACK(hub_manual_choose), manual);
	gtk_grid_attach(GTK_GRID(grid), choose, 2, 3, 1, 1);
	gtk_box_append(GTK_BOX(box), grid);
	gtk_box_append(GTK_BOX(box), manual->message);
	gtk_box_append(GTK_BOX(box), hub_manual_buttons(hub));
	return (box);
}

void	hub_manual_open(GtkButton *self, gpointer user_data)
{
	t_hub		*hub;

	hub = user_data;
	hub_dialog_new(self, &hub->library.manual, HUB_MANUAL_TITLE,
		hub_manual_build(hub));
}
