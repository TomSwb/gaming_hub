/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   library_reset.c                          :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 09:57:43 by TomSwb                                   */
/*   Updated: 2026/11/29 09:57:43 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

void	hub_filters_reset(t_library *library)
{
	gtk_drop_down_set_selected(GTK_DROP_DOWN(library->platform), 0);
	gtk_drop_down_set_selected(GTK_DROP_DOWN(library->source), 0);
	gtk_drop_down_set_selected(GTK_DROP_DOWN(library->state), 0);
	gtk_editable_set_text(GTK_EDITABLE(library->search), "");
	gtk_check_button_set_active(GTK_CHECK_BUTTON(library->hidden), FALSE);
	gtk_drop_down_set_selected(GTK_DROP_DOWN(library->universe), 0);
	gtk_drop_down_set_selected(GTK_DROP_DOWN(library->tag), 0);
}

GtkWidget	*hub_build_reset(t_library *library)
{
	GtkWidget	*reset;

	reset = gtk_button_new_with_label(HUB_RESET_LABEL);
	g_signal_connect_swapped(reset, "clicked",
		G_CALLBACK(hub_filters_reset), library);
	return (reset);
}
