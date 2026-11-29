/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   show.c                                   :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/17 20:55:23 by TomSwb                                   */
/*   Updated: 2026/11/17 20:55:23 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

void	hub_show_time(GtkWidget *label, gint seconds)
{
	gint	hours;
	gint	minutes;
	gchar	*text;

	hours = seconds / 3600;
	minutes = (seconds % 3600) / 60;
	seconds = seconds % 60;
	text = g_strdup_printf("%d:%02d:%02d", hours, minutes, seconds);
	gtk_label_set_text(GTK_LABEL(label), text);
	g_free(text);
}

void	hub_show_timer_page(t_hub *hub)
{
	gboolean	planning;
	gboolean	playing;
	gboolean	transit;
	gboolean	break_state;

	planning = hub->timer.state == TIMER_PLANNING
		|| hub->timer.state == TIMER_ENDED;
	playing = hub->timer.state == TIMER_PLAYING
		|| hub->timer.state == TIMER_PAUSED;
	transit = hub->timer.state == TIMER_TRANSIT;
	break_state = hub->timer.state == TIMER_BREAK;
	if (planning || transit)
		gtk_stack_set_visible_child_name(GTK_STACK(hub->stack), "library");
	else if (playing)
		gtk_stack_set_visible_child_name(GTK_STACK(hub->stack), "session");
	else if (break_state)
		gtk_stack_set_visible_child_name(GTK_STACK(hub->stack), "break");
	gtk_widget_set_visible(hub->timer.transit_bar, transit);
}

void	hub_show_eye(GtkWidget *label, gint seconds)
{
	gchar	*text;

	text = g_strdup_printf("Look at something 6m away for %d seconds", seconds);
	gtk_label_set_text(GTK_LABEL(label), text);
	g_free(text);
}

GtkWidget	*hub_build_eye(t_hub *hub)
{
	GtkWidget	*row;
	GtkWidget	*image;

	row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
	image = gtk_image_new_from_icon_name(HUB_ICON_EYE);
	gtk_image_set_pixel_size(GTK_IMAGE(image), HUB_EYE_SIZE);
	gtk_box_append(GTK_BOX(row), image);
	gtk_box_append(GTK_BOX(row), hub->timer.eye);
	gtk_widget_set_halign(row, GTK_ALIGN_CENTER);
	g_object_bind_property(hub->timer.eye, "visible", row, "visible",
		G_BINDING_SYNC_CREATE);
	return (row);
}
