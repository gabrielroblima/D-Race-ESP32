idf_component_register(
    SRCS "wifi_test.c"
    INCLUDE_DIRS "."
    REQUIRES spi uart wifi utils spi_flash driver
)
