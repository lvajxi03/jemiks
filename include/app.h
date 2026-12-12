#ifndef __SETUP_H__
#define __SETUP_H__

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <stdlib.h>
#include "types.h"
#include "const.h"

struct _app *create_app(int argc, char **argv);

void free_app(struct _app *app);

#endif /* __SETUP_H__ */
