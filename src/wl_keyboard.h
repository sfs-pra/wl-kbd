#pragma once
#include <glib.h>

typedef struct _WlKeyboard WlKeyboard;

/*
 * Called whenever the active keyboard layout group changes.
 *
 * layout_code: canonical lowercase XKB layout code for the active group,
 *              e.g. "us", "ru".  Valid only for the duration of the call.
 * group:       active XKB group index (0-based).
 * user_data:   value passed to wl_keyboard_new().
 */
typedef void (*LayoutChangedCb)(const char *layout_code, guint group, gpointer user_data);

/*
 * Connect to the Wayland seat, bind wl_keyboard, parse the XKB keymap, and
 * integrate with the default GLib main context for asynchronous event dispatch.
 *
 * Layout codes come from the compositor's keymap (see layout_codes_from_keymap).
 * The active group is tracked from wl_keyboard.modifiers events. Exits the
 * process when the Wayland connection is lost.
 *
 * Returns NULL if WAYLAND_DISPLAY is not set or the seat has no keyboard.
 */
WlKeyboard *wl_keyboard_new(LayoutChangedCb cb, gpointer user_data, GDestroyNotify notify);

void        wl_keyboard_free(WlKeyboard *self);

/* Current active layout code (e.g. "us"), NULL before the first keymap. */
const char *wl_keyboard_get_layout_code(const WlKeyboard *self);

/* Number of layouts in the keymap. */
int         wl_keyboard_get_layout_count(const WlKeyboard *self);

/* Layout code at index idx, e.g. "ru". Valid as long as self is alive. */
const char *wl_keyboard_get_layout_at(const WlKeyboard *self, int idx);

/* Comma-separated configured layouts (e.g. "us,ru"). Caller must free. */
char       *wl_keyboard_format_layouts(const WlKeyboard *self);

/* Increments on every new keymap from the compositor (0 before the first one). */
guint       wl_keyboard_get_keymap_serial(const WlKeyboard *self);
