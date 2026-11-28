/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   covers.c                                 :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/28 21:51:14 by TomSwb                                   */
/*   Updated: 2026/11/28 21:51:14 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

GdkTexture	*hub_cover_load(const gchar *path)
{
	GdkPixbuf		*pixbuf;
	GdkTexture		*texture;
	GBytes			*bytes;
	GError			*error;
	GdkMemoryFormat	format;

	error = NULL;
	pixbuf = gdk_pixbuf_new_from_file_at_scale(path, HUB_TILE_WIDTH,
			HUB_TILE_HEIGHT, TRUE, &error);
	if (!pixbuf)
	{
		g_printerr("%s: %s\n", path, error->message);
		g_error_free(error);
		return (NULL);
	}
	format = GDK_MEMORY_R8G8B8;
	if (gdk_pixbuf_get_has_alpha(pixbuf))
		format = GDK_MEMORY_R8G8B8A8;
	bytes = gdk_pixbuf_read_pixel_bytes(pixbuf);
	texture = gdk_memory_texture_new(gdk_pixbuf_get_width(pixbuf),
			gdk_pixbuf_get_height(pixbuf), format, bytes,
			gdk_pixbuf_get_rowstride(pixbuf));
	g_bytes_unref(bytes);
	g_object_unref(pixbuf);
	return (texture);
}

void	hub_cover_free(gpointer texture)
{
	if (texture)
		g_object_unref(texture);
}

GdkTexture	*hub_cover_get(GHashTable *covers, const gchar *path)
{
	gpointer	texture;

	if (g_hash_table_lookup_extended(covers, path, NULL, &texture))
		return (texture);
	texture = hub_cover_load(path);
	g_hash_table_insert(covers, g_strdup(path), texture);
	return (texture);
}
