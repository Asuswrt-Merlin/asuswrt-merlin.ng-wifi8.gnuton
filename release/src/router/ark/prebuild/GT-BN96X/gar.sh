#!/bin/sh

. /usr/ark/gar.env
ACTION=$1
TMP_ROOT=/tmp

list() {
    # ARK begin
    echo "ark: $(arkctl ark get)"
    # ARK end


    # GDM begin
    echo "gdm: $(gdm.sh status)"
    # GDM end




    # GMQ begin
    echo "gmq: $(gmq.sh status)"
    # GMQ end

    # GST begin
    echo "gst: $(gst.sh status)"
    # GST end



    # GLOGER begin
    echo "gloger: $(gloger.sh status)"
    # GLOGER end
}

ark_stop() {
    echo "stopping ark..."
    # ARK begin
    arkctl ark off
    # ARK end
}

gweb_stop() {
    echo "stopping gweb..."
}

gweb_start() {
    echo "starting gweb..."
}

gweb_boot() {
    echo "booting gweb..."
}

boot() {


    # GMQ begin
    gmq.sh start > /dev/null 2>&1
    # GMQ end

    # GBUS begin
    gbus.sh start
    # GBUS end

    # GLOGER begin
    gloger.sh start
    # GLOGER end

    gweb_boot

    # GDM begin
    gdm.sh start > /dev/null 2>&1
    # GDM end

    # GST begin
    gst.sh start
    # GST end




}

start() {
    boot
}

stop() {




    # GST begin
    gst.sh stop
    # GST end

    # GDM begin
    gdm.sh stop
    # GDM end

    ark_stop
    gweb_stop

    # GLOGER begin
    gloger.sh stop
    # GLOGER end

    # GBUS begin
    gbus.sh stop
    # GBUS end

    # GMQ begin
    gmq.sh stop
    # GMQ end



    rmmod aqua > /dev/null 2>&1
    rmmod gbus > /dev/null 2>&1
    rmmod gtools > /dev/null 2>&1
}

help() {
    echo "Usage: $0 [ACTION]"
    echo ""
    echo "Actions:"
    echo "  start   - Start the GAR module"
    echo "  stop    - Stop the GAR module"
    echo "  list    - List the status of GAR modules"
    echo "  help    - Show this help message"

    [ -n "$1" ] && { echo ""; echo "Error: $1"; return 1; } || return 0
}

case $ACTION in
    start|stop|list|help)
        $ACTION
        ;;
    *)
        help "invalid action $ACTION"
        ;;
esac
exit $?