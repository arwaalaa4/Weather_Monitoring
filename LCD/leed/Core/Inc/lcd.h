#ifndef lcd
#define lcd

//#include "stm32l4xx_hal_conf.h"
//#include "stm32l4xx_it.h"
#include "stm32F1xx.h"



//LCD CONNECTING PINS
#define D4_port GPIOA
#define D4_pin GPIO_PIN_3

#define D5_port GPIOA
#define D5_pin GPIO_PIN_4

#define D6_port GPIOA
#define D6_pin GPIO_PIN_5

#define D7_port GPIOA
#define D7_pin GPIO_PIN_6

#define RS_port GPIOA
#define RS_pin GPIO_PIN_7

#define RW_port GPIOB
#define RW_pin GPIO_PIN_0

#define EN_port GPIOB
#define EN_pin GPIO_PIN_1


//COLLECTING THEM IN AN ARRAY


//enum lcd_cmd { clear =0  , return_home =0x02 ,display=0x0f, cursor_right=0x14 ,cursor_left=0x10, func_set=0b00111100};

//typedef enum lcd_cmd lcd_cmd;

#define clear 0x01
#define return_home 0x02
#define cursor_inc 0x06
#define cursor_dec 0x04
#define display 0x0f
#define cursor_right 0x14
#define cursor_left 0x10
#define func_set 0x38

void lcd_enable();


void send_cmd (uint8_t cmd);
void lcd_init();

void send_char (uint8_t data);

void lcd_send(uint8_t *dstring);
void lcd_init_new();
#endif
