# Tuya Daemon

This is the tuya daemon application

## Setup

- `git clone http://84.15.161.187/juopet/tuya-daemon.git`
- `cd tuya-daemon`
- `make`

## Usage

### Prerequesites

You need to follow the guide tuya IoT cloud guide and setup a tuya product, using tuya sdk, to use this daemon app.
You can find the guide here --> [Tuya SDK Github](https://github.com/tuya/tuya-iot-core-sdk)

### Run normally

- `./build/tuyad -p {productId} -d {deviceId} -s {deviceSecret}`

### Run as daemon

- `./build/tuyad -p {productId} -d {deviceId} -s {deviceSecret} -D`
