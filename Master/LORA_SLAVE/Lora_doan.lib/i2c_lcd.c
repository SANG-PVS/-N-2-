#include "i2c_lcd.h"

 void lcd_send_cmd ( LCD_typedef*lcd , char cmd )
 {
	 char upper_nibble,low_nibble ;// khai bao bien bit thap , bit cao
	 uint8_t data_lcd [4];//khai mang co 4 han tu 
	 upper_nibble= ( cmd & 0xF0);// cho 4 bit thap = 0 , lay 4 bit dau vi hoat dong che do 4 bit 
	 low_nibble =(cmd<<4)&0xF0;//day 4 bit thap len 4 bit cao vi lcd hoat dong D7-D4
	 data_lcd[0]=upper_nibble|0x0C; //4 bit cao va them 4 bit dieu khien en=1,rs=0
	 data_lcd[1]=upper_nibble|0x08;// en=0 , rs=0 de lcd xac nhan , rs=0 la che do truyen lenh
	 data_lcd[2]=low_nibble |0x0C;// tuong tu voi 4 bit thap 
	 data_lcd[3]=low_nibble |0x08;
	 HAL_I2C_Master_Transmit(lcd->hi2c,lcd->address,data_lcd,4,100);
 }
void lcd_config ( LCD_typedef*lcd)
{
	HAL_Delay(50);
	lcd_send_cmd(lcd,0x30);//danh thuc lcd 3 lan
	HAL_Delay(5);
	lcd_send_cmd(lcd,0x30);
	HAL_Delay(1);
	lcd_send_cmd(lcd,0x30);
	HAL_Delay(10);
	lcd_send_cmd(lcd,0x20);// chuyen sang che do 4 bit 
	HAL_Delay(1);
	lcd_send_cmd(lcd,0x28);// cau hinh 4 bit , 2 dong,font 5x8
	HAL_Delay(1);
	lcd_send_cmd(lcd,0x08);//tat hien thi 
	HAL_Delay(1);
	lcd_send_cmd(lcd,0x01);// xoa man hinh , dat con tro ve vi tri (0,0)
	HAL_Delay(1);
	lcd_send_cmd(lcd,0x06);//dau vao cau hinh : dich tro sang phai , khong dich man 
	HAL_Delay(1);
	lcd_send_cmd(lcd,0x0C);//khong dich man , khong dich con tro
	HAL_Delay(1);
}
void lcd_send_data ( LCD_typedef*lcd , char data)
{
	char upper_nibble,low_nibble ;// khai bao bien bit thap , bit cao
	 uint8_t data_lcd [4];//khai mang co 4 phan tu 
	 upper_nibble= ( data & 0xF0);// cho 4 bit thap = 0 , lay 4 bit dau vi hoat dong che do 4 bit 
	 low_nibble =(data<<4)&0xF0;//day 4 bit thap len 4 bit cao vi lcd hoat dong D7-D4
	 data_lcd[0]=upper_nibble|0x0D; //4 bit cao va them 4 bit dieu khien en=1,rs=1
	 data_lcd[1]=upper_nibble|0x09;// en=0 , rs=1 de lcd xac nhan , rs=0 la che do truyen du lieu
	 data_lcd[2]=low_nibble |0x0D;// tuong tu voi 4 bit thap 
	 data_lcd[3]=low_nibble |0x09;
	 HAL_I2C_Master_Transmit(lcd->hi2c,lcd->address,data_lcd,4,100);
 }
void lcd_clear (LCD_typedef*lcd)
{
	lcd_send_cmd(lcd,0x80);//dua con tro ve dia chi (0,0)
	for (int i=0 ;i < 80;i++)
	{
		lcd_send_data(lcd,' ');
	}
}
void lcd_gotoxy( LCD_typedef*lcd , int row, int col )
{
	uint8_t address ;
	switch (row)
	{
		case 0 : 
			address = 0x80 + col ;// hang 1 dia chi = dia chi hang + cot 
		  break ;
		case 1 : 
			address = 0xC0 + col ;
		  break ;
		case 2 : 
			address = 0x94+ col ;
		  break ;
		case 3: 
			address = 0xD4 + col ;
		  break ;
		default :
			break ;
	}
	lcd_send_cmd(lcd,address);// nem dia chi vao ham lenh de no truyen cho lcd 
}
void lcd_puts ( LCD_typedef*lcd ,char*str)// ham truyen chuoi 
{
	while (*str  ) // thong qua con tro str de lay gia tri tai vi tri con tro dang tro toi 
		lcd_send_data (lcd,*str++);// vong lap while de ki truyen chuoi 
}
void lcd_putchar(LCD_typedef*lcd ,char c ) // ham gui ki tu
{
	lcd_send_data(lcd,c);//nem ki tu vao ham du lieu de gui 
}
void lcd_printf ( LCD_typedef*lcd , const char*str,int value )
{
	char buff [20];
	sprintf( buff,"%s%d",str,value);
	lcd_puts( lcd,buff);
}
void lcd_printf1 ( LCD_typedef*lcd , const char*str,int value,const char*str1 )
{
	char buff [20];
	sprintf( buff,"%s%d%s",str,value,str1);
	lcd_puts( lcd,buff);
}
//void lcd_printf_realtime ( LCD_typedef*lcd ,int hour, const char*str,int min )
//{
//	char buff [20];
//	sprintf( buff,"%d%s%d",hour ,str,min);
//	lcd_puts( lcd,buff);
//}
//void lcd_printf_realtime1 ( LCD_typedef*lcd ,int day, const char*str,int month,int year )
//{
//	char buff [20];
//	sprintf( buff,"%d%s%d%s%d",day ,str,month,str,year);
//	lcd_puts( lcd,buff);
//}
void lcd_init (LCD_typedef *lcd ,I2C_HandleTypeDef *hi2c1,uint8_t addr_i2c )
{
lcd->hi2c    = hi2c1;
lcd->address = addr_i2c;
}	
