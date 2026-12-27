#ifndef __TOOLTIP_H__
#define __TOOLTIP_H__

#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <stdbool.h>

#include "types.h"

bool is_tooltip_mapped(App *a);

void tooltip_create(App *a);

void tooltip_paint(App *a);

void tooltip_show(App *a);

void tooltip_hide(App *a);

#endif /* __TOOLTIP_H__ */
