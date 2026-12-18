#!/bin/sh

CONF_PATH=/usr/ark/gst.ini
ACTION=$1

help() {
    echo "Usage: $0 [ACTION]"
    echo ""
    echo "Actions:"
    echo "  status  - Check GST status"
    echo "  start   - Start GST"
    echo "  stop    - Stop GST"
    echo "  get     - Get GST information"
    echo "  help    - Show this help message"

    [ -n "$1" ] && { echo ""; echo "Error: $1"; return 1; } || return 0
}

status() {
    pid=$(cat $(gini get -i $CONF_PATH -k pid_file) 2>/dev/null)
    [ -n "$pid" -a -d "/proc/$pid" ] && echo 1 || echo 0
}

start() {
    echo "Starting GST..."
    [ "$(status)" = "1" ] && { echo "Service is already running."; return 0; }

    gst start -d -i "$CONF_PATH"
    [ "$(status)" = "1" ] && { echo "Service started successfully."; return 0; }

    echo "Failed to start service!"
    return 1
}

stop() {
    echo "Stopping GST..."
    [ "$(status)" = "0" ] && { echo "Service is not running."; return 0; }

    gst stop -i "$CONF_PATH"
    sleep 1
    [ "$(status)" = "1" ] && { echo "Failed to stop service!"; return 1; }
}

get() {
    [ "$(status)" = "0" ] && { echo "Service is not running."; return 1; }
    gst get -i "$CONF_PATH" -g "$1"
}

case $ACTION in
    start|stop|status|help)
        $ACTION
        ;;
    get)
        get "${2:-host}"
        ;;
    *)
        help "invalid action $ACTION"
        ;;
esac
exit $?