#include <glib.h>
#include <glib/gstdio.h>

#include "shortcut_hint.h"

static void
test_normalize(void)
{
    g_autofree char *a = shortcut_hint_normalize("ALT+SHIFT");
    g_assert_cmpstr(a, ==, "Alt+Shift");

    g_autofree char *b = shortcut_hint_normalize("SUPER+SPACE");
    g_assert_cmpstr(b, ==, "Super+Space");

    g_autofree char *c = shortcut_hint_normalize("CAPSLOCK");
    g_assert_cmpstr(c, ==, "Caps Lock");
}

static void
test_normalize_unknown(void)
{
    g_autofree char *a = shortcut_hint_normalize(NULL);
    g_assert_cmpstr(a, ==, "unknown");

    g_autofree char *b = shortcut_hint_normalize("   ");
    g_assert_cmpstr(b, ==, "unknown");
}

static void
test_parse_sway(void)
{
    const char *cfg =
        "# sample sway config\n"
        "bindsym Alt+Shift exec swaymsg input type:keyboard xkb_switch_layout next\n";

    g_autofree char *hint = shortcut_hint_parse_for_wm(SHORTCUT_HINT_WM_SWAY, cfg);
    g_assert_cmpstr(hint, ==, "Alt+Shift");
}

static void
test_parse_hypr(void)
{
    const char *cfg =
        "bind = SUPER, SPACE, exec, hyprctl switchxkblayout all next\n";

    g_autofree char *hint = shortcut_hint_parse_for_wm(SHORTCUT_HINT_WM_HYPRLAND, cfg);
    g_assert_cmpstr(hint, ==, "Super+Space");
}

static void
test_parse_unknown_fallback(void)
{
    const char *cfg =
        "bindsym $mod+space nop\n"
        "# no layout switch command\n";

    g_autofree char *hint = shortcut_hint_parse_for_wm(SHORTCUT_HINT_WM_SWAY, cfg);
    g_assert_cmpstr(hint, ==, "unknown");
}

static void
test_keyboard_env_first(void)
{
    /* wl-kbd-config's keyboard.env wins over WM-specific sources for any WM */
    g_autofree char *dir = g_dir_make_tmp("wl-kbd-test-XXXXXX", NULL);
    g_autofree char *kbd_dir = g_build_filename(dir, "wl-kbd", NULL);
    g_autofree char *env = g_build_filename(kbd_dir, "keyboard.env", NULL);

    g_assert_nonnull(dir);
    g_assert_cmpint(g_mkdir_with_parents(kbd_dir, 0700), ==, 0);
    g_assert_true(g_file_set_contents(env,
        "XKB_DEFAULT_LAYOUT=us,ru\nXKB_DEFAULT_OPTIONS=compose:ralt,grp:ctrl_shift_toggle\n", -1, NULL));
    /* Set before the first g_get_user_config_dir() call, which caches it */
    g_setenv("XDG_CONFIG_HOME", dir, TRUE);
    g_setenv("XDG_CURRENT_DESKTOP", "sway", TRUE);

    g_autofree char *hint = shortcut_hint_detect();
    g_assert_cmpstr(hint, ==, "Ctrl+Shift");

    g_remove(env);
    g_rmdir(kbd_dir);
    g_rmdir(dir);
}

int
main(int argc, char **argv)
{
    g_test_init(&argc, &argv, NULL);

    g_test_add_func("/shortcut_hint/normalize", test_normalize);
    g_test_add_func("/shortcut_hint/normalize_unknown", test_normalize_unknown);
    g_test_add_func("/shortcut_hint/parse_sway", test_parse_sway);
    g_test_add_func("/shortcut_hint/parse_hypr", test_parse_hypr);
    g_test_add_func("/shortcut_hint/parse_unknown", test_parse_unknown_fallback);
    g_test_add_func("/shortcut_hint/keyboard_env_first", test_keyboard_env_first);

    return g_test_run();
}
