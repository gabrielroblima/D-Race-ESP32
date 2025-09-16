idf_component_register(
    SRCS "main_app.c"
    INCLUDE_DIRS "."
    REQUIRES spi uart wifi utils spi_flash driver tasks
)
