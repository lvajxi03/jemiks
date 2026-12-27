#include "utils.h"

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

long now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000L + ts.tv_nsec / 1000000L;
}
