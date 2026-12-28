#ifndef __SETUP_H__
#define __SETUP_H__

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <stdlib.h>
#include "types.h"
#include "const.h"

App *create_app(int argc, char **argv);

void free_app(App *app);

void on_event(App *app, XEvent *event);

void on_mouse_enter(App *app,int x, int y,  int rx, int ry);

void on_mouse_leave(App *app);

void on_mouse_move(App *app, int x, int y, int rx, int ry);

void on_mouse_press(App *app, int button);

void on_paint(App *app);

void repaint(App *app);

bool on_oss_refresh(App *app);

#endif /* __SETUP_H__ */
