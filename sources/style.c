/* ************************************************************************** */
/*                                                                            */
/*                                            :::::::    :::     :::  :::::   */
/*   style.c                                  :+:   :+:  :+:+: :+:+:   :+:    */
/*                                            +#++:+#+   +#+ +:+ +#+   +#+    */
/*   By: TomSwb <github.com/TomSwb>           +#+   +#+  +#+     +#+   +#+    */
/*                                            ########   ###     ###  #####   */
/*   Created: 2026/11/29 21:03:41 by TomSwb                                   */
/*   Updated: 2026/11/29 21:03:41 by TomSwb                   bitminded.ch    */
/*                                                                            */
/* ************************************************************************** */

#include "gaming_hub.h"

void	hub_style_load(void)
{
	GtkCssProvider	*provider;
	GdkDisplay		*display;

	display = gdk_display_get_default();
	if (!display)
		return ;
	g_object_set(gtk_settings_get_for_display(display),
		"gtk-interface-color-scheme", GTK_INTERFACE_COLOR_SCHEME_DARK, NULL);
	provider = gtk_css_provider_new();
	gtk_css_provider_load_from_resource(provider, HUB_CSS_PATH);
	gtk_style_context_add_provider_for_display(display,
		GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
	g_object_unref(provider);
}
