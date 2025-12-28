#ifndef I2C_LCD_H
#define I2C_LCD_H
#include "stm32f1xx_hal.h"
#include "stdio.h"
typedef struct {
	I2C_HandleTypeDef *hi2c;
	uint8_t address;
}LCD_typedef ;
void lcd_send_cmd ( LCD_typedef*lcd , char cmd );
void lcd_config ( LCD_typedef*lcd);
void lcd_init (LCD_typedef *lcd ,I2C_HandleTypeDef *hi2c1,uint8_t addr_i2c );
void lcd_send_data ( LCD_typedef*lcd , char data);
void lcd_clear (LCD_typedef*lcd);
void lcd_puts ( LCD_typedef*lcd ,char*str);
void lcd_putchar(LCD_typedef*lcd ,char c );
void lcd_gotoxy( LCD_typedef*lcd , int row, int col );
void lcd_printf ( LCD_typedef*lcd , const char*str,int value );
void lcd_printf1 ( LCD_typedef*lcd , const char*str,int value,const char*str1 );
void lcd_printf_realtime ( LCD_typedef*lcd ,int hour, const char*str,int min );
void lcd_printf_realtime1 ( LCD_typedef*lcd ,int day, const char*str,int month,int year );
#endif
