#include "app.h"

#include "jemiks.xpm"

struct _app *create_app(int argc, char **argv) {
  struct _app *app = (struct _app *)malloc(sizeof(struct _app));
  if (app != NULL) {
    app->display = XOpenDisplay(NULL);
    if (app->display) {
      app->screen = DefaultScreen(app->display);
      app->root = RootWindow(app->display, app->screen);
      XSetWindowAttributes attr;
      attr.background_pixel = BlackPixel(app->display,
					 app->screen);
      attr.border_pixel = BlackPixel(app->display,
				     app->screen);
      attr.event_mask = ExposureMask | ButtonPressMask | StructureNotifyMask;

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
				       CWBackPixel | CWBorderPixel | CWEventMask,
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
				       CWBackPixel | CWBorderPixel | CWEventMask,
				       &attr);
      XSetWindowBackgroundPixmap(
				 app->display,
				 app->icon_window,
				 ParentRelative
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

      // Class hints
      XClassHint *class_hint = XAllocClassHint();
      class_hint->res_name = APP_NAME;
      class_hint->res_class = "DockApp";
      XSetClassHint(app->display,
		    app->main_window,
		    class_hint);
      XFree(class_hint);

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
      return app;
    }
  }
  return NULL;
}

void free_app(struct _app *app) {
  if (app != NULL) {
  }
}
