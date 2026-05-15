#include "ubus_wrap.h"
#include "../serial_wrap/serial_wrap.h"

#include <stdio.h>

static serial_config config = {
    .baudrate = 9600,
    .bits = 8,
    .parity = SP_PARITY_NONE,
    .stop_bits = 1,
    .flow_control = SP_FLOWCONTROL_NONE
};

const struct blobmsg_policy on_policy[__ON_MAX] = {
    [PORT_ON] = { .name = "port", .type = BLOBMSG_TYPE_STRING },
    [PIN_ON]  = { .name = "pin",  .type = BLOBMSG_TYPE_INT32 },
};

const struct blobmsg_policy off_policy[__OFF_MAX] = {
    [PORT_OFF] = { .name = "port", .type = BLOBMSG_TYPE_STRING },
    [PIN_OFF]  = { .name = "pin",  .type = BLOBMSG_TYPE_INT32 },
};

const struct blobmsg_policy get_policy[__GET_MAX] = {
    [PORT_GET] = { .name = "port",   .type = BLOBMSG_TYPE_STRING },
    [PIN_GET]  = { .name = "pin",    .type = BLOBMSG_TYPE_INT32 },
    [MODEL]    = { .name = "model",  .type = BLOBMSG_TYPE_STRING },
    [SENSOR]   = { .name = "sensor", .type = BLOBMSG_TYPE_STRING },
};

const struct blobmsg_policy usb_plugged_policy[__USB_PLUGGED_MAX] = {
    [USB_PRODUCT] = { .name = "product", .type = BLOBMSG_TYPE_STRING },
};

static int send_serial_ubus_reply(struct ubus_context *ctx,
                                  struct ubus_request_data *req,
                                  const char *port_name,
                                  const char *data)
{
    struct blob_buf b = {};
    char response[128] = {0};
    char read_data[128] = {0};

    int ret = send_data_serial_response(port_name, data, &config, response, read_data);

    blob_buf_init(&b, 0);

    blobmsg_add_string(&b, "response", response);
    blobmsg_add_string(&b, "read_data", read_data);
    blobmsg_add_string(&b, "sent", data);

    if (ret != 0) {
        blobmsg_add_string(&b, "status", "error");
        blobmsg_add_u32(&b, "code", ret);
    } else {
        blobmsg_add_string(&b, "status", "ok");
        blobmsg_add_u32(&b, "code", 0);
    }

    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);

    return UBUS_STATUS_OK;
}

static int set_pin_method_only(struct ubus_context *ctx,
                          struct ubus_request_data *req,
                          struct blob_attr *msg,
                          const struct blobmsg_policy *policy,
                          int policy_len,
                          int port_index,
                          int pin_index,
                          const char *action)
{
    struct blob_attr *tb[policy_len];

    blobmsg_parse(policy, policy_len, tb, blob_data(msg), blob_len(msg));

    if (!tb[port_index] || !tb[pin_index])
        return UBUS_STATUS_INVALID_ARGUMENT;

    const char *port_name = blobmsg_get_string(tb[port_index]);
    int pin = blobmsg_get_u32(tb[pin_index]);

    char data[128];

    snprintf(data, sizeof(data), "{\"action\":\"%s\",\"pin\":%d}\n", action, pin);

    return send_serial_ubus_reply(ctx, req, port_name, data);
}

int on_method(struct ubus_context *ctx,
              struct ubus_object *obj,
              struct ubus_request_data *req,
              const char *method,
              struct blob_attr *msg)
{
    return set_pin_method_only(ctx, req, msg, on_policy, __ON_MAX, PORT_ON, PIN_ON, "on");
}

int off_method(struct ubus_context *ctx,
               struct ubus_object *obj,
               struct ubus_request_data *req,
               const char *method,
               struct blob_attr *msg)
{
    return set_pin_method_only(ctx, req, msg, off_policy, __OFF_MAX, PORT_OFF, PIN_OFF, "off");
}

int get_method(struct ubus_context *ctx,
               struct ubus_object *obj,
               struct ubus_request_data *req,
               const char *method,
               struct blob_attr *msg)
{
    struct blob_attr *tb[__GET_MAX];

    blobmsg_parse(get_policy, __GET_MAX, tb, blob_data(msg), blob_len(msg));

    if (!tb[PORT_GET] || !tb[PIN_GET] || !tb[SENSOR] || !tb[MODEL])
        return UBUS_STATUS_INVALID_ARGUMENT;

    const char *port_name = blobmsg_get_string(tb[PORT_GET]);
    int pin = blobmsg_get_u32(tb[PIN_GET]);
    const char *sensor = blobmsg_get_string(tb[SENSOR]);
    const char *model = blobmsg_get_string(tb[MODEL]);

    char data[192];

    snprintf(data, sizeof(data), "{\"action\":\"get\",\"pin\":%d,\"sensor\":\"%s\",\"model\":\"%s\"}\n", pin, sensor, model);

    return send_serial_ubus_reply(ctx, req, port_name, data);
}

int devices(struct ubus_context *ctx,
                          struct ubus_object *obj,
                          struct ubus_request_data *req,
                          const char *method,
                          struct blob_attr *msg)
{
    struct blob_buf b = {};
    struct sp_port **ports = NULL;

    blob_buf_init(&b, 0);

    void *devices_array = blobmsg_open_array(&b, "devices");

    if (sp_list_ports(&ports) == SP_OK) {

        for (int i = 0; ports[i] != NULL; i++) {

            struct sp_port *port = ports[i];

            if (sp_get_port_transport(port) != SP_TRANSPORT_USB)
                    continue;

            const char *port_name = sp_get_port_name(port);

            int vid = -1;
            int pid = -1;

            sp_get_port_usb_vid_pid(port, &vid, &pid);

            void *table = blobmsg_open_table(&b, NULL);

            blobmsg_add_string(&b,
                               "port",
                               port_name ? port_name : "unknown");

            blobmsg_add_u32(&b, "vendor_id", vid);
            blobmsg_add_u32(&b, "product_id", pid);

            blobmsg_close_table(&b, table);
        }

        sp_free_port_list(ports);
    }

    blobmsg_close_array(&b, devices_array);

    ubus_send_reply(ctx, req, b.head);

    blob_buf_free(&b);

    return UBUS_STATUS_OK;
}

static int parse_usb_product(const char *product, int *vid, int *pid)
{
    unsigned int v;
    unsigned int p;

    if (!product || !vid || !pid)
        return -1;

    if (sscanf(product, "%x/%x", &v, &p) != 2)
        return -1;

    if (v > 0xffff || p > 0xffff)
        return -1;

    *vid = (int)v;
    *pid = (int)p;

    return 0;
}

static int is_esp_usb_device(int vid, int pid)
{
    static const struct {
        int vid;
        int pid;
    } esp_usb_ids[] = {
        { 0x10c4, 0xea60 },
    };

    for (size_t i = 0; i < sizeof(esp_usb_ids) / sizeof(esp_usb_ids[0]); i++) {
        if (esp_usb_ids[i].vid == vid && esp_usb_ids[i].pid == pid)
            return 1;
    }

    return 0;
}

int usb_plugged_method(struct ubus_context *ctx,
                       struct ubus_object *obj,
                       struct ubus_request_data *req,
                       const char *method,
                       struct blob_attr *msg)
{
    struct blob_attr *tb[__USB_PLUGGED_MAX];
    struct blob_buf b = {};

    blobmsg_parse(usb_plugged_policy,
                  __USB_PLUGGED_MAX,
                  tb,
                  blob_data(msg),
                  blob_len(msg));

    if (!tb[USB_PRODUCT])
        return UBUS_STATUS_INVALID_ARGUMENT;

    const char *product = blobmsg_get_string(tb[USB_PRODUCT]);

    int vid = -1;
    int pid = -1;

    if (parse_usb_product(product, &vid, &pid) != 0)
        return UBUS_STATUS_INVALID_ARGUMENT;

    int is_esp = is_esp_usb_device(vid, pid);

    if (is_esp) {
        syslog(LOG_NOTICE,
               "ESP USB device connected: VID=%04x PID=%04x",
               vid,
               pid);
    }

    blob_buf_init(&b, 0);

    blobmsg_add_string(&b, "status", "ok");
    blobmsg_add_u32(&b, "is_esp", is_esp);
    blobmsg_add_u32(&b, "vendor_id", vid);
    blobmsg_add_u32(&b, "product_id", pid);

    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);

    return UBUS_STATUS_OK;
}
