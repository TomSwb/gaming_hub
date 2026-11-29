/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   library_build.c                          :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/23 16:54:22 by TomSwb                                   */
/*   Updated: 2026/11/23 16:54:22 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

GtkWidget	*hub_build_library(t_hub *hub)
{
	GListStore	*store;
	GtkWidget	*stack;

	store = g_list_store_new(hub_game_get_type());
	hub->library.games = store;
	hub->library.covers = g_hash_table_new_full(g_str_hash, g_str_equal,
			g_free, hub_cover_free);
	hub->library.thumbs = g_hash_table_new_full(g_str_hash, g_str_equal,
			g_free, hub_cover_free);
	hub_library_load(&hub->library);
	hub_drives_watch(hub);
	hub_library_chain(&hub->library);
	stack = gtk_stack_new();
	hub->library.views = stack;
	gtk_widget_add_css_class(stack, HUB_VIEWS_CSS);
	gtk_stack_add_titled(GTK_STACK(stack), hub_build_list(hub),
		HUB_VIEW_LIST, "List");
	gtk_stack_add_titled(GTK_STACK(stack), hub_build_grid(hub),
		HUB_VIEW_GRID, "Grid");
	hub_view_load(&hub->library);
	g_signal_connect(stack, HUB_NOTIFY_VIEW,
		G_CALLBACK(hub_view_changed), &hub->library);
	return (stack);
}

GtkWidget	*hub_build_list(t_hub *hub)
{
	GtkListItemFactory	*factory;
	GtkListItemFactory	*header;
	GtkWidget			*view;
	GtkWidget			*scroll;

	factory = gtk_signal_list_item_factory_new();
	g_signal_connect(factory, "setup", G_CALLBACK(hub_row_setup), NULL);
	g_signal_connect(factory, "bind", G_CALLBACK(hub_row_bind),
		hub->library.thumbs);
	g_signal_connect(factory, "unbind", G_CALLBACK(hub_item_unbind), NULL);
	view = gtk_list_view_new(GTK_SELECTION_MODEL(hub->library.selection),
			factory);
	hub->library.list = view;
	header = gtk_signal_list_item_factory_new();
	g_signal_connect(header, "setup", G_CALLBACK(hub_header_setup), NULL);
	g_signal_connect(header, "bind", G_CALLBACK(hub_header_bind), NULL);
	gtk_list_view_set_header_factory(GTK_LIST_VIEW(view), header);
	hub->library.headers = header;
	g_signal_connect(view, "activate", G_CALLBACK(hub_library_activate), hub);
	scroll = gtk_scrolled_window_new();
	gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), view);
	gtk_widget_set_vexpand(scroll, TRUE);
	gtk_widget_set_halign(scroll, GTK_ALIGN_CENTER);
	gtk_widget_set_size_request(scroll, HUB_LIST_WIDTH, -1);
	return (scroll);
}

GtkWidget	*hub_build_library_page(t_hub *hub)
{
	GtkWidget	*page;
	GtkWidget	*row;
	GtkWidget	*switcher;
	GtkWidget	*refresh;

	page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
	row = hub_flow_new();
	switcher = gtk_stack_switcher_new();
	refresh = gtk_button_new_with_label("Refresh");
	g_signal_connect(refresh, "clicked", G_CALLBACK(hub_library_refresh), hub);
	gtk_flow_box_append(GTK_FLOW_BOX(row), switcher);
	gtk_box_append(GTK_BOX(page), row);
	gtk_box_append(GTK_BOX(page), hub_build_library(hub));
	gtk_flow_box_append(GTK_FLOW_BOX(row),
		hub_build_game_buttons(hub));
	gtk_flow_box_append(GTK_FLOW_BOX(row), refresh);
	gtk_box_insert_child_after(GTK_BOX(page),
		hub_build_group_row(&hub->library), row);
	gtk_box_insert_child_after(GTK_BOX(page),
		hub_build_library_tools(hub, page), row);
	gtk_stack_switcher_set_stack(GTK_STACK_SWITCHER(switcher),
		GTK_STACK(hub->library.views));
	return (page);
}

void	hub_library_refresh(GtkButton *self, gpointer user_data)
{
	(void)self;
	hub_library_rescan(user_data);
}

void	hub_library_chain(t_library *library)
{
	GtkCustomSorter		*section;
	GtkFilterListModel	*filtered;
	GtkSortListModel	*sorted;

	library->filters = gtk_every_filter_new();
	filtered = gtk_filter_list_model_new(G_LIST_MODEL(library->games),
			GTK_FILTER(library->filters));
	sorted = gtk_sort_list_model_new(G_LIST_MODEL(filtered),
			GTK_SORTER(gtk_custom_sorter_new(hub_sort_order, NULL, NULL)));
	section = gtk_custom_sorter_new(hub_sort_section, NULL, NULL);
	gtk_sort_list_model_set_section_sorter(sorted, GTK_SORTER(section));
	g_object_unref(section);
	library->sorted = sorted;
	library->selection = gtk_single_selection_new(G_LIST_MODEL(sorted));
	gtk_single_selection_set_autoselect(library->selection, FALSE);
	gtk_single_selection_set_can_unselect(library->selection, TRUE);
}
