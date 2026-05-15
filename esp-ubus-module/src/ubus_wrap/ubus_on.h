#ifndef UBUS_ON_H
#define UBUS_ON_H

#include <libubox/blobmsg_json.h>

enum {
	PORT_ON,
	PIN_ON,
	__ON_MAX,
};

extern const struct blobmsg_policy on_policy[__ON_MAX];

#endif
