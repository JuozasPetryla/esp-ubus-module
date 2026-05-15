#ifndef UBUS_GET_H
#define UBUS_GET_H

#include <libubox/blobmsg_json.h>

enum {
	PORT_GET,
	PIN_GET,
	MODEL,
	SENSOR,
	__GET_MAX,
};

extern const struct blobmsg_policy get_policy[__GET_MAX];

#endif
