#ifndef __RECT_H__
#define __RECT_H__

#include <stdlib.h>
#include "types.h"

bool contains(Rectangle r, int x, int y);

bool overlaps(Rectangle r1, Rectangle r2);

#endif /* __RECT_H__ */
