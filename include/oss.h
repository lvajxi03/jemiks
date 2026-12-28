#ifndef __OSS_H__
#define __OSS_H__

#include <stdbool.h>

typedef struct _vol {
  short left;
  short right;
} Volume;

bool get_mixer_level(Volume *v);

bool set_mixer_level(Volume v);

bool get_mic_level(Volume *v);

bool set_mic_level(Volume v);

#endif /* __OSS_H__ */
