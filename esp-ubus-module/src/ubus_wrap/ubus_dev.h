#ifndef UBUS_DEV_H
#define UBUS_DEV_H

#include <libubox/blobmsg_json.h>

enum {
    USB_PRODUCT,
    __USB_PLUGGED_MAX
};

extern const struct blobmsg_policy usb_plugged_policy[__USB_PLUGGED_MAX];

#endif
