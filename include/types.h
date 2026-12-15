#ifndef __TYPES_H__
#define __TYPES_H__

#include <stdbool.h>
#include <X11/Xlib.h>
#include <X11/xpm.h>

typedef enum _ind_type {
  INT_VALUE = 0,
  INT_POSITION = 1
} IndicatorType;

/* Point */
typedef struct _point {
  int x;
  int y;
} Point;

/* Rectangle */
typedef struct _rectangle {
  Point top;
  Point bottom;
} Rectangle;

/* Button */
typedef struct _button {
  Rectangle r;
  Pixmap plain_on, hover_on, pressed_on;
  Pixmap plain_off, hover_off, pressed_off;
  bool pressed;
} Button;

/* Indicator */
typedef struct _indicator {
  Rectangle r;
  unsigned int value;
} Indicator;

/* Application structure */
typedef struct _app {
  Display *display;
  int screen;
  Window root;
  Window main_window;
  Window icon_window;
  bool verbose;
  Pixmap pixmap, mask;
  XpmAttributes attributes;
  Indicator indicators[3];
  Button buttons[3];
  int active_button;
  int active_indicator;
  int mx, my; /* Current mouse position */
  GC gc;
} App;

#endif /* __TYPES_H__ */
