/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   edit_choices.c                           :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 14:47:24 by TomSwb                                   */
/*   Updated: 2026/11/29 14:47:24 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

void	hub_edit_pick(t_hub *hub, GtkWidget *grid, glong offset, gint row)
{
	GPtrArray	*names;
	GtkWidget	*pick;

	names = hub_names_list(G_LIST_MODEL(hub->library.games), offset);
	g_ptr_array_insert(names, 0, (gpointer)HUB_EDIT_PICK);
	pick = gtk_drop_down_new_from_strings((const char *const *)names->pdata);
	g_ptr_array_unref(names);
	g_signal_connect(pick, HUB_NOTIFY_CHOICE, G_CALLBACK(hub_edit_picked),
		gtk_grid_get_child_at(GTK_GRID(grid), 1, row));
	gtk_grid_attach(GTK_GRID(grid), pick, 2, row, 1, 1);
}

void	hub_edit_picked(GObject *self, GParamSpec *pspec, gpointer user_data)
{
	GtkDropDown	*choice;
	guint		pos;

	(void)pspec;
	choice = GTK_DROP_DOWN(self);
	pos = gtk_drop_down_get_selected(choice);
	if (pos == 0 || pos == GTK_INVALID_LIST_POSITION)
		return ;
	gtk_editable_set_text(GTK_EDITABLE(user_data),
		gtk_string_object_get_string(gtk_drop_down_get_selected_item(choice)));
	gtk_drop_down_set_selected(choice, 0);
}
