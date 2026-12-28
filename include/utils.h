#ifndef __UTILS_H__
#define __UTILS_H__

#include <time.h>
#include <stdbool.h>
#include <X11/extensions/Xrender.h>
#include "types.h"

unsigned long get_color(App *a, const char *name,
			       unsigned long fallback);

long now_ms(void);

bool hex_to_xrender_color(const char *hex,
			  unsigned short alpha_override,
			  XRenderColor *out);

Box xft_text_bounds(int origin_x, int origin_y, const XGlyphInfo *ext, int pad_x, int pad_y);
#endif /* __UTILS_H__ */
