#include <X11/extensions/shape.h>
#include <stdio.h>
#include <string.h>
#include "tooltip.h"
#include "utils.h"

bool is_tooltip_mapped(App *a) {
    XWindowAttributes attrs;
    if (!XGetWindowAttributes(a->display, a->tooltip.window, &attrs)) {
      return false; // np. nieprawidłowy Window lub błąd X
    }
    return attrs.map_state != IsUnmapped;
}

void tooltip_create(App *a) {
  memset(a->tooltip.text, 0, 256);
  XSetWindowAttributes wa = {0};
  a->tooltip.bg = get_color(a, "#eae7ad",
                            WhitePixel(a->display,
                                       a->screen));
  a->tooltip.fg = get_color(a, "#3b2504",
                            BlackPixel(a->display,
                                       a->screen));
  wa.override_redirect = True;
  wa.background_pixel = a->tooltip.bg;
  a->tooltip.window = XCreateWindow(a->display,
                                    a->root,
                                    0, 0,
                                    10, 20,
                                    0,
                                    CopyFromParent,
                                    InputOutput, CopyFromParent,
                                    CWOverrideRedirect | CWBackPixel,
                                    &wa);
  a->tooltip.gc = XCreateGC(a->display,
                            a->tooltip.window,
                            0,
                            NULL);
  XSelectInput(a->display, a->tooltip.window, ExposureMask);

  a->tooltip.window_type = XInternAtom(a->display,
                                       "_NET_WM_WINDOW_TYPE",
                                       False);
  a->tooltip.tooltip_type = XInternAtom(a->display,
                                        "_NET_WM_WINDOW_TYPE_TOOLTIP",
                                        False);
  XChangeProperty(a->display,
                  a->tooltip.window,
                  a->tooltip.window_type,
                  XA_ATOM,
                  32,
                  PropModeReplace,
                  (unsigned char *)&a->tooltip.tooltip_type,
                  1);
  XSetTransientForHint(a->display,
                       a->tooltip.window,
                       a->main_window);
  // XShape.
  // Pusty ShapeInput - wszystkie kliknięcia przechodzą pod tooltip

  int shape_event, shape_error;
  if (XShapeQueryExtension(a->display,
                           &shape_event,
                           &shape_error)) {
    int major, minor;
    if (XShapeQueryVersion(a->display,
                           &major,
                           &minor) && \
        (major > 1 || (major == 1 && minor >= 1))) {
      XShapeCombineRectangles(a->display,
                              a->tooltip.window,
                              ShapeInput,
                              0, 0, NULL, 0,
                              ShapeSet, Unsorted);
    }
  }
  // Xft
  a->tooltip.font = XftFontOpenName(a->display,
                                    a->screen, "xft:Helvetica:style=Bold:size=10");
  a->tooltip.draw = XftDrawCreate(a->display,
                                  a->tooltip.window,
                                  a->visual,
                                  a->cmap);
  XRenderColor xr_color;
  hex_to_xrender_color("#3b2504ff", false, &xr_color);
  XftColorAllocValue(a->display, a->visual, a->cmap, &xr_color, &a->tooltip.text_color);
}

void tooltip_paint(App *a) {
  XClearWindow(a->display,
               a->tooltip.window);
  XSetForeground(a->display,
                 a->tooltip.gc,
                 a->tooltip.fg);
  XftDrawStringUtf8(a->tooltip.draw,
                    &a->tooltip.text_color,
                    a->tooltip.font,
                    5, 25, // TODO: no, gdzieśtam
                    (const FcChar8 *)a->tooltip.text, a->tooltip.text_len);
  XFlush(a->display);

}

void tooltip_show(App *a) {
  if (!a->tooltip.visible) {
    XMoveWindow(a->display,
                a->tooltip.window,
                a->tooltip.x + 30,
                a->tooltip.y + 30);
    XMapWindow(a->display, a->tooltip.window);
    a->tooltip.visible = true;
    tooltip_paint(a);
    XFlush(a->display);
  }
}

void tooltip_hide(App *a) {
  if (a->tooltip.visible) {
    XUnmapWindow(a->display, a->tooltip.window);
    a->tooltip.visible = false;
    XFlush(a->display);
  }
}

void tooltip_set_text(App *a, const char *text) {
  int len = strlen(text);
  printf("Text to set: %s\n", text);
  len = len > 255 ? 255 : len;
  a->tooltip.text_len = len;
  strncpy(a->tooltip.text, text, a->tooltip.text_len);
  XGlyphInfo ext;
  XftTextExtentsUtf8(a->display,
                     a->tooltip.font,
                     (const FcChar8 *)text,
                     a->tooltip.text_len,
                     &ext);
  Box b = xft_text_bounds(5,
                          5,
                          &ext,
                          5,
                          5);
  XResizeWindow(a->display,
                a->tooltip.window,
                b.width - b.x,
                b.height - b.y);
  XFlush(a->display);
}
