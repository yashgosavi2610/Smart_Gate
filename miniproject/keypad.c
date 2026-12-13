 #include"smart_gate.h"

char key[4][4] =
{
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

void keypad_int(void){
 //PINSEL2 PIN1.16-PIN1.23 AS  A GPIO 
	PINSEL2 &= ~(0XFFFF<<0);
	//DIRECTION IS INPUT AND OUTPUT
	//ROW SET AS OUTPUT 
	IODIR1 |= 0XF<<16;
	//COL SET AS A INPUT
IODIR1 &= ~(0xF<<20);      // columns P1.20-P1.23 as input	
	
}

char find_key(void){
	int i,j;
	while(1){
	j=0;
	IOSET1 = 0xF << 16;          // all rows HIGH
	for(i=16;i<20;i++)
  {
    IOSET1 = (0xF<<16);      
    IOCLR1 = (1<<i);         
     delay_us(20);            
    if(check_col())
    {
			j=check_col();
        break;
    }
  }

if((i>=16 && i<=19) && (j>=20 && j<=23))
{
    //lcd_data(key[i-16][j-20]);
    //wait until sw release
    while(((IOPIN1>>j)&1 )==0);
	  return (key[i-16][j-20]);
}
}
}


int check_col(void){	
   if(((IOPIN1>>20)&1)==0){
            delay_ms(20);
		   
    if(((IOPIN1>>20)&1)==0){
        return 20;
		}
           		 
	 }
	else if(((IOPIN1>>21)&1)==0){
            delay_ms(20);  
    if(((IOPIN1>>21)&1)==0){
        return 21; }
	 }
	else if(((IOPIN1>>22)&1)==0){
            delay_ms(20);
          if(((IOPIN1>>22)&1)==0){
        return 22; } 
	 }
	else if(((IOPIN1>>23)&1)==0){
            delay_ms(20);
           if(((IOPIN1>>23)&1)==0){
        return 23; }		 
	 }
	
	 return 0;
}
