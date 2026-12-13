#include"smart_gate.h"

extern int admin_flag;

void int_intrrupt(void){

//pin 3 select pinsel 0 in select this pin as a ext_int_ funtionality ext1
	
	PINSEL0 &= ~(3<<28);
	PINSEL0  |= (2<<28);
	
	//set direction as a input switch 
	IODIR0 |=  (1<<14);
	
		//enable the channal 
	VICIntEnable |= (1<<15);
	
	//set a fiq or irq  bydefault irq only 
//	VICIntSelect |= (0<<15);
	
   //set priority 
   VICVectCntl0 |=  (0x2F<<0);
   //address assign
   VICVectAddr0 |=  (unsigned long)ext0_virq0_isr   ;	
	
		 //cnf external inttrupt peripharal
	   EXTINT|=(0<<1);
	
		//EXTMODE set a edge or  lavel triggering
		 EXTMODE |=(1<<1);
		 
		  //EXTPOLAR raising or falling
	//	 EXTPOLAR =0;	
}

//for inttrupt defination 
void ext0_virq0_isr(void) __irq
{
    menu();
  EXTINT |= 1<<1;	
  VICVectAddr=0;
}


