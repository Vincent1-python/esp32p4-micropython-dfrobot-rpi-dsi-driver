# Import the required MicroPython libraries
from machine import I2C, Pin
import lcd

# Configure I²C bus 0 using GPIO 8 for SCL and GPIO 7 for SDA
i2c = I2C(0, scl=Pin(8), sda=Pin(7))

# Initialize the LCD controller (this must be provided by your port of MicroPython)
lcd.init()

# Write a single byte (0xFF) to register 0x86 on the device at I²C address 0x45
# (This might, for example, enable the backlight or reset a touch controller)
i2c.writeto_mem(0x45, 0x86, b'\xff')

# Clear the entire screen with a white background
clear(WHITE)

# Display test strings on the LCD
# lcd.string(x, y, width, font_w, font_h, text, color)
lcd.string(10, 0, 500, 32, 32, "ESP32-P4 MIPI LCD TEST", RED)
lcd.string(10, 40, 240, 24, 24, "Vincent1-python", BLUE)
lcd.string(10, 80, 240, 24, 24, "Github", BRRED)
