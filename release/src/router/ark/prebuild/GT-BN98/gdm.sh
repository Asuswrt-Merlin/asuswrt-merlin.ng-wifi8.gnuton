#!/bin/sh

GDM_CMD=gdm
GDM_INI_PATH=/usr/ark/gdm.ini
MQTT_PUB=mosquitto_pub
MQTT_HOST="127.0.0.1"
MQTT_PORT=3881
ACTION=$1

help() {
    echo "Usage: $0 [ACTION] ..."
    echo ""
    echo "Actions:"
    echo "  start             - Start the GDM service"
    echo "  stop              - Stop the GDM service"
    echo "  status            - Show the status of the GDM service"
    echo "  get <output file> - Get GDM information"
    echo "  setname <host id> <username> - Set the name for a host"
    echo "  delname <host id> - Delete the name for a host"
    echo "  setwan <WANs>     - Set WAN interfaces (comma-separated)"
    echo "  getitfs           - Get interface information"
    echo "  help              - Show this help message"

    [ -n "$1" ] && { echo ""; echo "Error: $1"; return 1; } || return 0
}

status() {
    pid=$(cat $(gini get -i $GDM_INI_PATH -k pid_file) 2>/dev/null)
    [ -n "$pid" -a -d "/proc/$pid" ] && echo 1 || echo 0
}

start() {
    echo "Starting GDM..."
    [ "$(status)" = "1" ] && { echo "Service is already running."; return 0; }

    $GDM_CMD -d
    [ "$(status)" = "1" ] && { echo "Service started successfully."; return 0; }

    echo "Failed to start service!"
    return 1
}

stop() {
    echo "Stopping GDM..."
    [ "$(status)" = "0" ] && { echo "Service is not running."; return 0; }

    $GDM_CMD --stop
    i=1
    while [ $i -le 30 ]; do
        [ "$(status)" = "0" ] && { echo "Service stopped successfully."; return 0; }
        sleep 1
        i=$((i + 1))
    done
    echo "Failed to stop service!"
    return 1
}

get() {
    if [ -n "$1" ]; then
        OPTIONS="$OPTIONS -O $1"
    fi

    $GDM_CMD -A get $OPTIONS
}

setname() {
    [ -z "$1" ] || [ -z "$2" ] && { help "Host ID and username are required for set action."; return 1; }
    $GDM_CMD -A set -H "$1" -U "$2"
}

delname() {
    [ -z "$1" ] && { help "Host ID is required for del action."; return 1; }
    $GDM_CMD -A set -H "$1" -U ''
}

query() {
    [ -z "$1" ] && { help "Host ID or NIC ID is required for query action."; return 1; }
    $GDM_CMD -A query -H "$1"
}

cmd() {
    [ "$(status)" = "0" ] && { help "Module is not loaded. Cannot send command."; return 1; }
    [ $# -lt 1 ] && { help "At least method is required for do command."; return 1; }

    ctlcmd=$1
    shift
    $GDM_CMD -A srvctl -C $ctlcmd -P "$*"
}

case $ACTION in
    start|stop|status|help)
        $ACTION
        ;;
    get|delname|query)
        $ACTION "$2"
        ;;
    setname)
        setname "$2" "$3"
        ;;
    setwan|getitfs|datasync|scan)
        cmd $@
        ;;
    *)
        help "invalid action $ACTION"
        ;;
esac
exit $?
