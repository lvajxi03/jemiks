#include <stdlib.h>
#include "msgbox.h"

MessageBox *message_box(App *app, const char *msg, const char *title, MessageType mt, MessageButtons mb) {
  if ((app != NULL) && (msg != NULL) && (title != NULL)) {
    MessageBox *mb = (MessageBox *)malloc(sizeof(MessageBox));    
    int dw = DisplayWidth(app->display, app->screen);
    int dh = DisplayHeight(app->display, app->screen);
  }
  return NULL;
}

