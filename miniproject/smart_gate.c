#include"smart_gate.h"
	
	
		int pass1=7601;
int main(){


     int temp1=0,l1,p;
	 int  i1=5;
	 char k1;
	 int cnt1=0;
	 
    PINSEL2 &= ~((3 << 16) | (3 << 18));   // P1.24, P1.25 = GPIO
    IO0DIR  &= ~((1 << 24) | (1 << 25)); // inputs */
										  
	     
int_intrrupt();
init_rtc();

UART_init();
keypad_int();
lcd_init();

     lcd_cmd(0x01);
	 lcd_cmd(0x80);
  	  lcd_str("SMART_GATE");
      UART0_TXByte("------------------------------------------");;
	  UART0_TXByte("\r\n");
	  UART0_TXByte("------------------------------------------");
	  UART0_TXByte("\r\n");
	  UART0_TXByte("               SMART GATE                 ");
	  UART0_TXByte("\r\n");
	  UART0_TXByte("------------------------------------------");
	  UART0_TXByte("\r\n");
	  UART0_TXByte("------------------------------------------");
    	UART0_TXByte("\r\n");
	  delay_s(1);
 	
	   lcd_cmd(0x01);
	   lcd_cmd(0x80);
       	 lcd_str("SYSTEM ON..");
		 UART0_TXByte("SYSTEM ON..");
		 UART0_TXByte("\r\n");
         UART0_TXByte("------------------------------------------");
	   	 UART0_TXByte("\r\n");
		
		  delay_s(1);
	a: lcd_cmd(0x01);
	   
	   lcd_cmd(0x80);
		 lcd_str("SYS_ENT_PASS");
		 lcd_cmd(0xc0);
	   delay_ms(2);

		 while(i1){      
			      k1 = find_key();
				      if(k1=='*'){
		    temp1=temp1/10;
		    i1++;
			lcd_cmd(0x01);	  
	        lcd_cmd(0x80);
            lcd_str("SYS_ENT_PASS");
	        lcd_cmd(0xc0);
					l1=temp1;
					 	 while(l1){
						  lcd_data('*');
						 	l1/=10;
						 }	
			continue;		
		  }	     
           if(k1=='#'){
						break;
					}			 
        if(k1>= '0' && k1 <= '9'){
         lcd_data('*');
         temp1 = temp1*10 + (k1 - '0');	
        i1--;
       }
		 }
		 
     if(temp1==pass1){
	            UART0_TXByte("\r\n");
                 UART0_TXByte("------------------------------------------");
                 UART0_TXByte("\r\n");
                 UART0_TXByte("TIME:");
UART0_Char((HOUR/10)+48);
UART0_Char((HOUR%10)+48);
UART0_Char(':');
UART0_Char((MIN/10)+48);
UART0_Char((MIN%10)+48);
UART0_Char(':');
UART0_Char((SEC/10)+48);
UART0_Char((SEC%10)+48);
UART0_TXByte("\r\n");                   
UART0_TXByte("DATE:");
UART0_Char((DOM/10)+48);
UART0_Char((DOM%10)+48);
UART0_Char('/');
UART0_Char((MONTH/10)+48);
UART0_Char((MONTH%10)+48);
UART0_Char('/');
UART0_Char((YEAR/1000)+48);
UART0_Char(((YEAR/100)%10)+48);
UART0_Char(((YEAR/10)%10)+48);
UART0_Char((YEAR%10)+48);
UART0_TXByte("\r\n"); 
UART0_TXByte("DAY:");
switch(DOW)
{
    case 0: UART0_TXByte("SUN"); break;
    case 1: UART0_TXByte("MON"); break;
    case 2: UART0_TXByte("TUE"); break;
    case 3: UART0_TXByte("WED"); break;
    case 4: UART0_TXByte("THU"); break;
    case 5: UART0_TXByte("FRI"); break;
    case 6: UART0_TXByte("SAT"); break;
}
        
	  UART0_TXByte("\r\n");
	  UART0_TXByte("------------------------------------------");
	  UART0_TXByte("\r\n");
	  UART0_TXByte("USER MODE ");
	  UART0_TXByte("\r\n");
	  UART0_TXByte("------------------------------------------");
		     	lcd_cmd(0x01);
			  lcd_cmd(0x80);
		      lcd_str("correct_pass");
		    	cnt1=0;
		 	  delay_s(1);
			
		 }
     else{
	         temp1=0;
					 cnt1++;
			 lcd_cmd(0x01);
			 lcd_cmd(0x80);
		   lcd_str("wrong_pass");
		    lcd_data(cnt1+48);
			lcd_str("times");
			 if(cnt1==3){
			  p=30;
			  UART0_TXByte("------------------------------------------");
			 UART0_TXByte("\r\n");
               UART0_TXByte("SYSTEM LOCK 30s");
                UART0_TXByte("\r\n");
			  while	(p){
			 		 lcd_cmd(0x01);
					 lcd_cmd(0x80);
					  lcd_str("SYSTEM LOCK ");
					   			 UART0_TXByte("\r\n");


						 lcd_int_num(p);
						 lcd_str("s.");
					 delay_s(1);
					  p--;
					 }
			 }
			 delay_s(1);
			 i1=5;
			 
			 goto a;
		 }


	
while(1){


	    lcd_cmd(0x01); 
	    print();

		   if ((IOPIN1 & (1 << 24))==0)       // SW1 pressed (reads 0)
        {
            delay_ms(10);                // debounce
            if ((IO0PIN & (1 << 24))==0)
            {  
							 
							lcd_cmd(0x01); 
							    lcd_cmd(0x80);
               entry_mode();
							  
              while ((IOPIN1 & (1 << 24))==0);  // wait for release
							 
            }
        }

        if ((IOPIN1 & (1 << 25))==0)       // SW2 pressed
        {
            delay_ms(10);
            if ((IOPIN1 & (1 << 25))==0)
            {					
						  	lcd_cmd(0x01); 
							    lcd_cmd(0x80);
                 exit_mode();
                while ((IOPIN1 & (1<<25))==0);
							
            }
        }
		
    }//while

}//main
