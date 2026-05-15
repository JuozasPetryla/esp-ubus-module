#include <libubus.h>
#include <libubox/uloop.h>

#include "ubus_wrap/ubus_wrap.h"

static const struct ubus_method esp_methods[] = {
    UBUS_METHOD("on", on_method, on_policy),
    UBUS_METHOD("off", off_method, off_policy),
    UBUS_METHOD("get", get_method, get_policy),
    UBUS_METHOD_NOARG("devices", devices),
    UBUS_METHOD("plugged_in", usb_plugged_method, usb_plugged_policy),
};

static struct ubus_object_type esp_object_type =
    UBUS_OBJECT_TYPE("esp", esp_methods);

struct ubus_object esp_object = {
    .name = "esp",
    .type = &esp_object_type,
    .methods = esp_methods,
    .n_methods = ARRAY_SIZE(esp_methods),
};

static struct ubus_context *ctx;

int main(void)
{
    int ret;

    openlog("esp-ubus-module", LOG_PID | LOG_CONS, LOG_DAEMON);

    uloop_init();

    ctx = ubus_connect(NULL);
    if (!ctx) {
        syslog(LOG_ERR, "Failed to connect to ubus");
        return 1;
    }

    ubus_add_uloop(ctx);

    ret = ubus_add_object(ctx, &esp_object);
    if (ret) {
        syslog(LOG_ERR,
               "Failed to add ubus object: %s",
               ubus_strerror(ret));

        ubus_free(ctx);
        uloop_done();
        return 1;
    }

    syslog(LOG_INFO, "ubus object registered");

    uloop_run();

    ubus_free(ctx);
    uloop_done();

    return 0;
}

