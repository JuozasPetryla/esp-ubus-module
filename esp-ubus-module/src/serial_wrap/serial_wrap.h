#ifndef SERIAL_WRAP_H
#define SERIAL_WRAP_H

#include <string.h>
#include <libserialport.h>
#include <syslog.h>

typedef struct {
	int baudrate;
	int bits;
	int parity;
	int stop_bits;
	int flow_control;
} serial_config;

int send_data_serial_response(const char *port_name, const char *data, const serial_config *config, char *response, char *read_data);

#endif
