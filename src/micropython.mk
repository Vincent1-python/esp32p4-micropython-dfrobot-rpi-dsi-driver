MPLCD_MOD_DIR := $(USERMOD_DIR)

# Add all C files to SRC_USERMOD.
SRC_USERMOD += $(MPLCD_MOD_DIR)/mplcd.c
SRC_USERMOD += $(MPLCD_MOD_DIR)/lcd.c
SRC_USERMOD += $(MPLCD_MOD_DIR)/esp_lcd_nodsiconf.c

# We can add our module folder to include paths if needed
# This is not actually needed in this example.
CFLAGS_USERMOD += -I$(MPLCD_MOD_DIR)
