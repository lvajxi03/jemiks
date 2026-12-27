#include <X11/extensions/shape.h>
#include <stdio.h>
#include "tooltip.h"
#include "utils.h"

bool is_tooltip_mapped(App *a) {
    XWindowAttributes attrs;
    if (!XGetWindowAttributes(a->display, a->tooltip_window, &attrs)) {
      return false; // np. nieprawidłowy Window lub błąd X
    }
    return attrs.map_state != IsUnmapped;
}

void tooltip_create(App *a) {
  XSetWindowAttributes wa = {0};
  a->tooltip_bg = get_color(a, "#eae7ad",
			    WhitePixel(a->display,
				       a->screen));
  a->tooltip_fg = get_color(a, "#3b2504",
			    BlackPixel(a->display,
				       a->screen));
  wa.override_redirect = True;
  wa.background_pixel = a->tooltip_bg;
  a->tooltip_window = XCreateWindow(a->display,
				    a->root,
				    0, 0,
				    10, 20,
				    0,
				    CopyFromParent,
				    InputOutput, CopyFromParent,
				    CWOverrideRedirect | CWBackPixel,
				    &wa);
  a->tooltip_gc = XCreateGC(a->display,
			    a->tooltip_window,
			    0,
			    NULL);
  XSelectInput(a->display, a->tooltip_window, ExposureMask);

  a->window_type = XInternAtom(a->display,
				 "_NET_WM_WINDOW_TYPE",
				 False);
  a->tooltip_type = XInternAtom(a->display,
				  "_NET_WM_WINDOW_TYPE_TOOLTIP",
				  False);
  XChangeProperty(a->display,
		  a->tooltip_window,
		  a->window_type,
		  XA_ATOM,
		  32,
		  PropModeReplace,
		  (unsigned char *)&a->tooltip_type,
		  1);
  XSetTransientForHint(a->display,
		       a->tooltip_window,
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
			      a->tooltip_window,
			      ShapeInput,
			      0, 0, NULL, 0,
			      ShapeSet, Unsorted);
    }
  }
}
void tooltip_paint(App *a) {
  XClearWindow(a->display,
	       a->tooltip_window);
  XDrawRectangle(a->display,
		 a->tooltip_window,
		 a->tooltip_gc,
		 0, 0, 200, 30);
  
}

void tooltip_show(App *a) {
  if (!a->tooltip_visible) {
    XMoveResizeWindow(a->display,
		      a->tooltip_window,
		      a->tx + 30,
		      a->ty + 30,
		      200,
		      30);    
    XMapWindow(a->display, a->tooltip_window);
    a->tooltip_visible = true;
    
    XFlush(a->display);
  }
}

void tooltip_hide(App *a) {
  if (a->tooltip_visible) {
    XUnmapWindow(a->display, a->tooltip_window);
    a->tooltip_visible = false;
    XFlush(a->display);
  }
}

void tooltip_set(App *a, const char *text) {
  int len = (int)strlen(text);
  XGlyphInfo ext;
  XftTextExtendsUtf8(a->display,
		     a->font,
		     (const FcChar *)text,
		     len,
		     &ext);
}
