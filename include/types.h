#ifndef __TYPES_H__
#define __TYPES_H__

#include <stdbool.h>
#include <X11/Xlib.h>
#include <X11/Xft/Xft.h>
#include <X11/xpm.h>

typedef enum _ind_type {
  IND_VALUE = 0,
  IND_POSITION = 1
} IndicatorType;

typedef enum _msg_type {
  MSG_NONE = 0,
  MSG_INFO = 1,
  MSG_QUESTION = 2,
  MSG_WARNING = 3,
  MSG_ERROR = 4,
} MessageType;

typedef enum _msg_buttons {
  BTN_NONE = 0,
  BTN_OK = 1,
  BTN_OKCANCEL = 2,
  BTN_YESNO = 3,
  BTN_YESNOCANCEL = 4,
} MessageButtons;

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

/* Box */
typedef struct {
    int x;
    int y;
    int width;
    int height;
} Box;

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
  IndicatorType type;
} Indicator;

typedef struct _message_box {
  MessageType mt;
  MessageButtons mb;
  const char *text, *title;
} MessageBox;


/* Tooltip structure */
typedef struct _tooltip {
  Window window;
  int x, y, w, h;
  GC gc;
  Atom window_type, tooltip_type;
  bool visible;
  unsigned long fg, bg;
  XftFont *font;
  char text[256];
  int text_len;
  XftColor text_color;
  XftDraw *draw;
  long deadline;
} Tooltip;

/* Application structure */
typedef struct _app {
  Display *display;
  int screen;
  Visual *visual;
  Colormap cmap;
  bool running;
  Window root;
  Window main_window;
  Window icon_window;
  Window about_box;
  Window message_box;
  bool verbose;
  Pixmap pixmap, mask;
  XpmAttributes attributes;
  Indicator indicators[3];
  Button buttons[3];
  int active_button;
  int active_indicator;
  int mx, my; /* Current mouse position */
  GC gc;
  Atom wm_delete, wm_protocols;
  Tooltip tooltip;
  long oss_deadline;
} App;

#endif /* __TYPES_H__ */
