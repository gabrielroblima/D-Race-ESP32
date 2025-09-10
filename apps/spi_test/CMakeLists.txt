idf_component_register(
    SRCS "spi_test.c"
    INCLUDE_DIRS "."
    REQUIRES spi uart utils driver
)
