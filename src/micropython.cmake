add_library(usermod_lcd INTERFACE)
set(LCD_INCLUDES
    ${CMAKE_CURRENT_LIST_DIR}
)

set(LCD_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/mplcd.c
        ${CMAKE_CURRENT_LIST_DIR}/lcd.c
        ${CMAKE_CURRENT_LIST_DIR}/esp_lcd_nodsiconf.c
)
# Link our INTERFACE library to the usermod target.
idf_component_get_property(ESP_LCD_INCLUDES esp_lcd INCLUDE_DIRS)
idf_component_get_property(ESP_LCD_DIR esp_lcd COMPONENT_DIR)
# sets the include paths into INCLUDES variable
if(ESP_LCD_INCLUDES)
    list(TRANSFORM ESP_LCD_INCLUDES PREPEND ${ESP_LCD_DIR}/)
    list(APPEND LCD_INCLUDES ${ESP_LCD_INCLUDES})
endif()
# Add our source files to the lib
target_sources(usermod_lcd INTERFACE ${LCD_SOURCES})

# Add include directories.
target_include_directories(usermod_lcd INTERFACE ${LCD_INCLUDES})

# Link our INTERFACE library to the usermod target.
target_link_libraries(usermod INTERFACE usermod_lcd)
