/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   paths.c                                  :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/24 13:12:20 by TomSwb                                   */
/*   Updated: 2026/11/24 13:12:20 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

void	hub_path_expand(gchar **path)
{
	gchar	*full;

	if (!path || !*path || !g_str_has_prefix(*path, HUB_HOME_PREFIX))
		return ;
	full = g_build_filename(g_get_home_dir(), *path + HUB_HOME_PREFIX_L, NULL);
	g_free(*path);
	*path = full;
}

gchar	*hub_platform_cover(const gchar *pattern, const gchar *id)
{
	gchar	**parts;
	gchar	*cover;

	if (!pattern || !id)
		return (NULL);
	parts = g_strsplit(pattern, HUB_ID_MARK, -1);
	cover = g_strjoinv(id, parts);
	g_strfreev(parts);
	if (!g_file_test(cover, G_FILE_TEST_IS_REGULAR))
		g_clear_pointer(&cover, g_free);
	return (cover);
}
