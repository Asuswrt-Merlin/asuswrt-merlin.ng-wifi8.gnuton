#!/bin/sh

ACTION=$1
INI_FILE=/usr/ark/gmq.conf
SRV_CMD=mosquitto 

which $SRV_CMD >/dev/null 2>&1 || { echo "Error: $SRV_CMD not found!"; exit 1; }

help() {
    echo "Usage: $0 [ACTION]"
    echo ""
    echo "Actions:"
    echo "  start   - Start the GMQ service"
    echo "  stop    - Stop the GMQ service"
    echo "  status  - Check if the GMQ service is running (returns 1 if running, 0 if not)"
    echo "  help    - Show this help message"

    [ -n "$1" ] && { echo ""; echo "Error: $1"; return 1; } || return 0
}

start() {
    echo "Starting GMQ..."
    [ "$(status)" = "1" ] && { echo "Service is already running."; return 0; }

    $SRV_CMD -d -c "$INI_FILE"
    [ "$(status)" = "1" ] && { echo "Service started successfully."; return 0; }

    echo "Failed to start service!"
    return 1
}

stop() {
    echo "Stopping GMQ..."
    [ "$(status)" = "0" ] && { echo "Service is not running."; return 0; }

    pid_file=$(grep '^pid_file ' "$INI_FILE" | head -n1 | sed 's/^pid_file *//')
    if [ -n "$pid_file" ] && [ -f "$pid_file" ]; then
        pid=$(cat "$pid_file" 2>/dev/null)
        if [ -n "$pid" ] && [ -d "/proc/$pid" ]; then
            kill "$pid"
            sleep 1
            rm -f "$pid_file"
        fi
    fi
    [ "$(status)" = "1" ] && { echo "Failed to stop service!"; return 1; }

    echo "Service stopped successfully."
    return 0
}

status() {
    pid_file=$(grep '^pid_file ' "$INI_FILE" | head -n1 | sed 's/^pid_file *//')
    if [ -n "$pid_file" ] && [ -f "$pid_file" ]; then
        pid=$(cat "$pid_file" 2>/dev/null)
        [ -n "$pid" -a -d "/proc/$pid" ] && echo "1" || echo "0"
    else
        echo "0"
    fi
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
