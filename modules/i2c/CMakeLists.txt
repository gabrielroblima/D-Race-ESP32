idf_component_register(
    SRCS "i2c_slv.c"
    INCLUDE_DIRS "."
    REQUIRES driver utils uart
)