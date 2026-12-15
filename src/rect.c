#include "rect.h"

bool contains(Rectangle r, int x, int y) {
  if ((r.top.x <= x) && (r.top.y <= y) && (r.bottom.x >= x) && (r.bottom.y >= y)) {
    return true;
  }
  return false;
}

bool overlaps(Rectangle r1, Rectangle r2) {
    if (r1.bottom.x <= r2.top.x || r2.bottom.x <= r1.top.x) {
        return false;
    }
    if (r1.bottom.y <= r2.top.y || r2.bottom.y <= r1.top.y) {
        return false;
    }
    return true;
}
