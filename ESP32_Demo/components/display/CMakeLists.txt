idf_component_register(
    SRCS "display.c"
    INCLUDE_DIRS "include"
    REQUIRES bsp esp_lcd esp_driver_spi esp_driver_ledc
    EMBED_FILES "assets/test.bin"
)