/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   manual_cover.c                           :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/28 23:42:53 by TomSwb                                   */
/*   Updated: 2026/11/28 23:42:53 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

void	hub_manual_chosen(GObject *source, GAsyncResult *result,
			gpointer user_data)
{
	t_manual	*manual;
	GFile		*file;
	gchar		*path;

	manual = user_data;
	file = gtk_file_dialog_open_finish(GTK_FILE_DIALOG(source), result, NULL);
	if (!file)
		return ;
	path = g_file_get_path(file);
	if (path && manual->window)
		gtk_editable_set_text(GTK_EDITABLE(manual->cover), path);
	g_free(path);
	g_object_unref(file);
}

void	hub_manual_choose(GtkButton *self, gpointer user_data)
{
	t_manual		*manual;
	GtkFileDialog	*dialog;
	GtkFileFilter	*filter;

	(void)self;
	manual = user_data;
	dialog = gtk_file_dialog_new();
	gtk_file_dialog_set_title(dialog, "Choose a cover");
	filter = gtk_file_filter_new();
	gtk_file_filter_set_name(filter, "Images");
	gtk_file_filter_add_mime_type(filter, "image/*");
	gtk_file_dialog_set_default_filter(dialog, filter);
	g_object_unref(filter);
	gtk_file_dialog_open(dialog, GTK_WINDOW(manual->window), NULL,
		hub_manual_chosen, manual);
	g_object_unref(dialog);
}
