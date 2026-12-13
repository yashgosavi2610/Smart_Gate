#include"smart_gate.h"

void delay_us(unsigned long int t){
t *=12;
while(t--);
}

void delay_s(unsigned long int t){
t *=12000000;
while(t--);
}

void delay_ms(unsigned long int t){
t *=12000;
while(t--);
}
