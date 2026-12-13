#include"smart_gate.h"

void UART_init(void){
//uart0
	//select functionality for uart tx p0.0 and p0.1  for function tx=01 rx=01
	PINSEL0 &= ~(0xF<<0);
  PINSEL0 |= ((1<<0)|(1<<2));
	
  //cnf UXLCR 
  //set for LCR as a 8 bit word length 
  U0LCR |=  	(WRD_LEN_8<<0);
	
	//unclock the dlab bit and write DLL AND DLM  RAGISTER
	U0LCR |=  (1<<DLAB_BIT);
	
	//werite divisor in DLL AND DLM ragister 
	U0DLL =UART_DIVISIOR;
	U0DLM = UART_DIVISIOR>>8;
	
	//lock the dlab bit for safty
	U0LCR &=  ~(1<<DLAB_BIT);
	
}

void UART0_Char(char ch)                 // send ONE character
{
    U0THR = ch;
    while(((U0LSR >> TEMT_BIT) & 1) == 0);
}

void UART0_TXByte( char *sbyte){
       //write to tx-buffer
	     //initi serialization out
          while(*sbyte){	  
	    U0THR = *sbyte;
	    while(((U0LSR>>TEMT_BIT)&1)==0);
	    sbyte++;
 }
}

unsigned char  UART0_RXByte(void){
        //wait until reception complition status 
	      
	while(((U0LSR>>DR)&1)==0);
	
	 return U0RBR;
}
