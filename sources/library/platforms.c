/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   platforms.c                              :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/24 12:02:22 by TomSwb                                   */
/*   Updated: 2026/11/24 12:02:22 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

void	hub_platforms_scan(GKeyFile *file)
{
	gchar		*path;
	GKeyFile	*key_file;
	gchar		**groups;
	gsize		i;

	i = 0;
	path = g_build_filename(g_get_user_config_dir(),
			HUB_CONFIG_DIR, HUB_PLATFORMS_FILE, NULL);
	key_file = g_key_file_new();
	if (hub_key_file_error(key_file, path))
	{
		groups = g_key_file_get_groups(key_file, NULL);
		while (groups[i])
		{
			hub_platform_read(file, key_file, groups[i]);
			i++;
		}
		g_strfreev(groups);
	}
	g_free(path);
	g_key_file_free(key_file);
}

void	hub_platform_read(GKeyFile *file, GKeyFile *platform,
			const gchar *group)
{
	t_platform	plat;

	plat.name = group;
	plat.folder = g_key_file_get_string(platform, plat.name,
			HUB_PLAT_FOLDER, NULL);
	plat.command = g_key_file_get_string(platform, plat.name,
			HUB_PLAT_COMMAND, NULL);
	hub_platform_patterns(platform, &plat);
	plat.extensions = g_key_file_get_string_list(platform, plat.name,
			HUB_PLAT_EXTS, NULL, NULL);
	if (!plat.folder || !plat.extensions || !plat.command)
		g_printerr("%s: [%s] needs %s=, %s= and %s=\n", HUB_PLATFORMS_FILE,
			plat.name, HUB_PLAT_FOLDER, HUB_PLAT_EXTS, HUB_PLAT_COMMAND);
	else
	{
		hub_path_expand(&plat.folder);
		hub_platform_folder(file, &plat);
	}
	g_free(plat.folder);
	g_free(plat.command);
	g_free(plat.cover);
	g_free(plat.wide);
	g_strfreev(plat.extensions);
}

gboolean	hub_platform_ext_ok(const gchar *name, gchar **extensions)
{
	const gchar	*dot;
	gsize		i;

	dot = ft_strrchr(name, '.');
	if (!dot || dot == name)
		return (FALSE);
	dot++;
	i = 0;
	while (extensions[i])
	{
		if (g_ascii_strcasecmp(dot, extensions[i]) == 0)
			return (TRUE);
		i++;
	}
	return (FALSE);
}

void	hub_platform_folder(GKeyFile *file, const t_platform *plat)
{
	GDir		*dir;
	const gchar	*name;

	if (!hub_state_present(plat->folder))
		return ;
	dir = g_dir_open(plat->folder, 0, NULL);
	if (!dir)
		return ;
	name = g_dir_read_name(dir);
	while (name)
	{
		if (hub_platform_ext_ok(name, plat->extensions))
			hub_platform_add(file, plat, name);
		name = g_dir_read_name(dir);
	}
	g_dir_close(dir);
}

void	hub_platform_add(GKeyFile *file, const t_platform *plat,
			const gchar *name)
{
	t_game_info	info;
	gchar		*path;
	t_dump_name	dump;
	gchar		*cover;
	gchar		*wide;

	hub_name_parse(name, &dump);
	path = g_build_filename(plat->folder, name, NULL);
	hub_disc_check(path, &dump);
	cover = hub_platform_cover(plat->cover, dump.id);
	wide = hub_platform_cover(plat->wide, dump.id);
	info.source = GAME_EMULATOR;
	info.platform = plat->name;
	info.name = dump.title;
	info.id = dump.id;
	info.command = plat->command;
	info.cover = cover;
	info.wide = wide;
	info.path = path;
	hub_library_remember(file, &info);
	hub_name_clear(&dump);
	g_free(path);
	g_free(cover);
	g_free(wide);
}
