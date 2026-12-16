#!/bin/sh

ACTION=$1
KLIB_DIR=/usr/ark
GTOOLS_PATH="$KLIB_DIR/gtools.ko"

help() {
    echo "Usage: $0 [ACTION]"
    echo ""
    echo "Actions:"
    echo "  start   - Load the GTOOLS kernel module"
    echo "  stop    - Unload the GTOOLS kernel module"
    echo "  status  - Check if the GTOOLS kernel module is loaded"
    echo "  help    - Show this help message"

    [ -n "$1" ] && { echo ""; echo "Error: $1"; return 1; } || return 0
}

status() {
    grep -q "^gtools" /proc/modules && echo "1" || echo "0"
}

start() {
    echo "Loading GTOOLS..."
    [ "$(status)" = "1" ] && { echo "Module is already loaded."; return 0; }

    insmod "$GTOOLS_PATH"
    [ "$(status)" = "1" ] && { echo "Module loaded successfully."; return 0; }

    echo "Failed to load module!"
    return 1
}

stop() {
    echo "Unloading GTOOLS..."
    [ "$(status)" = "0" ] && { echo "Module is not loaded."; return 0; }

    rmmod gtools
    [ "$(status)" = "1" ] && { echo "Failed to unload module!"; return 1; }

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