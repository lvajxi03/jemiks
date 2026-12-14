#ifndef __TYPES_H__
#define __TYPES_H__

#include <stdbool.h>
#include <X11/Xlib.h>
#include <X11/xpm.h>

typedef struct _app {
  Display *display;
  int screen;
  Window root;
  Window main_window;
  Window icon_window;
  bool verbose;
  Pixmap pixmap, mask;
  XpmAttributes attributes;
  GC gc;
} App;

#endif /* __TYPES_H__ */
