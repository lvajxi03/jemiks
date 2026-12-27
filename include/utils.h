#ifndef __UTILS_H__
#define __UTILS_H__

#include <time.h>
#include "types.h"

unsigned long get_color(App *a, const char *name,
			       unsigned long fallback);

long now_ms(void);

#endif /* __UTILS_H__ */
