idf_component_register(
    SRCS "aquarium.c"
    INCLUDE_DIRS "include"
    REQUIRES display
    EMBED_FILES
        "assets/cyber_bg.bin"
        "assets/cyber_fish_A_R.bin"
        "assets/cyber_fish_A_L.bin"
        "assets/cyber_fish_B_R.bin"
        "assets/cyber_fish_B_L.bin"
        "assets/cyber_fish_C_R.bin"
        "assets/cyber_fish_C_L.bin"
        "assets/cyber_bubble.bin"
)
