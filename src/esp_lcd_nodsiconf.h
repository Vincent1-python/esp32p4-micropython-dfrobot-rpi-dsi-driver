/*
 * SPDX-FileCopyrightText: 2024-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */
/**
 * @file
 * @brief ESP LCD: NODSICONF
 */

 #pragma once

 #include <stdint.h>
 #include "soc/soc_caps.h"
 
 #if SOC_MIPI_DSI_SUPPORTED
 #include "esp_lcd_panel_vendor.h"
 #include "esp_lcd_mipi_dsi.h"
 
 #ifdef __cplusplus
 extern "C" {
 #endif
 
 #define ESP_LCD_NODSICONF_VER_MAJOR    (1)
 #define ESP_LCD_NODSICONF_VER_MINOR    (0)
 #define ESP_LCD_NODSICONF_VER_PATCH    (0)
 typedef struct {
    int cmd;                /*!< The specific LCD command */
    const void *data;       /*!< Buffer that holds the command specific data */
    size_t data_bytes;      /*!< Size of `data` in memory, in bytes */
    unsigned int delay_ms;  /*!< Delay in milliseconds after this command */
} esp_panel_lcd_vendor_init_cmd_t;

typedef esp_panel_lcd_vendor_init_cmd_t esp_lcd_panel_vendor_init_cmd_t
__attribute__((deprecated("Deprecated. Please use `esp_panel_lcd_vendor_init_cmd_t` instead.")));
 typedef struct {
    int hor_res;                /*!< Horizontal resolution of the panel (in pixels) */
    int ver_res;                /*!< Vertical resolution of the panel (in pixels) */
    /*!< Pointer to initialization commands array. Set to NULL if using default commands.
     *   The array should be declared as `static const` and positioned outside the function.
     *   Please refer to `vendor_specific_init_default` in source file.
     */
    const esp_panel_lcd_vendor_init_cmd_t *init_cmds;
    unsigned int init_cmds_size;    /*!< Number of commands in above array */

#if SOC_MIPI_DSI_SUPPORTED
    struct {
        uint8_t  lane_num;                              /*!< Number of MIPI-DSI lanes, defaults to 2 if set to 0 */
        esp_lcd_dsi_bus_handle_t dsi_bus;               /*!< MIPI-DSI bus configuration */
        const esp_lcd_dpi_panel_config_t *dpi_config;   /*!< MIPI-DPI panel configuration */
    } mipi_config;
#endif

    struct {
        unsigned int mirror_by_cmd: 1;  /*!< The `mirror()` function will be implemented by LCD command if set to 1.
                                         *   Otherwise, the function will be implemented by software.
                                         */
        union {
            unsigned int auto_del_panel_io: 1;
            unsigned int enable_io_multiplex: 1;
        };  /*!< Delete the panel IO instance automatically if set to 1. All `*_by_cmd` flags will be invalid.
             *   If the panel IO pins are sharing other pins of the RGB interface to save GPIOs,
             *   Please set it to 1 to release the panel IO and its pins (except CS signal).
             *   This flag is only valid for the RGB interface.
             */
        unsigned int use_spi_interface: 1;          /*!< Set to 1 if use SPI interface */
        unsigned int use_qspi_interface: 1;         /*!< Set to 1 if use QSPI interface */
        unsigned int use_rgb_interface: 1;          /*!< Set to 1 if use RGB interface */
        unsigned int use_mipi_interface: 1;         /*!< Set to 1 if using MIPI interface */
    } flags;
} esp_panel_lcd_vendor_config_t;
 /**
  * @brief Create LCD panel for model NODISCONF
  *
  * @note  Vendor specific initialization can be different between manufacturers, should consult the LCD supplier for initialization sequence code.
  *
  * @param[in]  io LCD panel IO handle
  * @param[in]  panel_dev_config General panel device configuration
  * @param[out] ret_panel Returned LCD panel handle
  * @return
  *      - ESP_ERR_INVALID_ARG   if parameter is invalid
  *      - ESP_OK                on success
  *      - Otherwise             on fail
  */
 esp_err_t esp_lcd_new_panel_nodsiconf(const esp_lcd_panel_io_handle_t io, const esp_lcd_panel_dev_config_t *panel_dev_config,
                                      esp_lcd_panel_handle_t *ret_panel);
 
 /**
  * @brief MIPI-DSI bus configuration structure
  *
  */
 #define NODSICONF_PANEL_BUS_DSI_1CH_CONFIG()              \
     {                                                    \
         .bus_id = 0,                                     \
         .num_data_lanes = 1,                             \
         .phy_clk_src = MIPI_DSI_PHY_CLK_SRC_DEFAULT,     \
         .lane_bit_rate_mbps = 1250,                      \
     }
 
 /**
  * @brief MIPI-DBI panel IO configuration structure
  *
  */
 #define NODSICONF_PANEL_IO_DBI_CONFIG()  \
     {                                   \
         .virtual_channel = 0,           \
         .lcd_cmd_bits = 8,              \
         .lcd_param_bits = 8,            \
     }
 
 /**
  * @brief MIPI DPI configuration structure
  *
  * @note  refresh_rate = (dpi_clock_freq_mhz * 1000000) / (h_res + hsync_pulse_width + hsync_back_porch + hsync_front_porch)
  *                                                      / (v_res + vsync_pulse_width + vsync_back_porch + vsync_front_porch)
  *
  * @param[in] px_format Pixel format of the panel
  *
  */
 #define NODSICONF_800_480_PANEL_30HZ_DPI_CONFIG(px_format) \
     {                                                      \
         .dpi_clk_src = MIPI_DSI_DPI_CLK_SRC_DEFAULT,       \
         .dpi_clock_freq_mhz = 30,                          \
         .virtual_channel = 0,                              \
         .pixel_format = px_format,                         \
         .num_fbs = 1,                                      \
         .video_timing = {                                  \
             .h_size = 800,                                 \
             .v_size = 480,                                \
             .hsync_back_porch = 45,                       \
             .hsync_pulse_width = 2,                       \
             .hsync_front_porch = 131,                       \
             .vsync_back_porch = 22,                        \
             .vsync_pulse_width = 2,                        \
             .vsync_front_porch = 7,                       \
         },                                                 \
         .flags.use_dma2d = true,                           \
     }
 
 #ifdef __cplusplus
 }
 #endif
 #endif // SOC_MIPI_DSI_SUPPORTED
 
