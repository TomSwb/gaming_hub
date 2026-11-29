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

gboolean	hub_program_exists(const gchar *command)
{
	gchar		**words;
	gchar		*program;
	gboolean	found;

	if (!g_shell_parse_argv(command, NULL, &words, NULL))
		return (FALSE);
	program = g_find_program_in_path(words[0]);
	found = (program != NULL);
	g_free(program);
	g_strfreev(words);
	return (found);
}

void	hub_platform_patterns(GKeyFile *platform, t_platform *plat)
{
	plat->cover = g_key_file_get_string(platform, plat->name,
			HUB_PLAT_COVER, NULL);
	plat->wide = g_key_file_get_string(platform, plat->name,
			HUB_PLAT_WIDE, NULL);
	hub_path_expand(&plat->cover);
	hub_path_expand(&plat->wide);
}
