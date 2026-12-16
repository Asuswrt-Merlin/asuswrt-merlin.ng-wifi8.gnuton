#!/bin/sh

ACTION=$1
CONF_PATH=/usr/ark/gloger.ini

help() {
    echo "Usage: $0 [ACTION]"
    echo ""
    echo "Actions:"
    echo "  start   - Start the GLOGER service"
    echo "  stop    - Stop the GLOGER service"
    echo "  status  - Check if the GLOGER service is running (returns 1 if running, 0 if not)"
    echo "  help    - Show this help message"

    [ -n "$1" ] && { echo ""; echo "Error: $1"; return 1; } || return 0
}

status() {
    pid=$(cat $(gini get -i $CONF_PATH -k pid_file) 2>/dev/null)
    [ -n "$pid" -a -d "/proc/$pid" ] && echo 1 || echo 0
}

start() {
    echo "Starting GLOGER..."
    [ "$(status)" = "1" ] && { echo "Service is already running."; return 0; }

    gloger -d -i "$CONF_PATH" 
    [ "$(status)" = "1" ] && { echo "Service started successfully."; return 0; }

    echo "Failed to start service!"
    return 1
}

stop() {
    echo "Stopping GLOGER..."
    [ "$(status)" = "0" ] && { echo "Service is not running."; return 0; }

    gloger -s -i "$CONF_PATH"
    sleep 1
    [ "$(status)" = "1" ] && { echo "Failed to stop service!"; return 1; }

    echo "Service stopped successfully."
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