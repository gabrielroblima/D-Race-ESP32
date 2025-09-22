idf_component_register(
    SRCS "vtask_spi_send_command_frame.c" "vtask_wifi_receive_command_frame.c" "vtask_wifi_send_telemetry_frame.c"
    INCLUDE_DIRS "."
    REQUIRES utils spi wifi
)
