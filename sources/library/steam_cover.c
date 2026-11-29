/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   steam_cover.c                            :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/28 21:22:47 by TomSwb                                   */
/*   Updated: 2026/11/28 21:22:47 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

gchar	*hub_steam_cover_find(const gchar *dir, const gchar *name)
{
	GDir		*folder;
	const gchar	*entry;
	gchar		*path;

	path = g_build_filename(dir, name, NULL);
	if (g_file_test(path, G_FILE_TEST_IS_REGULAR))
		return (path);
	g_free(path);
	folder = g_dir_open(dir, 0, NULL);
	if (!folder)
		return (NULL);
	path = NULL;
	entry = g_dir_read_name(folder);
	while (entry && !path)
	{
		path = g_build_filename(dir, entry, name, NULL);
		if (!g_file_test(path, G_FILE_TEST_IS_REGULAR))
			g_clear_pointer(&path, g_free);
		entry = g_dir_read_name(folder);
	}
	g_dir_close(folder);
	return (path);
}

gchar	*hub_steam_cover(const gchar *id)
{
	gchar	*dir;
	gchar	*cover;

	dir = g_build_filename(g_get_home_dir(), HUB_STEAM_COVERS, id, NULL);
	cover = hub_steam_cover_find(dir, HUB_STEAM_COVER_TALL);
	if (!cover)
		cover = hub_steam_cover_find(dir, HUB_STEAM_COVER_SMALL);
	g_free(dir);
	return (cover);
}

gchar	*hub_steam_wide(const gchar *id)
{
	gchar	*dir;
	gchar	*wide;

	dir = g_build_filename(g_get_home_dir(), HUB_STEAM_COVERS, id, NULL);
	wide = hub_steam_cover_find(dir, HUB_STEAM_WIDE);
	if (!wide)
		wide = hub_steam_cover_find(dir, HUB_STEAM_WIDE_NEW);
	g_free(dir);
	return (wide);
}
