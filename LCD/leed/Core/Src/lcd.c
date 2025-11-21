
#include "lcd.h"

const GPIO_TypeDef * lcd_pins [4] ={D4_pin , D5_pin ,D6_pin ,D7_pin};
const GPIO_TypeDef * lcd_ports [4]  ={D4_port , D5_port ,D6_port ,D7_port};





void lcd_enable(){
	HAL_GPIO_WritePin(EN_port,EN_pin,1);
	HAL_Delay (2);
	HAL_GPIO_WritePin(EN_port,EN_pin,0);
	HAL_Delay (1);
		}


void send_cmd (uint8_t cmd){ //12345678
	HAL_GPIO_WritePin(RS_port,RS_pin,0); //rs low
	HAL_GPIO_WritePin(RW_port,RW_pin,0); //rw low

	//higher nibble
	for (int i=0;i<4;i++){ //7 6 5 4 3 2 1 0
		//4 5 6 7
		HAL_GPIO_WritePin(lcd_ports[i],lcd_pins[i],(cmd>>(4+i))&0x01);
	                     }
	lcd_enable();
	HAL_Delay (500);
	//lower nibble
	for (int i=0;i<4;i++){// 3 2 1 0
		// 0 1 2 3
			HAL_GPIO_WritePin(lcd_ports[i],lcd_pins[i],(cmd>>i)&0X01);
		}

	lcd_enable();
}

void send_char (uint8_t data){
	HAL_GPIO_WritePin(RS_port,RS_pin,1); //rs high
	HAL_GPIO_WritePin(RW_port,RW_pin,0); //rw low
	//higher nibble
	for (int i=0;i<4;i++){ //7 6 5 4
	HAL_GPIO_WritePin(lcd_ports[i],lcd_pins[i],(data>>(4+i)&0X01));
		}
		lcd_enable();

		//lower nibble
	for (int i=0;i<4;i++){ //3 2 1 0
	HAL_GPIO_WritePin(lcd_ports[i],lcd_pins[i],(data>>i)&0X01);
			}

		lcd_enable();

}



/*void lcd_init()    //Function to prepare the LCD  and get it ready
{
    send_cmd(func_set);  // for using 2 lines and 5X7 matrix of LCD
    HAL_Delay(500);
    send_cmd(display);  // turn display ON, cursor blinking
    HAL_Delay(500);
    send_cmd(clear);  //clear screen
    HAL_Delay(500);
    send_cmd(0x81);  // bring cursor to position 1 of line 1
    HAL_Delay(500);
}*/
/* Wait for abour 20mS
Send the first init value (0x30)
Wait for about 10mS
Send second init value (0x30)
Wait for about 1mS
Send third init value (0x30)
Wait for 1mS
Select bus width (0x30 - for 8-bit and 0x20 for 4-bit)
Wait for 1mS*/

void lcd_init(){
	HAL_Delay(20);
	send_cmd(0x30);
	HAL_Delay(10);
	send_cmd(0x30);
	HAL_Delay(10);
	HAL_Delay(1);
	send_cmd(0x30);
	HAL_Delay(1);
	send_cmd(0x28);       // 4-bit mode - 2 line - 5x7 font.
	send_cmd(0x0C);       // Display no cursor - no blink.
	send_cmd(0x06);       // Automatic Increment - No Display shift.
	send_cmd(0x80);       // Address DDRAM with 0 offset 80h.
}
void lcd_init_new(){
	send_cmd(0x33);
	send_cmd(0x32);
	send_cmd(0x28); // 4 bit mode
	send_cmd(0x0E); // clear the screen
	send_cmd(0x01); // display on cursor on
	send_cmd(0x06); // increment cursor
	send_cmd(0x80); // row 1 column 1


}
void lcd_initt (void)
{
    // 4 bit initialisation
    //HAL_Delay(50);  // wait for >40ms
   send_cmd (0x30);
    //HAL_Delay(5);  // wait for >4.1ms
    send_cmd (0x30);
    //HAL_Delay(1);  // wait for >100us
    send_cmd (0x30);
    //HAL_Delay(10);
    send_cmd (0x20);  // 4bit mode
    //HAL_Delay(10);

  // dislay initialisation
    send_cmd (0x28); // Function set --> DL=0 (4 bit mode), N = 1 (2 line display) F = 0 (5x8 characters)
    //HAL_Delay(1);
    send_cmd (0x08); //Display on/off control --> D=0,C=0, B=0  ---> display off
    //HAL_Delay(1);
   send_cmd (0x01);  // clear display
    //HAL_Delay(1);
    //HAL_Delay(1);
   send_cmd (0x06); //Entry mode set --> I/D = 1 (increment cursor) & S = 0 (no shift)
    //HAL_Delay(1);
    send_cmd (0x0C); //Display on/off control --> D = 1, C and B = 0. (Cursor and blink, last two bits)
}

void lcd_send(uint8_t *dstring){
	while ((*dstring)!='2'){send_char(*dstring);dstring++;}}


