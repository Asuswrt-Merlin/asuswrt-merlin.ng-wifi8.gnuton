#!/bin/sh

GBUSK_CMD=gbusk.sh
GBUSD_INI_PATH=/usr/ark/gbusd.ini
ACTION=$1

help() {
    echo "Usage: $0 [ACTION]"
    echo ""
    echo "Actions:"
    echo "  start   - Start the GBUSD service"
    echo "  stop    - Stop the GBUSD service"
    echo "  status  - Check if the GBUSD service is running"
    echo "  help    - Show this help message"

    [ -n "$1" ] && { echo ""; echo "Error: $1"; return 1; } || return 0
}

status() {
    pid=$(cat $(gini get -i $GBUSD_INI_PATH -k pid_file) 2>/dev/null)
    [ -n "$pid" -a -d "/proc/$pid" ] && echo 1 || echo 0
}

start() {
    echo "Starting GBUSD..."
    [ "$(status)" = "1" ] && { echo "Service is already running."; return 0; }

    $GBUSK_CMD start || { echo "Failed to load dependency module!"; return 1; }
    gbusd -d -i "$GBUSD_INI_PATH"
    [ "$(status)" = "1" ] && { echo "Service started successfully."; return 0; }

    echo "Failed to start service!"
    return 1
}

stop() {
    echo "Stopping GBUSD..."
    [ "$(status)" = "0" ] && { echo "Service is not running."; return 0; }

    gbusd -s -i "$GBUSD_INI_PATH"
    sleep 1
    [ "$(status)" = "1" ] && { echo "Failed to stop service!"; return 1; }

    echo "Service stopped successfully."
    $GBUSK_CMD stop >/dev/null 2>&1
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
