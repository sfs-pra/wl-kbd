#pragma once

#include <xkbcommon/xkbcommon.h>

/*
 * Map an XKB layout code (e.g. "us", "ru", "ara", "us(intl)") to the code
 * of its flag icon (e.g. "us", "ru", "ar").
 *
 * Returned string is a string literal or points into a static buffer —
 * do NOT free. Result is always lowercase.
 */
const char *layout_to_icon_code(const char *layout);

/*
 * Produce a short uppercase display label for a layout code,
 * e.g. "us" → "US", "ru" → "RU". Writes into buf (must be ≥ 4 bytes).
 */
void layout_to_display_text(const char *layout, char *buf, int bufsz);

/*
 * XKB layout codes of every group in keymap, e.g. {"us", "ru", NULL},
 * resolved from the group descriptions ("English (US)") through the
 * xkeyboard-config registry. Free with g_strfreev().
 */
char **layout_codes_from_keymap(struct xkb_keymap *keymap);
