#ifndef st7789_h
#define st7789_h

#include "frame.h"

#define WIDTH 240
#define HEIGHT 284

extern uint16_t WHITE;
extern uint16_t BLACK	;  
extern uint16_t BLUE ;
extern uint16_t BRED;
extern uint16_t GRED;
extern uint16_t GBLUE;
extern uint16_t RED;
extern uint16_t MAGENTA;
extern uint16_t GREEN;
extern uint16_t CYAN;
extern uint16_t YELLOW;
extern uint16_t BROWN;
extern uint16_t BRRED;
extern uint16_t GRAY;
void St7789_test();
void St7789_FillArea_lvgl(uint16_t s_x,uint16_t s_y,uint16_t e_x,uint16_t e_y,uint16_t *color);
void st7789_clear(uint16_t *color);
void St7789_FillArea(uint16_t s_x,uint16_t s_y,uint16_t e_x,uint16_t e_y,uint16_t *color);
void st7789_init();
void st7789_setwindow(uint16_t x_start,uint16_t x_end,uint16_t y_start,uint16_t y_end);
void st7789_showchar(uint16_t x,uint16_t y,char char_n,uint16_t text_color,uint16_t back_color);
void st7789_showstring(uint16_t x,uint16_t y,const char *string_n,uint16_t text_color,uint16_t back_color);
void st7789_printf(uint16_t x,uint16_t y,uint16_t text_color,uint16_t back_color,const char *format,...);
void st7789_showchinese(unsigned char *address,uint16_t x,uint16_t y,uint16_t text_color,uint16_t back_color);
void st7789_showpicture(uint16_t x,uint16_t y,const unsigned char *address,uint8_t width,uint8_t height);
#endif