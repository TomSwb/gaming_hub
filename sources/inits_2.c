/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   inits_2.c                                :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/22 09:51:37 by TomSwb                                   */
/*   Updated: 2026/11/22 09:51:37 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

void	hub_power_init(t_hub *hub)
{
	hub->power.profile = NULL;
	hub->power.pow_but_row = NULL;
	hub->power.proxy = NULL;
}

void	hub_library_init(t_hub *hub)
{
	hub->library.games = NULL;
	hub->library.selection = NULL;
	hub->library.filters = NULL;
	hub->library.sorted = NULL;
	hub->library.search = NULL;
	hub->library.platform = NULL;
	hub->library.source = NULL;
	hub->library.state = NULL;
	hub->library.views = NULL;
	hub->library.hidden = NULL;
	hub->library.hide = NULL;
	hub->library.edit = NULL;
	hub->library.picked = NULL;
	hub->library.last = NULL;
	hub->library.next = NULL;
	hub->library.playing = NULL;
	hub->library.running = NULL;
	hub->library.file = NULL;
	hub->library.file_path = NULL;
	hub->library.volumes = NULL;
	hub->library.covers = NULL;
	hub_manual_init(hub);
}

void	hub_manual_init(t_hub *hub)
{
	hub->library.manual.window = NULL;
	hub->library.manual.name = NULL;
	hub->library.manual.command = NULL;
	hub->library.manual.platform = NULL;
	hub->library.manual.cover = NULL;
	hub->library.manual.message = NULL;
	hub->library.manual.universe = NULL;
	hub->library.manual.series = NULL;
	hub->library.manual.year = NULL;
	hub->library.manual.crossover = NULL;
	hub->library.manual.local = NULL;
	hub->library.manual.game = NULL;
	hub->library.manual.confirm = NULL;
}
