#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "utils.h"

static unsigned short byte_to_16bit(unsigned int b) {
    b &= 0xFFu;
    return (unsigned short)((b << 8) | b); // to samo co b * 0x0101u
}

unsigned long get_color(App *a, const char *name,
			       unsigned long fallback)
{
  XColor actual, exact;
  Colormap cm = DefaultColormap(a->display,
				a->screen);
  return XAllocNamedColor(a->display,
			  cm,
			  name,
			  &actual,
			  &exact)
    ? actual.pixel : fallback;
}

bool hex_to_xrender_color(const char *hex, unsigned short alpha_override, XRenderColor *out) {
    if (!hex || !out) {
        return false;
    }
    if (hex[0] == '#') {
        hex++;
    }

    unsigned int r = 0, g = 0, b = 0, a = 0xFFu;

    if (sscanf(hex, "%2x%2x%2x%2x", &r, &g, &b, &a) < 3) {
        return false;
    }

    // If only 6 chars given, use alpha_override.
    // If 8 -- use these given.
    unsigned short alpha = (hex[6] != '\0') ? byte_to_16bit(a) : alpha_override;

    out->red   = byte_to_16bit(r);
    out->green = byte_to_16bit(g);
    out->blue  = byte_to_16bit(b);
    out->alpha = alpha;
    return true;
}


long now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000L + ts.tv_nsec / 1000000L;
}

#include <X11/Xlib.h>
#include <X11/Xft/Xft.h>

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Rect;

static int min_i(int a, int b) { return a < b ? a : b; }
static int max_i(int a, int b) { return a > b ? a : b; }

/*
 * Wyznacza prostokąt obejmujący:
 *  - cały bounding box glifów z XftTextExtentsUtf8,
 *  - oraz odcinek od origin do (origin + xOff, origin + yOff).
 *
 * Jeśli chcesz prostokąt z paddingiem pod tło/okno, dodaj pad_x / pad_y
 * PO wyznaczeniu tego prostokąta.
 */
Box xft_text_bounds(int origin_x, int origin_y, const XGlyphInfo *ext, int pad_x, int pad_y) {
    int glyph_left   = origin_x - (int)ext->x;
    int glyph_right  = glyph_left + (int)ext->width;
    int glyph_top    = origin_y - (int)ext->y;
    int glyph_bottom = glyph_top + (int)ext->height;

    int advance_right  = origin_x + (int)ext->xOff;
    int advance_bottom = origin_y + (int)ext->yOff;

    int left   = min_i(origin_x, glyph_left);
    int right  = max_i(advance_right, glyph_right);
    int top    = min_i(origin_y, glyph_top);
    int bottom = max_i(advance_bottom, glyph_bottom);

    /* Zabezpieczenie na puste ciągi / same spacje */
    if (right <= left) {
        right = left + max_i(1, (int)ext->xOff);
    }
    if (bottom <= top) {
        bottom = top + 1;
    }

    Box r = {
        .x      = left - pad_x,
        .y      = top - pad_y,
        .width  = (right - left) + 2 * pad_x,
        .height = (bottom - top) + 2 * pad_y,
    };
    return r;
}
