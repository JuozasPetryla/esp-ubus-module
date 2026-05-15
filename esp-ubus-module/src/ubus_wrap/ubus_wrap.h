#ifndef UBUS_WRAP_H
#define UBUS_WRAP_H

#include <syslog.h>
#include <libubus.h>
#include "libubox/blob.h"
#include "ubus_get.h"
#include "ubus_off.h"
#include "ubus_on.h"
#include "ubus_dev.h"

int on_method(struct ubus_context *ctx,
                     struct ubus_object *obj,
                     struct ubus_request_data *req,
                     const char *method,
                     struct blob_attr *msg);

int off_method(struct ubus_context *ctx,
                     struct ubus_object *obj,
                     struct ubus_request_data *req,
                     const char *method,
                     struct blob_attr *msg);

int get_method(struct ubus_context *ctx,
                     struct ubus_object *obj,
                     struct ubus_request_data *req,
                     const char *method,
                     struct blob_attr *msg);

int devices(struct ubus_context *ctx,
                       struct ubus_object *obj,
                       struct ubus_request_data *req,
                       const char *method,
                       struct blob_attr *msg);

int usb_plugged_method(struct ubus_context *ctx,
                       struct ubus_object *obj,
                       struct ubus_request_data *req,
                       const char *method,
                       struct blob_attr *msg);

#endif
