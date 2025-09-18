#!/usr/bin/env bash

# ===============================
# Script helper ESP-IDF (ESP32-C3)
# ===============================

IDF_PY="idf.py"
TARGET="esp32c3"

APP_NAME=""
PORT=""
ACTION=""

while [[ $# -gt 0 ]]; do
    case "$1" in
        build|menuconfig|flash|monitor|clean)
            ACTION="$1"
            shift
            ;;
        -p|--port)
            PORT="$2"
            shift 2
            ;;
        *)
            if [[ -z "$APP_NAME" ]]; then
                APP_NAME="$1"
            else
                echo "Unexpected parameter: $1"
                exit 1
            fi
            shift
            ;;
    esac
done

if [[ -z "$ACTION" ]]; then
    echo "Usage:"
    echo "  $0 <app_name> build"
    echo "  $0 <app_name> menuconfig"
    echo "  $0 <app_name> -p <port> flash"
    echo "  $0 <app_name> -p <port> monitor"
    echo "  $0 clean"
    exit 1
fi

# Actions
case "$ACTION" in
    build)
        if [[ -z "$APP_NAME" ]]; then
            echo "Error: APP_NAME required for build"
            exit 1
        fi
        $IDF_PY -B build_$APP_NAME -DAPP_NAME=$APP_NAME -DIDF_TARGET=esp32c3 build
        ;;
    menuconfig)
        $IDF_PY -B build_$APP_NAME -DAPP_NAME=$APP_NAME -DIDF_TARGET=esp32c3 menuconfig
        ;;
    flash)
        if [[ -z "$APP_NAME" ]]; then
            echo "Error: APP_NAME required pour flash"
            exit 1
        fi
        if [[ -z "$PORT" ]]; then
            echo "Error: port required (-p <port>)"
            exit 1
        fi
        $IDF_PY -B build_$APP_NAME -DAPP_NAME=$APP_NAME -DIDF_TARGET=esp32c3 -p $PORT flash
        ;;
    monitor)
        if [[ -z "$PORT" ]]; then
            echo "Error: port required (-p <port>)"
            exit 1
        fi
        $IDF_PY -B build_$APP_NAME -DAPP_NAME=$APP_NAME -DIDF_TARGET=esp32c3 -p $PORT monitor
        ;;
    clean)
        rm -rf ./build* 2> /dev/null
        rm sdkconfig 2> /dev/null
esac

