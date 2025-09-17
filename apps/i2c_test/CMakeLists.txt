idf_component_register(
    SRCS "i2c_test.c"
    INCLUDE_DIRS "."
    REQUIRES i2c utils driver
)