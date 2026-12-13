#include"smart_gate.h"

void exit_mode(void){
char str[5],key2;
int i,found=-1,h,j;
int hh,mm,ss;
long t_in,t_out,d;

j=l;
if(j==0){
lcd_cmd(0x01);
lcd_cmd(0x80);
lcd_str("NO MEMBER INSIDE");
UART0_TXByte("\r\n");
UART0_TXByte("NO ENTRY AVAILABLE");
UART0_TXByte("\r\n");
delay_s(1);
return;
}

lcd_cmd(0x01);
lcd_cmd(0x80);
lcd_str("EXIT_ID:1004");
lcd_cmd(0xc0);

i=0;
while(i<4){
key2=find_key();
if(key2=='*'){
if(i>0){
i--;
str[i]='\0';
lcd_cmd(0x01);
lcd_cmd(0x80);
lcd_str("EXIT_ID:1004");
lcd_cmd(0xc0);
h=0;
while(h<i){
lcd_data(str[h]);
h++;
}
}
continue;
}
str[i]=key2;
lcd_data(str[i]);
i++;
}
str[4]='\0';

for(i=0;i<l;i++){
if(strcmp(old[i].ID,str)==0){
found=i;
break;
}
}

if(found>=0){
t_in=old[found].ohour*3600L+old[found].omin*60L+old[found].osec;
t_out=HOUR*3600L+MIN*60L+SEC;
d=t_out-t_in;
if(d<0) d+=86400L;
hh=d/3600;
mm=(d%3600)/60;
ss=d%60;

lcd_cmd(0x01);
lcd_cmd(0x80);
lcd_str("SUCCESS..");
lcd_cmd(0xC0);
lcd_str("EXIT_CONFIRM");

UART0_TXByte("\r\n");
UART0_TXByte("EXIT DONE= ");
UART0_TXByte(old[found].ID);
UART0_TXByte("\r\n");
UART0_TXByte("------------------------------------------");
UART0_TXByte("\r\n");
UART0_TXByte("ID:");
UART0_TXByte(old[found].ID);
UART0_TXByte("\r\n");
send_time_date();
UART0_TXByte("DURATION:");
UART0_Char((hh/10)+48);
UART0_Char((hh%10)+48);
UART0_Char(':');
UART0_Char((mm/10)+48);
UART0_Char((mm%10)+48);
UART0_Char(':');
UART0_Char((ss/10)+48);
UART0_Char((ss%10)+48);
UART0_TXByte("\r\n");

memmove(&old[found],&old[found+1],(l-found-1)*sizeof(old1));
l--;

UART0_TXByte("INSIDE=");
UART0_Char((l/10)+48);
UART0_Char((l%10)+48);
UART0_TXByte("\r\n");
UART0_TXByte("------------------------------------------");
UART0_TXByte("\r\n\r\n");
}
else{
lcd_cmd(0x01);
lcd_cmd(0x80);
lcd_str("NO_ENTRY_AVAIL ");
UART0_TXByte("\r\nNO ENTRY FOUND: ");
UART0_TXByte(str);
UART0_TXByte("\r\n");
delay_s(1);
}
delay_s(1);


}
