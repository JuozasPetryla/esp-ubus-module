#include "serial_wrap.h"
#include <stdio.h>
#include <json-c/json.h>

int write_data_serial(struct sp_port *port, const char *data);
int read_data_serial(struct sp_port *port, char *response, char *data);
int parse_serial_response(const char *buffer, int *rc, char *response, size_t response_size, char *data, size_t data_size);

int send_data_serial_response(const char *port_name, const char *data, const serial_config *config, char *response, char *read_data)
{
	int ret = 0;
	struct sp_port *port = NULL;

	ret = sp_get_port_by_name(port_name, &port);
	if (ret != SP_OK) {
		syslog(LOG_ERR, "Port %s not found; error %d", port_name, ret);
		return ret;
	}

	ret = sp_open(port, SP_MODE_READ_WRITE);
	if (ret != SP_OK) {
		syslog(LOG_ERR, "Cannot open port %s; error %d", port_name, ret);
	    	goto cleanup;
	}

	sp_set_baudrate(port, config->baudrate);
	sp_set_bits(port, config->bits);
	sp_set_parity(port, config->parity);
	sp_set_stopbits(port, config->stop_bits);
	sp_set_flowcontrol(port, config->flow_control);

	ret = write_data_serial(port, data);
	if (ret != 0)
		goto cleanup;

	ret = read_data_serial(port, response, read_data);
	if (ret != 0)
		goto cleanup;
cleanup:
	if (port) {
		sp_close(port);
		sp_free_port(port);
	}

	return ret;
}

int write_data_serial(struct sp_port *port, const char *data)
{
	int bytes_written = sp_blocking_write(port, data, strlen(data), 1000);

	if (bytes_written < 0) {
		syslog(LOG_ERR, "Failed to write");
		return 1;
	}

	syslog(LOG_INFO, "Written %d bytes", bytes_written);

	return 0;
}

int read_data_serial(struct sp_port *port, char *response, char *data)
{
	int ret = 0;

	char buffer[256];

	int received = sp_blocking_read(port, buffer, sizeof(buffer) - 1, 2000);

	if (received < 0) {
		syslog(LOG_ERR, "Read failed");
	} else if (received == 0) {
		syslog(LOG_ERR, "Timeout/no data");
	} else {
		buffer[received] = '\0';

		int rc = 0;

		if (parse_serial_response(buffer, &rc, response, 128, data, 128) == 0) {
		    syslog(LOG_INFO, "Parsed: rc=%d response=%s", rc, response);
		    ret = rc;
		} else {
		    syslog(LOG_ERR, "Failed to parse response: %s", buffer);
		    ret = -1;
		}
	}

	return ret;
}

int parse_serial_response(const char *buffer, int *rc, char *response, size_t response_size, char *data, size_t data_size)
{
	struct json_object *root = NULL;
	struct json_object *rc_obj = NULL;
	struct json_object *msg_obj = NULL;
	struct json_object *data_obj = NULL;

	response[0] = '\0';
	data[0] = '\0';

	root = json_tokener_parse(buffer);
	if (!root) {
		snprintf(response, response_size, "Invalid JSON");
		return -1;
	}

	if (!json_object_object_get_ex(root, "rc", &rc_obj)) {
		snprintf(response, response_size, "Missing rc");
		json_object_put(root);
		return -1;
	}

	*rc = json_object_get_int(rc_obj);

	if (json_object_object_get_ex(root, "msg", &msg_obj)) {
		snprintf(response, response_size, "%s", json_object_get_string(msg_obj));
	}

	if (json_object_object_get_ex(root, "data", &data_obj)) {
		snprintf(data, data_size, "%s", json_object_to_json_string(data_obj));
	}

	json_object_put(root);
	return 0;
}
