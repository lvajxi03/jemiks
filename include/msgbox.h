#ifndef __MSG_BOX_H__
#define __MSG_BOX_H__

#include "types.h"

MessageBox *message_box(App *app, const char *msg, const char *title, MessageType mt, MessageButtons mb);

#endif /* __MSG_BOX_H__ */
