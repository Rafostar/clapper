/* Clapper GTK Integration Library
 * Copyright (C) 2024 Rafał Dzięgiel <rafostar.github@gmail.com>
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, see
 * <https://www.gnu.org/licenses/>.
 */

#include "config.h"

#ifdef HAVE_LINUX_INPUT_EVENT_CODES
#include <linux/input-event-codes.h>
#else
#include "compat-input-event-codes.h"
#endif

#include <glib/gi18n-lib.h>

#include "clapper-gtk-utils-private.h"
#include "clapper-gtk-av.h"

static gboolean initialized = FALSE;

static guint
_evdev_to_gdk_keyval (const gint evdev_code)
{
  switch (evdev_code) {
    /* Digits */
    case KEY_0: return GDK_KEY_0;
    case KEY_1: return GDK_KEY_1;
    case KEY_2: return GDK_KEY_2;
    case KEY_3: return GDK_KEY_3;
    case KEY_4: return GDK_KEY_4;
    case KEY_5: return GDK_KEY_5;
    case KEY_6: return GDK_KEY_6;
    case KEY_7: return GDK_KEY_7;
    case KEY_8: return GDK_KEY_8;
    case KEY_9: return GDK_KEY_9;

    /* Letters (lowercase keyvals match GDK accelerator conventions) */
    case KEY_A: return GDK_KEY_a;
    case KEY_B: return GDK_KEY_b;
    case KEY_C: return GDK_KEY_c;
    case KEY_D: return GDK_KEY_d;
    case KEY_E: return GDK_KEY_e;
    case KEY_F: return GDK_KEY_f;
    case KEY_G: return GDK_KEY_g;
    case KEY_H: return GDK_KEY_h;
    case KEY_I: return GDK_KEY_i;
    case KEY_J: return GDK_KEY_j;
    case KEY_K: return GDK_KEY_k;
    case KEY_L: return GDK_KEY_l;
    case KEY_M: return GDK_KEY_m;
    case KEY_N: return GDK_KEY_n;
    case KEY_O: return GDK_KEY_o;
    case KEY_P: return GDK_KEY_p;
    case KEY_Q: return GDK_KEY_q;
    case KEY_R: return GDK_KEY_r;
    case KEY_S: return GDK_KEY_s;
    case KEY_T: return GDK_KEY_t;
    case KEY_U: return GDK_KEY_u;
    case KEY_V: return GDK_KEY_v;
    case KEY_W: return GDK_KEY_w;
    case KEY_X: return GDK_KEY_x;
    case KEY_Y: return GDK_KEY_y;
    case KEY_Z: return GDK_KEY_z;

    /* Punctuation and symbols */
    case KEY_MINUS:      return GDK_KEY_minus;
    case KEY_EQUAL:      return GDK_KEY_equal;
    case KEY_LEFTBRACE:  return GDK_KEY_bracketleft;
    case KEY_RIGHTBRACE: return GDK_KEY_bracketright;
    case KEY_BACKSLASH:  return GDK_KEY_backslash;
    case KEY_SEMICOLON:  return GDK_KEY_semicolon;
    case KEY_APOSTROPHE: return GDK_KEY_apostrophe;
    case KEY_GRAVE:      return GDK_KEY_grave;
    case KEY_COMMA:      return GDK_KEY_comma;
    case KEY_DOT:        return GDK_KEY_period;
    case KEY_SLASH:      return GDK_KEY_slash;

    /* Function keys */
    case KEY_F1:  return GDK_KEY_F1;
    case KEY_F2:  return GDK_KEY_F2;
    case KEY_F3:  return GDK_KEY_F3;
    case KEY_F4:  return GDK_KEY_F4;
    case KEY_F5:  return GDK_KEY_F5;
    case KEY_F6:  return GDK_KEY_F6;
    case KEY_F7:  return GDK_KEY_F7;
    case KEY_F8:  return GDK_KEY_F8;
    case KEY_F9:  return GDK_KEY_F9;
    case KEY_F10: return GDK_KEY_F10;
    case KEY_F11: return GDK_KEY_F11;
    case KEY_F12: return GDK_KEY_F12;

    /* Unsupported or invalid */
    default:
      return GDK_KEY_VoidSymbol;
  }
}

/**
 * clapper_gtk_get_player_from_ancestor:
 * @widget: a #GtkWidget
 *
 * Get [class@Clapper.Player] used by [class@ClapperGtk.Av] ancestor of @widget.
 *
 * This utility is a convenience wrapper for calling [method@Gtk.Widget.get_ancestor]
 * of type `CLAPPER_GTK_TYPE_AV` and [method@ClapperGtk.Av.get_player] with
 * additional %NULL checking and type casting.
 *
 * This is meant to be used mainly for custom widget development as an easy access to the
 * underlying parent [class@Clapper.Player] object. If you want to get the player from
 * [class@ClapperGtk.Av] widget itself, use [method@ClapperGtk.Av.get_player] instead.
 *
 * Rememeber that this function will return %NULL when widget does not have
 * a [class@ClapperGtk.Av] ancestor in widget hierarchy (widget is not yet placed).
 *
 * Returns: (transfer none) (nullable): a #ClapperPlayer from ancestor of a @widget.
 */
ClapperPlayer *
clapper_gtk_get_player_from_ancestor (GtkWidget *widget)
{
  GtkWidget *parent;
  ClapperPlayer *player = NULL;

  g_return_val_if_fail (GTK_IS_WIDGET (widget), NULL);

  if ((parent = gtk_widget_get_ancestor (widget, CLAPPER_GTK_TYPE_AV)))
    player = clapper_gtk_av_get_player (CLAPPER_GTK_AV_CAST (parent));

  return player;
}

/**
 * clapper_gtk_parse_suggested_action_message:
 * @msg: (transfer none): a #GstMessage
 * @action: (out) (transfer none): action structure name
 * @label: (out) (transfer none): action short title that can be displayed in UI
 * @keyval: (out) (nullable): a numeric `GDK` key value
 * @modifiers: (out) (nullable): action flags mask as [flags@Gdk.ModifierType]
 *
 * Returns: Whether parsing was successful.
 *
 * Since: 0.12
 */
gboolean
clapper_gtk_parse_suggested_action_message (GstMessage *msg, const gchar **action,
    const gchar **label, guint *keyval, GdkModifierType *modifiers)
{
  const GstStructure *structure;
  const gchar *act, *text;
  const GValue *keycodes;
  GdkModifierType mods = 0;
  guint kval = GDK_KEY_VoidSymbol;

  g_return_val_if_fail (GST_IS_MESSAGE (msg), FALSE);
  g_return_val_if_fail (action != NULL, FALSE);
  g_return_val_if_fail (label != NULL, FALSE);

  structure = gst_message_get_structure (msg);
  if (!structure || !gst_structure_has_name (structure, "suggested-action"))
    return FALSE;

  act = gst_structure_get_string (structure, "action");
  text = gst_structure_get_string (structure, "label");

  /* Incomplete or invalid message */
  if (!act || !text)
    return FALSE;

  /* Parse optionally suggested keycodes to GDK keyval + modifiers */
  if ((keycodes = gst_structure_get_value (structure, "keycodes"))) {
    guint i, n_keys;

    if (!GST_VALUE_HOLDS_ARRAY (keycodes)) // safety check
      return FALSE;

    n_keys = gst_value_array_get_size (keycodes);
    for (i = 0; i < n_keys; ++i) {
      const GValue *evdev_val = gst_value_array_get_value (keycodes, i);
      gint evdev_code;

      /* Unexpected element type in array */
      if (G_UNLIKELY (!G_VALUE_HOLDS_INT (evdev_val)))
        return FALSE;

      evdev_code = g_value_get_int (evdev_val);

      /* Check whether modifier or key */
      switch (evdev_code) {
        case KEY_LEFTCTRL:
        case KEY_RIGHTCTRL:
          mods |= GDK_CONTROL_MASK;
          break;
        case KEY_LEFTSHIFT:
        case KEY_RIGHTSHIFT:
          mods |= GDK_SHIFT_MASK;
          break;
        case KEY_LEFTALT:
        case KEY_RIGHTALT:
          mods |= GDK_ALT_MASK;
          break;
        case KEY_LEFTMETA:
        case KEY_RIGHTMETA:
          mods |= GDK_META_MASK;
          break;
        default:
          if (G_LIKELY (kval == GDK_KEY_VoidSymbol))
            kval = _evdev_to_gdk_keyval (evdev_code);
          break;
      }
    }

    /* Message has keycodes array but parsing it failed */
    if (G_UNLIKELY (kval == GDK_KEY_VoidSymbol))
      return FALSE;
  }

  /* Everything OK, assign */
  *action = act;
  *label = text;
  if (keyval)
    *keyval = kval;
  if (modifiers)
    *modifiers = mods;

  return TRUE;
}

void
clapper_gtk_init_translations (void)
{
  const gchar *clapper_gtk_ldir;

  if (initialized)
    return;

  if (!(clapper_gtk_ldir = g_getenv ("CLAPPER_GTK_OVERRIDE_LOCALEDIR")))
    clapper_gtk_ldir = LOCALEDIR;
  bindtextdomain (GETTEXT_PACKAGE, clapper_gtk_ldir);
  bind_textdomain_codeset (GETTEXT_PACKAGE, "UTF-8");

  initialized = TRUE;
}

const gchar *
clapper_gtk_get_icon_name_for_volume (gfloat volume)
{
  return (volume <= 0.0f)
      ? "audio-volume-muted-symbolic"
      : (volume <= 0.3f)
      ? "audio-volume-low-symbolic"
      : (volume <= 0.7f)
      ? "audio-volume-medium-symbolic"
      : (volume <= 1.0f)
      ? "audio-volume-high-symbolic"
      : "audio-volume-overamplified-symbolic";
}

const gchar *
clapper_gtk_get_icon_name_for_speed (gfloat speed)
{
  return (speed < 1.0f)
      ? "clapper-gtk-speed-slow-symbolic"
      : (speed == 1.0f)
      ? "clapper-gtk-speed-normal-symbolic"
      : "clapper-gtk-speed-fast-symbolic";
}
