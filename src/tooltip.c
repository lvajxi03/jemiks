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
				    a->screen, "monospace:size=16");
  a->tooltip.draw = XftDrawCreate(a->display,
				  a->tooltip.window,
				  a->visual,
				  a->cmap);
}
void tooltip_paint(App *a) {  
  XClearWindow(a->display,
	       a->tooltip.window);
  XDrawRectangle(a->display,
		 a->tooltip.window,
		 a->tooltip.gc,
		 0, 0, 200, 30);
  XftDrawStringUtf8(a->tooltip.draw,
		    &a->tooltip.color,
		    a->tooltip.font,
		    0, 0, // TODO: no, gdzieśtam
		    (const FcChar8 *)a->tooltip.text, a->tooltip.text_len);
  XFlush(a->display);
		    
  
}

void tooltip_show(App *a) {
  if (!a->tooltip.visible) {
    XMoveResizeWindow(a->display,
		      a->tooltip.window,
		      a->tooltip.x + 30,
		      a->tooltip.y + 30,
		      200,
		      30);    
    XMapWindow(a->display, a->tooltip.window);
    a->tooltip.visible = true;
    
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

void tooltip_set(App *a, const char *text) {
  a->tooltip.text_len = (int)strlen(text);
  strncpy(a->tooltip.text, text, a->tooltip.text_len);
  XGlyphInfo ext;
  XftTextExtentsUtf8(a->display,
		     a->tooltip.font,
		     (const FcChar8 *)text,
		     a->tooltip.text_len,
		     &ext);
}
