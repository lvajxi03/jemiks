#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/soundcard.h>

#include "oss.h"

bool get_mixer_level(Volume *v) {
  int fd = open("/dev/mixer", O_RDWR);
  if (fd < 0) {
    perror("Cannot open /dev/mixer");
    return false;
  }
  int vol = 0;
  if (ioctl(fd, MIXER_READ(SOUND_MIXER_VOLUME), &vol) < 0) {
    perror("Cannot read volume level");
    close(fd);    
    return false;
  }
  close(fd);
  v->left = vol & 0xFF;
  v->right = (vol >> 8) & 0xFF;
  return true;  
}

bool set_mixer_level(Volume v) {
  v.left = (v.left > 100) ? 100 : v.left;
  v.left = (v.left < 0) ? 0 : v.left;
  v.right = (v.right > 100) ? 100 : v.right;
  v.right = (v.right < 0) ? 0 : v.right;
  int vol = (v.right << 8) | v.left;
  int fd = open("/dev/mixer", O_RDWR);
  if (fd < 0) {
    perror("Cannot open /dev/mixer");
    return false;
  }
  if (ioctl(fd, MIXER_WRITE(SOUND_MIXER_VOLUME), &vol) < 0) {
    perror("Cannot save volume level");
    close(fd);
    return false;
  }
  close(fd);
  return true;
}

bool get_mic_level(Volume *v) {
}

bool set_mic_level(Volume v) {
  
}
