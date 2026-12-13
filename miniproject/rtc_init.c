#include"smart_gate.h"

void init_rtc(void){
		
	 #if (CPU==LPC2129)
	  // clock rest using ccr bit 1 set 
    CCR =1<<CLK_RES;
	  //preint and prefrac
	  PREINT =  PRE_INT;
	  PREFRAC = PRE_FRACK; 
	  // clk enable 
	   CCR = 1<<CLK_EN;
	  #elif (CPU==LPC2148)
	    CCR = (1<<4 )|(1<<0);
	
	  #endif
}
