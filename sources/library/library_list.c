/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   library_list.c                           :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 19:17:48 by TomSwb                                   */
/*   Updated: 2026/11/29 19:17:48 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

GtkWidget	*hub_row_text(void)
{
	GtkWidget	*text;
	GtkWidget	*name;
	GtkWidget	*platform;

	text = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
	gtk_widget_set_hexpand(text, TRUE);
	gtk_widget_set_valign(text, GTK_ALIGN_CENTER);
	name = gtk_label_new(NULL);
	gtk_label_set_xalign(GTK_LABEL(name), 0);
	gtk_label_set_ellipsize(GTK_LABEL(name), PANGO_ELLIPSIZE_END);
	platform = gtk_label_new(NULL);
	gtk_label_set_xalign(GTK_LABEL(platform), 0);
	gtk_widget_add_css_class(platform, HUB_DIM_CSS);
	gtk_box_append(GTK_BOX(text), name);
	gtk_box_append(GTK_BOX(text), platform);
	return (text);
}
