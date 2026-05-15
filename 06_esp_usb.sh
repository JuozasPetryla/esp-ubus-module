#!/bin/sh

[ "$ACTION" = "add" ] || exit 0
[ -n "$PRODUCT" ] || exit 0

ubus call esp plugged_in  "{\"product\":\"$PRODUCT\"}" >/dev/null 2>&1

exit 0
