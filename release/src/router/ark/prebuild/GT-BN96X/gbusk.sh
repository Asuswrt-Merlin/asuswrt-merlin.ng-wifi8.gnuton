#!/bin/sh

ACTION=$1
KLIB_DIR=/usr/ark
GBUS_PATH="$KLIB_DIR/gbus.ko"

which "gtools.sh" >/dev/null 2>&1 || { echo "Error: gtools.sh is not installed."; exit 1; }

help() {
    echo "Usage: $0 [ACTION]"
    echo ""
    echo "Actions:"
    echo "  start   - Load the GBUS kernel module"
    echo "  stop    - Unload the GBUS kernel module"
    echo "  status  - Check if the GBUS kernel module is loaded"
    echo "  help    - Show this help message"

    [ -n "$1" ] && { echo ""; echo "Error: $1"; return 1; } || return 0
}

status() {
    grep -q "^gbus" /proc/modules && echo "1" || echo "0"
}

start() {
    echo "Loading GBUS kernel module..."
    [ "$(status)" = "1" ] && { echo "Module is already loaded."; return 0; }

    gtools.sh start || { echo "Failed to load dependency module!"; return 1; }
    insmod "$GBUS_PATH" 2>/dev/null
    [ "$(status)" = "1" ] && { echo "Module loaded successfully."; return 0; }

    echo "Failed to load module!"
    return 1
}

stop() {
    echo "Unloading GBUS kernel module..."
    [ "$(status)" = "0" ] && { echo "Module is not loaded."; return 0; }

    rmmod gbus
    [ "$(status)" = "1" ] && { echo "Failed to unload module!"; return 1; }

    gtools.sh stop >/dev/null 2>&1
    echo "Module unloaded successfully."
    return 0
}

case $ACTION in
    start|stop|status|help)
        $ACTION
        ;;
    *)
        help "invalid action $ACTION"
        ;;
esac
exit $?
