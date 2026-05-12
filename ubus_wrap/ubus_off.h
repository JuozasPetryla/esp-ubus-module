#ifndef UBUS_OFF_H
#define UBUS_OFF_H

#include <libubox/blobmsg_json.h>

enum {
	PORT_OFF,
	PIN_OFF,
	__OFF_MAX,
};

extern const struct blobmsg_policy off_policy[__OFF_MAX];

#endif
