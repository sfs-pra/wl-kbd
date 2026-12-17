#include <glib.h>
#include <xkbcommon/xkbcommon.h>

#include "layout_code.h"

static char *
codes_for(const char *layout, const char *variant)
{
    struct xkb_context *ctx = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
    struct xkb_rule_names names = { .layout = layout, .variant = variant };
    struct xkb_keymap *keymap = xkb_keymap_new_from_names(ctx, &names, XKB_KEYMAP_COMPILE_NO_FLAGS);

    g_assert_nonnull(keymap);
    char **codes = layout_codes_from_keymap(keymap);
    char *joined = g_strjoinv(",", codes);

    g_strfreev(codes);
    xkb_keymap_unref(keymap);
    xkb_context_unref(ctx);
    return joined;
}

static void
test_codes_from_keymap(void)
{
    g_autofree char *a = codes_for("us,ru", "");
    g_assert_cmpstr(a, ==, "us,ru");

    /* Layouts outside the old hand-written table */
    g_autofree char *b = codes_for("de,gb,fr,kz", "");
    g_assert_cmpstr(b, ==, "de,gb,fr,kz");

    /* A variant resolves to its base layout code */
    g_autofree char *c = codes_for("us,ru", "intl,phonetic");
    g_assert_cmpstr(c, ==, "us,ru");
}

static void
test_icon_code(void)
{
    g_assert_cmpstr(layout_to_icon_code("de"), ==, "de");
    g_assert_cmpstr(layout_to_icon_code("ara"), ==, "ar");
    /* et.svg (flag-icons) is Ethiopia, XKB "et"; Estonia is "ee" and has no flag */
    g_assert_cmpstr(layout_to_icon_code("ee"), ==, "ee");
    g_assert_cmpstr(layout_to_icon_code("et"), ==, "et");
    g_assert_cmpstr(layout_to_icon_code("us(intl)"), ==, "us");
    g_assert_cmpstr(layout_to_icon_code(NULL), ==, "us");
}

static void
test_display_text(void)
{
    char buf[8];

    layout_to_display_text("gb", buf, sizeof(buf));
    g_assert_cmpstr(buf, ==, "GB");
    layout_to_display_text("ara", buf, sizeof(buf));
    g_assert_cmpstr(buf, ==, "AR");
}

int
main(int argc, char **argv)
{
    g_test_init(&argc, &argv, NULL);
    g_test_add_func("/layout-code/codes-from-keymap", test_codes_from_keymap);
    g_test_add_func("/layout-code/icon-code", test_icon_code);
    g_test_add_func("/layout-code/display-text", test_display_text);
    return g_test_run();
}
