idf_component_register(
    SRCS "vtask_spi_send.c" "vtask_wifi_receive.c"
    INCLUDE_DIRS "."
    REQUIRES utils spi wifi
)
