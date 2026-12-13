#include<LPC21xx.h>
#include"delay.h"
#include"int_intt.h"
#include"lcd_init.h"
#include"rtc_init.h"
#include"uart.h"
#include"keypad.h"
#include"admin_mode.h"
#include"entry_mode.h"
#include<string.h>
#include"exit_mode.h"
	 
typedef struct data{
int odate;
int omonth;
int oyear;
int osec;
int omin;
int ohour;
char ID[7];
}old1;

	 extern int l;
extern old1 old[10];
void send_time_date(void);


//RTC
//clock 
#define CCLK      12000000
#define PLL       (CCLK*5)
#define PCLK      (PLL/4)
#define PRE_INT   (((int)(PCLK/32768))-1)
#define PRE_FRACK (PCLK - ((PRE_INT+1)*32768))

//cpu selection 
#define LCP2129 0
#define LPC2148 1
#define CPU   LPC2148


//crr ragister config
#define CLK_RES  1    
#define CLK_EN   0


//INTTRUPT
//intrruupr enable  EINT0  pin 0.16 eint enable and set as a irq
#define EINT0_FUN  1
#define EINT0_DIR  0


//UART DEFINE
#define  UART_BAUD  9600
#define   UART_DIVISIOR  (PCLK/(16*UART_BAUD))

//select functionality for uart
#define UART_TX_FUNCTION  1    //01 bit 1,0
#define UART_RX_FUNCTION  1    //01 bit 2,3

//select UXLCR define
#define WRD_LEN_8  3
#define DLAB_BIT   7

//select UXLSR define
#define DR       0
#define TEMT_BIT 6


