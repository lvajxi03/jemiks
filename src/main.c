/* Here be dragons */
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <stdbool.h>
#include <string.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/xpm.h>

#include "types.h"
#include "const.h"
#include "app.h"

#define APP_NAME "jemiks"
#define APP_CLASS "DockApp"

int main(int argc, char **argv) {
  int opt;
  int verbose = 0;
  int dock = true;
  const char *config = NULL;

  static const struct option options[] = {
    {"help",    no_argument,       NULL, 'h'},
    {"verbose", no_argument,       NULL, 'v'},
    {"config",  required_argument, NULL, 'c'},
    {"version", no_argument,       NULL, 'V'},
    {"no-dock", no_argument,       NULL, 'n'},
    {NULL,      0,                 NULL,  0 }
  };

  while ((opt = getopt_long(argc, argv, "hvc:Vn",
                            options, NULL)) != -1) {
    switch (opt) {
    case 'h':
      printf("Usage: %s [OPTIONS]\n", argv[0]);
      printf("  -h, --help         Show help\n");
      printf("  -v, --verbose      Increase verbosity\n");
      printf("  -c, --config FILE  Configuration file\n");
      printf("  -n, --no-dock      Don't act like WindowMaker dockapp\n");      printf("  -V, --version      Show version\n");
      return EXIT_SUCCESS;

    case 'v':
      verbose++;
      break;

    case 'c':
      config = optarg;
      break;

    case 'V':
      puts("program 0.1.0");
      return EXIT_SUCCESS;

    case 'n':
      dock = false;
      if (!dock) {
        printf("Running as standalone app\n");
      }
      break;
    default:
      return EXIT_FAILURE;
    }
  }

  if (config != NULL) {
    if (verbose) {
      printf("Using config: %s\n", config);
    }
  }

  App *app = create_app(argc, argv);
  if (app) {
    XMapWindow(app->display, app->main_window);
    bool running = true;
    if (app) {
      XEvent ev;
      while(running) {
        XNextEvent(app->display, &ev);
        switch (ev.type) {
        case Expose:
	  on_paint(app);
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
          if (app->mask != None) {
            XSetClipMask(app->display, app->gc, None);
          }
          break;
        case EnterNotify:
          on_mouse_enter(app, ev.xcrossing.x,
                   ev.xcrossing.y);
          break;
        case LeaveNotify:
          on_mouse_leave(app);
          break;
        case MotionNotify:
          on_mouse_move(app, ev.xmotion.x,
                   ev.xmotion.y);
	  break;
        case ButtonPress:
	  on_mouse_press(app, ev.xbutton.button);
          break;
        }
      }
    }
    return EXIT_SUCCESS;
  } else {
    printf("Error initializing application\n");
  }
  return EXIT_FAILURE;
}
