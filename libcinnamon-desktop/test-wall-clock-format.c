/* SPDX-License-Identifier: LGPL-2.0-or-later */

#include <locale.h>

#define GNOME_DESKTOP_USE_UNSTABLE_API
#include "gnome-wall-clock.h"

static void
test_clock_format (void)
{
	static const struct {
		gboolean use_24h;
		gboolean show_seconds;
		gboolean show_date;
		const char *expected;
	} cases[] = {
		{ FALSE, FALSE, FALSE, "1:05 PM" },
		{ FALSE, TRUE,  FALSE, "1:05:09 PM" },
		{ TRUE,  TRUE,  FALSE, "13:05:09" },
		{ TRUE,  FALSE, FALSE, "13:05" },
		{ TRUE,  FALSE, TRUE,  "Tuesday January 2, 13:05" },
		{ TRUE,  TRUE,  TRUE,  "Tuesday January 2, 13:05:09" },
		{ FALSE, TRUE,  TRUE,  "Tuesday January 2, 1:05:09 PM" },
		{ FALSE, FALSE, TRUE,  "Tuesday January 2, 1:05 PM" },
	};
	GSettings *settings;
	GnomeWallClock *clock;
	GDateTime *date_time;
	guint i;

	settings = g_settings_new ("org.cinnamon.desktop.interface");
	clock = gnome_wall_clock_new ();
	date_time = g_date_time_new_utc (2024, 1, 2, 13, 5, 9);

	for (i = 0; i < G_N_ELEMENTS (cases); i++) {
		char *format;
		char *formatted;

		g_test_message ("24-hour: %d, seconds: %d, date: %d",
				cases[i].use_24h, cases[i].show_seconds,
				cases[i].show_date);
		g_assert_true (g_settings_set_boolean (settings, "clock-use-24h",
						       cases[i].use_24h));
		g_assert_true (g_settings_set_boolean (settings, "clock-show-seconds",
						       cases[i].show_seconds));
		g_assert_true (g_settings_set_boolean (settings, "clock-show-date",
						       cases[i].show_date));

		/* Use the clock's active format with a fixed time. */
		g_object_get (clock, "format-string", &format, NULL);
		g_assert_nonnull (format);
		formatted = g_date_time_format (date_time, format);
		g_assert_cmpstr (formatted, ==, cases[i].expected);

		g_free (formatted);
		g_free (format);
	}

	g_date_time_unref (date_time);
	g_object_unref (clock);
	g_object_unref (settings);
}

int
main (int argc, char **argv)
{
	g_unsetenv ("LANGUAGE");
	setlocale (LC_ALL, "C");
	g_test_init (&argc, &argv, NULL);
	g_test_add_func ("/wall-clock/format", test_clock_format);

	return g_test_run ();
}
