#include "tooltip.h"

void tooltip_paint(App *a) {
  XClearWindow(a->display, a->tooltip_gc, a->tooltip_foreground);
  XDrawString(a->display, a->tooltip_window, a->tooltip_gc,
	      TOOLTIP_PADDING
}
