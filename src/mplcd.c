#include "py/runtime.h"
#include "py/mphal.h"
#include "lcd.h"
// 全局标志变量，用于记录是否已经初始化
static bool initialized = false;
// This is the function which will be called from Python as mp_lcd_init().
static mp_obj_t mp_lcd_init(void) {
    if (!initialized){
        lcd_init();
        initialized = true;
    }
    
    return mp_const_none;
}
MP_DEFINE_CONST_FUN_OBJ_0(mp_lcd_init_obj, mp_lcd_init);

// This is the function which will be called from Python as mp_lcd_clear(color).
static mp_obj_t mp_lcd_clear(mp_obj_t color_obj) {
    uint16_t color = mp_obj_get_int(color_obj);
    lcd_clear(color);
    return mp_const_none;
}
MP_DEFINE_CONST_FUN_OBJ_1(mp_lcd_clear_obj, mp_lcd_clear);

// This is the function which will be called from Python as mp_lcd_draw_point(x, y, color).
static mp_obj_t mp_lcd_draw_point(mp_obj_t x_obj, mp_obj_t y_obj, mp_obj_t color_obj) {
    uint16_t x = mp_obj_get_int(x_obj);
    uint16_t y = mp_obj_get_int(y_obj);
    uint16_t color = mp_obj_get_int(color_obj);
    lcd_draw_point(x, y, color);
    return mp_const_none;
}
MP_DEFINE_CONST_FUN_OBJ_3(mp_lcd_draw_point_obj, mp_lcd_draw_point);


// This is the function which will be called from Python as mp_lcd_fill(sx, sy, ex, ey, color).
void *mp_lcd_fill(size_t n_args, void *const *args) {
    uint16_t sx = mp_obj_get_int(args[0]);
    uint16_t sy = mp_obj_get_int(args[1]);
    uint16_t ex = mp_obj_get_int(args[2]);
    uint16_t ey = mp_obj_get_int(args[3]);
    uint16_t color = mp_obj_get_int(args[4]);
    lcd_fill(sx, sy, ex, ey, color);
    return mp_const_none;
}
MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(mp_lcd_fill_obj, 5, 5, mp_lcd_fill);

// This is the function which will be called from Python as mp_lcd_draw_line(x1, y1, x2, y2, color).
void *mp_lcd_draw_line(size_t n_args, void *const *args) {
    uint16_t x1 = mp_obj_get_int(args[0]);
    uint16_t y1 = mp_obj_get_int(args[1]);
    uint16_t x2 = mp_obj_get_int(args[2]);
    uint16_t y2 = mp_obj_get_int(args[3]);
    uint16_t color = mp_obj_get_int(args[4]);
    lcd_draw_line(x1, y1, x2, y2, color);
    return mp_const_none;
}
MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(mp_lcd_draw_line_obj, 5, 5, mp_lcd_draw_line);

// This is the function which will be called from Python as mp_lcd_draw_hline(x, y, len, color).
void *mp_lcd_draw_hline(size_t n_args, void *const *args) {
    uint16_t x = mp_obj_get_int(args[0]);
    uint16_t y = mp_obj_get_int(args[1]);
    uint16_t len = mp_obj_get_int(args[2]);
    uint16_t color = mp_obj_get_int(args[3]);
    lcd_draw_hline(x, y, len, color);
    return mp_const_none;
}
MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(mp_lcd_draw_hline_obj, 4, 4, mp_lcd_draw_hline);

// This is the function which will be called from Python as mp_lcd_draw_rectangle(x0, y0, x1, y1, color).
void *mp_lcd_draw_rectangle(size_t n_args, void *const *args) {
    uint16_t x0 = mp_obj_get_int(args[0]);
    uint16_t y0 = mp_obj_get_int(args[1]);
    uint16_t x1 = mp_obj_get_int(args[2]);
    uint16_t y1 = mp_obj_get_int(args[3]);
    uint16_t color = mp_obj_get_int(args[4]);
    lcd_draw_rectangle(x0, y0, x1, y1, color);
    return mp_const_none;
}
MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(mp_lcd_draw_rectangle_obj, 5, 5, mp_lcd_draw_rectangle);

// This is the function which will be called from Python as mp_lcd_draw_circle(x0, y0, r, color).
void *mp_lcd_draw_circle(size_t n_args, void *const *args) {
    uint16_t x0 = mp_obj_get_int(args[0]);
    uint16_t y0 = mp_obj_get_int(args[1]);
    uint8_t r = mp_obj_get_int(args[2]);
    uint16_t color = mp_obj_get_int(args[3]);
    lcd_draw_circle(x0, y0, r, color);
    return mp_const_none;
}
MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(mp_lcd_draw_circle_obj, 4, 4, mp_lcd_draw_circle);

// This is the function which will be called from Python as mp_lcd_fill_circle(center_x, center_y, radius, color).
void *mp_lcd_fill_circle(size_t n_args, void *const *args) {
    uint16_t center_x = mp_obj_get_int(args[0]);
    uint16_t center_y = mp_obj_get_int(args[1]);
    uint16_t radius = mp_obj_get_int(args[2]);
    uint16_t color = mp_obj_get_int(args[3]);
    lcd_fill_circle(center_x, center_y, radius, color);
    return mp_const_none;
}
MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(mp_lcd_fill_circle_obj, 4, 4, mp_lcd_fill_circle);

// This is the function which will be called from Python as mp_lcd_show_char(x, y, chr, size, mode, color).
void *mp_lcd_show_char(size_t n_args, void *const *args) {
    uint16_t x = mp_obj_get_int(args[0]);
    uint16_t y = mp_obj_get_int(args[1]);
    char chr = mp_obj_get_int(args[2]);
    uint8_t size = mp_obj_get_int(args[3]);
    uint8_t mode = mp_obj_get_int(args[4]);
    uint16_t color = mp_obj_get_int(args[5]);
    lcd_show_char(x, y, chr, size, mode, color);
    return mp_const_none;
}
MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(mp_lcd_show_char_obj, 6, 6, mp_lcd_show_char);

// This is the function which will be called from Python as mp_lcd_show_num(x, y, num, len, size, color).
void *mp_lcd_show_num(size_t n_args, void *const *args) {
    uint16_t x = mp_obj_get_int(args[0]);
    uint16_t y = mp_obj_get_int(args[1]);
    uint32_t num = mp_obj_get_int(args[2]);
    uint8_t len = mp_obj_get_int(args[3]);
    uint8_t size = mp_obj_get_int(args[4]);
    uint16_t color = mp_obj_get_int(args[5]);
    lcd_show_num(x, y, num, len, size, color);
    return mp_const_none;
}
MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(mp_lcd_show_num_obj, 6, 6, mp_lcd_show_num);

// This is the function which will be called from Python as mp_lcd_show_xnum(x, y, num, len, size, mode, color).
void *mp_lcd_show_xnum(size_t n_args, void *const *args) {
    uint16_t x = mp_obj_get_int(args[0]);
    uint16_t y = mp_obj_get_int(args[1]);
    uint32_t num = mp_obj_get_int(args[2]);
    uint8_t len = mp_obj_get_int(args[3]);
    uint8_t size = mp_obj_get_int(args[4]);
    uint8_t mode = mp_obj_get_int(args[5]);
    uint16_t color = mp_obj_get_int(args[6]);
    lcd_show_xnum(x, y, num, len, size, mode, color);
    return mp_const_none;
}
MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(mp_lcd_show_xnum_obj, 7, 7, mp_lcd_show_xnum);

// This is the function which will be called from Python as mp_lcd_show_string(x, y, width, height, size, p, color).
void *mp_lcd_show_string(size_t n_args, void *const *args) {
    uint16_t x = mp_obj_get_int(args[0]);
    uint16_t y = mp_obj_get_int(args[1]);
    uint16_t width = mp_obj_get_int(args[2]);
    uint16_t height = mp_obj_get_int(args[3]);
    uint8_t size = mp_obj_get_int(args[4]);
    const char *p = mp_obj_str_get_str(args[5]);
    uint16_t color = mp_obj_get_int(args[6]);
    lcd_show_string(x, y, width, height, size, (char *)p, color);
    return mp_const_none;
}
MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(mp_lcd_show_string_obj, 7, 7, mp_lcd_show_string);
// 定义 MicroPython 绑定函数
void *mp_show_data(size_t n_args, void *const *args) {


    // 获取参数
    uint16_t x = mp_obj_get_int(args[0]);
    uint16_t y = mp_obj_get_int(args[1]);
    uint16_t ex = mp_obj_get_int(args[2]);
    uint16_t ey = mp_obj_get_int(args[3]);

    // 检查颜色数组是否为字节数组或memoryview
    mp_buffer_info_t bufinfo;
    mp_get_buffer_raise(args[4], &bufinfo, MP_BUFFER_READ);

    uint16_t *color = (uint16_t *)bufinfo.buf;

    // 调用 show_data 函数
    show_data(x, y, ex, ey, color);

    return mp_const_none;
}

// 定义 MicroPython 函数对象
MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(mp_show_data_obj, 5, 5, mp_show_data);
// Define all attributes of the module.
static const mp_rom_map_elem_t lcd_module_globals_table[] = {
    { MP_ROM_QSTR(MP_QSTR___name__), MP_ROM_QSTR(MP_QSTR_lcd) },
    { MP_ROM_QSTR(MP_QSTR_init), MP_ROM_PTR(&mp_lcd_init_obj) },
    { MP_ROM_QSTR(MP_QSTR_clear), MP_ROM_PTR(&mp_lcd_clear_obj) },
    { MP_ROM_QSTR(MP_QSTR_point), MP_ROM_PTR(&mp_lcd_draw_point_obj) },
    { MP_ROM_QSTR(MP_QSTR_fill), MP_ROM_PTR(&mp_lcd_fill_obj) },
    { MP_ROM_QSTR(MP_QSTR_line), MP_ROM_PTR(&mp_lcd_draw_line_obj) },
    { MP_ROM_QSTR(MP_QSTR_hline), MP_ROM_PTR(&mp_lcd_draw_hline_obj) },
    { MP_ROM_QSTR(MP_QSTR_rectangle), MP_ROM_PTR(&mp_lcd_draw_rectangle_obj) },
    { MP_ROM_QSTR(MP_QSTR_circle), MP_ROM_PTR(&mp_lcd_draw_circle_obj) },
    { MP_ROM_QSTR(MP_QSTR_fill_circle), MP_ROM_PTR(&mp_lcd_fill_circle_obj) },
    { MP_ROM_QSTR(MP_QSTR_char), MP_ROM_PTR(&mp_lcd_show_char_obj) },
    { MP_ROM_QSTR(MP_QSTR_num), MP_ROM_PTR(&mp_lcd_show_num_obj) },
    { MP_ROM_QSTR(MP_QSTR_xnum), MP_ROM_PTR(&mp_lcd_show_xnum_obj) },
    { MP_ROM_QSTR(MP_QSTR_string), MP_ROM_PTR(&mp_lcd_show_string_obj) },
    { MP_ROM_QSTR(MP_QSTR_image), MP_ROM_PTR(&mp_show_data_obj) },
    { MP_ROM_QSTR(MP_QSTR_WHITE), MP_ROM_INT(WHITE) },
    { MP_ROM_QSTR(MP_QSTR_BLACK), MP_ROM_INT(BLACK) },
    { MP_ROM_QSTR(MP_QSTR_RED), MP_ROM_INT(RED) },
    { MP_ROM_QSTR(MP_QSTR_GREEN), MP_ROM_INT(GREEN) },
    { MP_ROM_QSTR(MP_QSTR_BLUE), MP_ROM_INT(BLUE) },
    { MP_ROM_QSTR(MP_QSTR_MAGENTA), MP_ROM_INT(MAGENTA) },
    { MP_ROM_QSTR(MP_QSTR_YELLOW), MP_ROM_INT(YELLOW) },
    { MP_ROM_QSTR(MP_QSTR_CYAN), MP_ROM_INT(CYAN) },
    { MP_ROM_QSTR(MP_QSTR_BROWN), MP_ROM_INT(BROWN) },
    { MP_ROM_QSTR(MP_QSTR_BRRED), MP_ROM_INT(BRRED) },
    { MP_ROM_QSTR(MP_QSTR_GRAY), MP_ROM_INT(GRAY) },
    { MP_ROM_QSTR(MP_QSTR_DARKBLUE), MP_ROM_INT(DARKBLUE) },
    { MP_ROM_QSTR(MP_QSTR_LIGHTBLUE), MP_ROM_INT(LIGHTBLUE) },
    { MP_ROM_QSTR(MP_QSTR_GRAYBLUE), MP_ROM_INT(GRAYBLUE) },
    { MP_ROM_QSTR(MP_QSTR_LIGHTGREEN), MP_ROM_INT(LIGHTGREEN) },
    { MP_ROM_QSTR(MP_QSTR_LGRAY), MP_ROM_INT(LGRAY) },
    { MP_ROM_QSTR(MP_QSTR_LGRAYBLUE), MP_ROM_INT(LGRAYBLUE) },
    { MP_ROM_QSTR(MP_QSTR_LBBLUE), MP_ROM_INT(LBBLUE) },
};
static MP_DEFINE_CONST_DICT(lcd_module_globals, lcd_module_globals_table);

// Define module object.
const mp_obj_module_t lcd_user_cmodule = {
    .base = { &mp_type_module },
    .globals = (mp_obj_dict_t *)&lcd_module_globals,
};

// Register the module to make it available in Python.
MP_REGISTER_MODULE(MP_QSTR_lcd, lcd_user_cmodule);
