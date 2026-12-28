#include <X11/Xft/Xft.h>
#include <stdio.h>
#include <string.h>
#include "app.h"
#include "rect.h"
#include "tooltip.h"
#include "jemiks.xpm"

const char *button_labels_on[3] = {
  "Press to mute output",
  "Press to mute input",
  "Press to lock balance"
};

const char *button_labels_off[3] = {
  "Press to unmute output",
  "Press to unmute input",
  "Press to unlock balance"
};

const char *indicator_labels[3] = {
  "Output volume",
  "Input volume",
  "Balance"
};

struct _app *create_app(int argc, char **argv) {
  struct _app *app = (struct _app *)malloc(sizeof(struct _app));
  if (app != NULL) {
    app->display = XOpenDisplay(NULL);
    if (app->display) {
      // Strawberry Fields, forever:
      app->running = true;
      app->screen = DefaultScreen(app->display);
      app->visual = DefaultVisual(app->display, app->screen);
      app->cmap = DefaultColormap(app->display, app->screen);
      app->root = RootWindow(app->display, app->screen);
      XSetWindowAttributes attr;
      attr.background_pixmap = ParentRelative;
      attr.border_pixel = BlackPixel(app->display,
                                     app->screen);
      attr.event_mask = ExposureMask | ButtonPressMask | StructureNotifyMask | PointerMotionMask | EnterWindowMask | LeaveWindowMask;

      app->main_window = XCreateWindow(app->display,
                                       app->root,
                                       0,
                                       0,
                                       DOCKAPP_SIZE,
                                       DOCKAPP_SIZE,
                                       0,
                                       CopyFromParent,
                                       InputOutput,
                                       CopyFromParent,
                                       CWBackPixmap | CWBorderPixel | CWEventMask,
                                       &attr);
      app->icon_window = XCreateWindow(app->display,
                                       app->root,
                                       0,
                                       0,
                                       DOCKAPP_SIZE,
                                       DOCKAPP_SIZE,
                                       0,
                                       CopyFromParent,
                                       InputOutput,
                                       CopyFromParent,
                                       CWBackPixmap | CWBorderPixel | CWEventMask,
                                       &attr);
      app->tooltip.visible = false;
      tooltip_create(app);
      XSetWindowBackgroundPixmap(
                                 app->display,
                                 app->icon_window,
                                 ParentRelative
                                );

      XSetWindowBackground(
                           app->display,
                           app->main_window,
                           0xC0C0C0
                          );
      // WM Hints
      XWMHints *wm_hints = XAllocWMHints();
      wm_hints->initial_state = WithdrawnState;
      wm_hints->icon_window = app->icon_window;
      wm_hints->icon_x = 0;
      wm_hints->icon_y = 0;
      wm_hints->window_group = app->main_window;
      wm_hints->flags = StateHint | IconWindowHint | IconPositionHint | WindowGroupHint;
      XSetWMHints(app->display,
                  app->main_window,
                  wm_hints);
      XFree(wm_hints);

      XSizeHints hints = {0};

      hints.flags = PMinSize | PMaxSize | PSize;

      hints.width = DOCKAPP_SIZE;
      hints.height = DOCKAPP_SIZE;

      hints.min_width = DOCKAPP_SIZE;
      hints.min_height = DOCKAPP_SIZE;

      hints.max_width = DOCKAPP_SIZE;
      hints.max_height = DOCKAPP_SIZE;

      XSetWMNormalHints(
                        app->display,
                        app->main_window,
                        &hints
                       );

      XStoreName(
                 app->display,
                 app->main_window,
                 "Jemiks"
                );

      // Class hints
      XClassHint *class_hint = XAllocClassHint();
      class_hint->res_name = APP_NAME;
      class_hint->res_class = "DockApp";
      XSetClassHint(app->display,
                    app->main_window,
                    class_hint);
      XFree(class_hint);

      // Obvious atoms: DELETE
      app->wm_delete = XInternAtom(app->display, "WM_DELETE_WINDOW", False);
      app->wm_protocols = XInternAtom(app->display, "WM_PROTOCOLS", False);
      XSetWMProtocols(app->display, app->main_window, &app->wm_delete, 1);

      // Commandline set for WMaker
      XSetCommand(app->display,
                  app->main_window,
                  argv,
                  argc);
      app->attributes.valuemask = 0;
      int status = XpmCreatePixmapFromData(app->display,
                                           app->main_window,
                                           jemiks_xpm,
                                           &app->pixmap,
                                           &app->mask,
                                           &app->attributes);
      app->gc = XCreateGC(app->display, app->icon_window, 0, NULL);

      app->active_button = -1;
      app->active_indicator = -1;
      // Internals
      app->buttons[0].r.top.x = 0;
      app->buttons[0].r.top.y = 35;
      app->buttons[0].r.bottom.x = 14;
      app->buttons[0].r.bottom.y = 50;

      app->buttons[1].r.top.x = 18;
      app->buttons[1].r.top.y = 35;
      app->buttons[1].r.bottom.x = 32;
      app->buttons[1].r.bottom.y = 50;

      app->buttons[2].r.top.x = 36;
      app->buttons[2].r.top.y = 35;
      app->buttons[2].r.bottom.x = 50;
      app->buttons[2].r.bottom.y = 50;

      app->indicators[0].r.top.x = 0;
      app->indicators[0].r.top.y = 0;
      app->indicators[0].r.bottom.x = 14;
      app->indicators[0].r.bottom.y = 31;
      app->indicators[0].value = 50;
      app->indicators[0].type = IND_VALUE;

      app->indicators[1].r.top.x = 18;
      app->indicators[1].r.top.y = 0;
      app->indicators[1].r.bottom.x = 32;
      app->indicators[1].r.bottom.y = 31;
      app->indicators[1].value = 50;
      app->indicators[1].type = IND_VALUE;

      app->indicators[2].r.top.x = 36;
      app->indicators[2].r.top.y = 0;
      app->indicators[2].r.bottom.x = 50;
      app->indicators[2].r.bottom.y = 31;
      app->indicators[2].value = 50;
      app->indicators[2].type = IND_POSITION;

      return app;
    }
  }
  return NULL;
}

void free_app(struct _app *app) {
  if (app != NULL) {
    // TODO: free tooltip fields first
    // TODO: free rest or fields
  }
}

void on_event(App *app, XEvent *event) {
  switch(event->type) {
  case Expose:
    on_paint(app);
    break;
  case EnterNotify:
    on_mouse_enter(app,
                   event->xcrossing.x,
                   event->xcrossing.y,
                   event->xcrossing.x_root,
                   event->xcrossing.y_root);
    break;
  case LeaveNotify:
    on_mouse_leave(app);
    break;
  case MotionNotify:
    on_mouse_move(app,
                  event->xmotion.x,
                  event->xmotion.y,
                  event->xmotion.x_root,
                  event->xmotion.y_root);
    break;
  case ButtonPress:
    on_mouse_press(app,
                   event->xbutton.button);
    break;
  case ClientMessage:
    if ((event->xclient.window == app->main_window) && \
        (event->xclient.message_type == app->wm_protocols) && \
        ((Atom)event->xclient.data.l[0] == app->wm_delete)) {
      app->running = false;
    }
    break;
  }
}

void on_mouse_enter(App *app,int x, int y, int rx, int ry) {
  if (app != NULL) {
    app->mx = x;
    app->my = y;
    app->tooltip.x = rx;
    app->tooltip.y = ry;
    printf("Entered. x=%d, y=%d\n", x, y);
    tooltip_show(app);
  }
}

void on_mouse_leave(App *app) {
  if (app != NULL) {
    app->mx = -1;
    app->my = -1;
    app->active_button = -1;
    app->active_indicator = -1;
    printf("Left.\n");
    tooltip_hide(app);
  }
}

void on_mouse_move(App *app, int x, int y, int rx, int ry) {
  char bufor[255] = {0};
  if (app != NULL) {
    app->mx = x;
    app->my = y;
    app->tooltip.x = rx;
    app->tooltip.y = ry;
    bool have_button = false;
    bool have_indicator = false;
    for (int i = 0; i < 3; i++) {
      if (contains(app->buttons[i].r, x, y)) {
        have_button = true;
        if (app->active_button != i) {
          printf("Have button %d!\n", i);
          app->active_button = i;
          snprintf(bufor, sizeof(bufor), "%s", button_labels_on[i]);
          tooltip_set_text(app, bufor);
          tooltip_show(app);
        }
      }
    }
    if (!have_button) {
      if (app->active_button > -1) {
        app->active_button = -1;
        printf("No buttons active.\n");
        tooltip_hide(app);
      }
    }
    for (int i = 0; i < 3; i++) {
      if (contains(app->indicators[i].r, x, y)) {
        have_indicator = true;
        if (app->active_indicator != i) {
          printf("Have indicator %d!\n", i);
          app->active_indicator = i;
          snprintf(bufor,
                   sizeof(bufor),
                   "%s: %d%%",
                   indicator_labels[app->active_indicator],
                  app->indicators[app->active_indicator].value);
          tooltip_set_text(app, bufor);
          tooltip_show(app);
        }
      }
    }
    if (!have_indicator) {
      if (app->active_indicator > -1) {
        app->active_indicator = -1;
        printf("No indicators active.\n");
        tooltip_hide(app);
      }
    }
  }
}

void on_mouse_press(App *app, int button) {
  if (app != NULL) {
    char buffer[256] = {0};
    switch (button) {
    case 1:
      break;
    case 2:
      break;
    case 3:
      break;
    case Button4:
      if (app->active_indicator > -1) {
        if (app->indicators[app->active_indicator].value < 100) {
          app->indicators[app->active_indicator].value += 2;
          app->indicators[app->active_indicator].value = (app->indicators[app->active_indicator].value > 100) ? 100 : app->indicators[app->active_indicator].value;
          snprintf(buffer, sizeof(buffer), "Increasing %s to %d%%", indicator_labels[app->active_indicator], app->indicators[app->active_indicator].value);
          tooltip_set_text(app, buffer);
          repaint(app);
        }
      }
      break;
    case Button5:
      if (app->active_indicator > -1) {
        if (app->indicators[app->active_indicator].value > 0) {
          if (app->indicators[app->active_indicator].value > 2) {
            app->indicators[app->active_indicator].value -= 2;
          } else {
            app->indicators[app->active_indicator].value = 0;
          }
          snprintf(buffer, sizeof(buffer), "Decreasing %s to %d%%", indicator_labels[app->active_indicator], app->indicators[app->active_indicator].value);
          tooltip_set_text(app, buffer);
          repaint(app);
        }
      }
      break;
    case 6:
      printf("Rolka w lewo!\n");
      break;
    case 7:
      printf("Rolka w prawo!\n");
      break;
    default:
      break;
    }
  }
}

void on_paint(App *app) {
  if (app != NULL) {

    /* For future reference, if needed: */
    XClearWindow(app->display, app->main_window);
    XClearWindow(app->display, app->icon_window);

    if (app->mask != None) {
      XSetClipMask(app->display, app->gc, app->mask);
      XSetClipOrigin(app->display, app->gc, 0, 0);
    }
    XCopyArea(app->display, app->pixmap,
              app->main_window, app->gc,
              0, 0, app->attributes.width,
              app->attributes.height,
              0, 0);
    XCopyArea(app->display, app->pixmap,
              app->icon_window, app->gc,
              0, 0, app->attributes.width,
              app->attributes.height,
              0, 0);

    tooltip_paint(app);

    if (app->mask != None) {
      XSetClipMask(app->display, app->gc, None);
      XSetClipOrigin(app->display, app->gc, 0, 0);
    }

    /* XSetFillStyle(app->display, app->gc, FillSolid); */
    for (int i = 0; i < 3; i++) {
      Indicator ind = app->indicators[i];
      int color = 0xa1ca80;
      if (ind.value > 80) {
        color = 0xca8080;
      } else if (ind.value > 70) {
        color = 0xcaad80;
      } else if (ind.value > 50) {
        color = 0xc4ca80;
      }

      float rv = ind.value * 0.3;
      int h = (int)rv;
      switch (ind.type) {
      case IND_VALUE:
        XSetForeground(app->display, app->gc, color);
        XFillRectangle(app->display, app->icon_window, app->gc, ind.r.top.x+1, 31-h, 13, h);
        XFillRectangle(app->display, app->main_window, app->gc, ind.r.top.x+1, 31-h, 13, h);
        break;
      case IND_POSITION:
        XSetForeground(app->display, app->gc, 0x80bfca);
        if (h == 30) {
          XFillRectangle(app->display, app->icon_window, app->gc, ind.r.top.x+1, 1, 13, 3);
          XFillRectangle(app->display, app->main_window, app->gc, ind.r.top.x+1, 1, 13, 3);
        } else if (h <=2) {
          XFillRectangle(app->display, app->icon_window, app->gc, ind.r.top.x+1, 27, 13, 3);
          XFillRectangle(app->display, app->main_window, app->gc, ind.r.top.x+1, 27, 13, 3);
        } else {
          XFillRectangle(app->display, app->icon_window, app->gc, ind.r.top.x+1, 30-h, 13, 3);
          XFillRectangle(app->display, app->main_window, app->gc, ind.r.top.x+1, 30-h, 13, 3);
        }
        break;
      default:
        break;
      }
    }
    XFlush(app->display);
  }
}

void repaint(App *app) {
  if (app != NULL) {
    XEvent exppp;
    memset(&exppp, 0, sizeof(exppp));

    exppp.type = Expose;
    exppp.xexpose.window = app->icon_window;
    exppp.xexpose.x = 0;
    exppp.xexpose.y = 0;
    exppp.xexpose.width = DOCKAPP_SIZE;
    exppp.xexpose.height = DOCKAPP_SIZE;

    XSendEvent(app->display, app->icon_window, False, ExposureMask, &exppp);
    XFlush(app->display);
  }
}
