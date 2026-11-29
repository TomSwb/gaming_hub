/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   utils.c                                  :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/10 23:07:18 by TomSwb                                   */
/*   Updated: 2026/11/10 23:07:18 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

void	hub_setting_hub(t_hub *hub)
{
	hub_style_load();
	hub_load_timer_settings(hub);
	hub->computer.ram = gtk_label_new("");
	hub->computer.cpu = gtk_label_new("");
	hub->computer.temp = gtk_label_new("");
	hub->computer.gpu = gtk_label_new("");
	hub->computer.bat = gtk_label_new("");
	hub->computer.temp_dir = hub_find_dir("/sys/class/hwmon",
			"name", "coretemp");
	hub->computer.fan_dir = hub_find_dir("/sys/class/hwmon",
			"name", "thinkpad");
	hub->computer.gpu_dir = hub_find_gpu();
	hub_read_number(hub->computer.gpu_dir, "gt_RP0_freq_mhz",
		&hub->computer.gpu_max);
	hub->computer.bat_dir = hub_find_dir("/sys/class/power_supply",
			"type", "Battery");
	hub->computer.mains_dir = hub_find_dir("/sys/class/power_supply",
			"type", "Mains");
	hub_timer_manager(hub);
}

void	hub_free_hub(t_hub *hub)
{
	hub_gfree_hub(hub);
	if (hub->timer.sound != NULL)
		g_object_unref(hub->timer.sound);
	if (hub->headset.context != NULL)
	{
		pa_context_disconnect(hub->headset.context);
		pa_context_unref(hub->headset.context);
	}
	if (hub->headset.adapter != NULL)
		pa_glib_mainloop_free(hub->headset.adapter);
	if (hub->power.proxy != NULL)
		g_object_unref(hub->power.proxy);
	if (hub->headset.obj_man)
		g_object_unref(hub->headset.obj_man);
	if (hub->library.file)
		g_key_file_free(hub->library.file);
	if (hub->library.volumes)
	{
		g_signal_handlers_disconnect_by_data(hub->library.volumes, hub);
		g_clear_object(&hub->library.volumes);
	}
}

void	hub_gfree_hub(t_hub *hub)
{
	g_free(hub->computer.temp_dir);
	g_free(hub->computer.fan_dir);
	g_free(hub->computer.gpu_dir);
	g_free(hub->computer.bat_dir);
	g_free(hub->computer.mains_dir);
	g_free(hub->headset.bt_add);
	g_free(hub->headset.def_sink_name);
	g_free(hub->headset.def_src_name);
	g_free(hub->headset.want_add);
	g_free(hub->headset.head_mic);
	g_free(hub->headset.lapt_mic);
	g_free(hub->library.file_path);
	g_clear_object(&hub->library.picked);
	g_clear_object(&hub->library.last);
	g_clear_object(&hub->library.running);
	g_clear_object(&hub->library.headers);
	g_clear_pointer(&hub->library.covers, g_hash_table_destroy);
	g_clear_pointer(&hub->library.thumbs, g_hash_table_destroy);
}

void	hub_keep(gchar **slot, const char *name)
{
	g_free(*slot);
	*slot = g_strdup(name);
}

void	hub_window_destroyed(GtkWidget *self, gpointer user_data)
{
	t_hub	*hub;

	(void)self;
	hub = user_data;
	if (hub->tick_id != 0)
	{
		g_source_remove(hub->tick_id);
		hub->tick_id = 0;
	}
}
