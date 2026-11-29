/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   timer.h                                  :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/11 09:23:40 by TomSwb                                   */
/*   Updated: 2026/11/11 09:23:40 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#ifndef TIMER_H
# define TIMER_H

// === Library === //

# include "structs.h"

// === Functions === //

// sources/timer/

// settings.c
void		hub_load_timer_settings(t_hub *hub);
gboolean	hub_key_file_error(GKeyFile *key_file, gchar *path);
void		hub_set_timer_settings(GKeyFile *key_file, t_hub *hub);
void		hub_read_setting(GKeyFile *key_file, const gchar *group,
				const gchar *key, gint *value);
void		hub_read_setting_boolean(GKeyFile *key_file, const gchar *group,
				const gchar *key, gboolean *value);

// session.c
void		hub_timer_manager(t_hub *hub);
void		hub_create_time_spin_buttons(t_hub *hub);
void		hub_timer_create_buttons(t_hub *hub);
void		hub_update_timer(t_hub *hub);
void		hub_update_eye(t_hub *hub, gint elapsed);

// buttons.c
void		hub_start_clicked(GtkButton *self, gpointer user_data);
void		hub_read_plan(t_hub *hub);
void		hub_pause_clicked(GtkButton *self, gpointer user_data);
void		hub_stop_clicked(GtkButton *self, gpointer user_data);
void		hub_done_clicked(GtkButton *self, gpointer user_data);

// show.c
void		hub_show_time(GtkWidget *label, gint seconds);
void		hub_show_timer_page(t_hub *hub);
void		hub_show_eye(GtkWidget *label, gint seconds);
GtkWidget	*hub_build_eye(t_hub *hub);

// alert.c
void		hub_notify(t_hub *hub, const gchar *id, const gchar *title,
				const gchar *body);
void		hub_wind_down_alerts(t_hub *hub, gint left);
void		hub_alert(t_hub *hub, const gchar *id, const gchar *title,
				const gchar *body);

// timer_build.c
GtkWidget	*hub_build_plan(t_hub *hub);
GtkWidget	*hub_plan_box_middle(t_hub *hub);
GtkWidget	*hub_build_session(t_hub *hub);
GtkWidget	*hub_build_break(t_hub *hub);
GtkWidget	*hub_build_transit(t_hub *hub);

// timer_utils.c
gboolean	hub_timer_running(t_hub *hub);

#endif
