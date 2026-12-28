/* Here be dragons */
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <stdbool.h>
#include <string.h>
#include <poll.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/xpm.h>
#include <errno.h>

#include "types.h"
#include "const.h"
#include "app.h"
#include "tooltip.h"
#include "utils.h"

#define APP_NAME "jemiks"
#define APP_CLASS "DockApp"
#define TOOLTIP_TIMEOUT 2000
#define OSS_TIMEOUT 333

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

    struct pollfd pfd = {
      .fd = ConnectionNumber(app->display),
      .events = POLLIN
    };

    app->oss_deadline = now_ms();
    app->tooltip.deadline = 0;

    XEvent ev;
    while(app->running) {
      int64_t now = now_ms();

      if (app->tooltip.deadline != 0 && \
	  now >= app->tooltip.deadline) {
	tooltip_hide(app);
	app->tooltip.deadline = 0;
      }
      if (now >= app->oss_deadline) {
	if (on_oss_refresh(app)) {
	  on_paint(app);
	}
      }

      if (XPending(app->display) > 0) {
	XNextEvent(app->display, &ev);
	on_event(app, &ev);
	continue;
      }
      int64_t deadline = app->oss_deadline;

      if (app->tooltip.deadline != 0 &&
	  app->tooltip.deadline < deadline) {
	deadline = app->tooltip.deadline;
      }

      int64_t remaining = deadline - now_ms();
      int timeout = remaining > 0 ? (int)remaining : 0;
	int result = poll(&pfd, 1, timeout);

	if (result < 0) {
	    if (errno == EINTR)
		continue;

	    perror("poll");
	    break;
	}

	if (result > 0 &&
	    (pfd.revents & (POLLERR | POLLHUP | POLLNVAL))) {
	    break;
	}
    }
    return EXIT_SUCCESS;
  } else {
    printf("Error initializing application\n");
  }
  return EXIT_FAILURE;
}
