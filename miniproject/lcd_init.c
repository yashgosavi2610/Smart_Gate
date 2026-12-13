#include"smart_gate.h"

void lcd_init(void){
   PINSEL1 &= ~(0xfF <<0 );   // P0.16-P0.23 = GPIO
    PINSEL0 &= ~(0xF << 8);       // P0.8, P0.9 = GPIO
    IODIR0  |= (0xFF << 16);
    IODIR0  |= (0x3  << 8);

    delay_ms(20);
	  lcd_cmd(0x30);
	  delay_ms(5);
	  lcd_cmd(0x30);
	  delay_us(160);
	  lcd_cmd(0x30);
    	delay_us(160);
  	//for for select lcd length 5*7 and 2 line 
	  lcd_cmd(0x38);
    //Write 0x010 to turn off the Display
  	lcd_cmd(0x10);
    //Write 0x001 to Clear the Display
	  lcd_cmd(0x01);
	  //o Write "Set Cursor Move Direction" Setting Cursor Behavior Bits
	  lcd_cmd(0x06);
	  //Write "Enable Display/Cursor" & enable Display and Optional Cursor
    lcd_cmd(0x0f);

}

void lcd_cmd(unsigned char cmd){	
IOPIN0 &= ~(0xFF<<16)	;  //first make rs pin as low
	IOPIN0 &= ~(0x3<<8);
IOPIN0 = ((IOPIN0 & ~(0xFF<<16)) | (cmd<<16));  //werite command
IOPIN0 |= 1<<9;  //en pin is high 
delay_us(1);
IOPIN0 &= ~(1<<9);  //en is low 
	delay_ms(2);
}

void lcd_data(unsigned char data){
IOPIN0 &= ~(0xFF << 16);
	IOPIN0 &= ~(0x3<<8);
IOPIN0 |= 1<<8	;  //first make rs pin as high
IOPIN0 |= ((IOPIN0 & ~(0xFF<<16))|(data<<16));  //werite command
IOPIN0 |= 1<<9;  //en pin is high 
delay_us(1);
IOPIN0 &= ~(1<<9);  //en is low 
delay_ms(2);
}


void lcd_str(unsigned char *ptr)
{
	while((*ptr)!='\0')
		lcd_data(*ptr++);
}


void lcd_int_num(int num){
	char n[8];
	int i=0;
	if(num==0)
	   {
		 lcd_data('0'); 
			 return ;
     }   
	if(num<0){
		  lcd_data('-');
			 num=-num;
		 } 
		 else{
			    while(num){
					  int temp=num%10;
						    n[i]= temp+48;
						    num/=10;
						    i++;
					}
				  for(--i;i>=0;i--){
						lcd_data(n[i]);
					}	  
		 }
}

void lcd_float_num(float num,int frac){
	   int inte = (int)num,temp;
	     float frac1=num-inte;
		    if(num<0){
		    lcd_data('-');
			  num=-num;
		   }    
       lcd_int_num(inte);
       lcd_data('.');
			 while(frac){
				 frac1*=10;
				 temp= (int)frac;
				 lcd_data(temp+48);
				 frac--;
			 }		 
}
