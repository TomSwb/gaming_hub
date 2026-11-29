/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   group_row.c                              :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 17:40:42 by TomSwb                                   */
/*   Updated: 2026/11/29 17:40:42 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

GtkWidget	*hub_build_group_row(t_library *library)
{
	GtkWidget	*row;
	gchar		**names;
	GtkWidget	*group;
	GtkWidget	*pair;

	row = hub_flow_new();
	pair = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
	names = g_strsplit(HUB_GROUP_CHOICES, ";", -1);
	group = gtk_drop_down_new_from_strings((const gchar * const *)names);
	g_strfreev(names);
	library->group = group;
	g_signal_connect_swapped(group, HUB_NOTIFY_CHOICE,
		G_CALLBACK(hub_group_changed), library);
	gtk_box_append(GTK_BOX(pair), gtk_label_new(HUB_GROUP_LABEL));
	gtk_box_append(GTK_BOX(pair), group);
	gtk_flow_box_append(GTK_FLOW_BOX(row), pair);
	gtk_flow_box_append(GTK_FLOW_BOX(row), hub_build_choice(library,
			HUB_UNIVERSE_ALL, hub_universe_match, &library->universe));
	gtk_flow_box_append(GTK_FLOW_BOX(row), hub_build_choice(library,
			HUB_TAG_CHOICES, hub_tag_match, &library->tag));
	return (row);
}

void	hub_group_changed(t_library *library)
{
	if (gtk_drop_down_get_selected(GTK_DROP_DOWN(library->group)) == GROUP_NONE)
		gtk_list_view_set_header_factory(GTK_LIST_VIEW(library->list), NULL);
	else
		gtk_list_view_set_header_factory(GTK_LIST_VIEW(library->list),
			library->headers);
	hub_groups_update(library);
	hub_settings_save(library);
	hub_view_focus(library, GTK_LIST_SCROLL_NONE);
}

gboolean	hub_tag_match(gpointer item, gpointer user_data)
{
	GtkDropDown		*choice;
	GtkStringObject	*picked;

	choice = GTK_DROP_DOWN(user_data);
	picked = gtk_drop_down_get_selected_item(choice);
	if (picked == NULL || gtk_drop_down_get_selected(choice) == 0)
		return (TRUE);
	return (hub_game_has_tag(hub_game_cast(item),
			gtk_string_object_get_string(picked)));
}
