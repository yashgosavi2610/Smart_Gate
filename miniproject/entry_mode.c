#include"smart_gate.h"

char ID_ARRAY[][5]={"1001","1002","1003","1004","1005","1006","1007","1008","1009","1010"};
#define ID_COUNT (sizeof(ID_ARRAY) / sizeof(ID_ARRAY[0]))

int l=0;
old1 old[10];

/* sends TIME, DATE and DAY to UART */
void send_time_date(void){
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
}

void entry_mode(void){
char str[5],key1;
int h,j;
int i,found=-1;
int already_inside=0;

if(l>=10){
lcd_cmd(0x01);
lcd_cmd(0x80);
lcd_str("GATE FULL");
UART0_TXByte("\r\nGATE FULL\r\n");
delay_s(1);
return;
}

lcd_cmd(0x01);
lcd_cmd(0x80);
lcd_str("Enter_ID:1004");
lcd_cmd(0xc0);

i=0;
while(i<4){
key1=find_key();
if(key1=='*'){
if(i>0){
i--;
str[i]='\0';
lcd_cmd(0x01);
lcd_cmd(0x80);
lcd_str("Enter_ID:1004");
lcd_cmd(0xc0);
h=0;
while(h<i){
lcd_data(str[h]);
h++;
}
}
continue;
}
str[i]=key1;
lcd_data(str[i]);
i++;
}
str[4]='\0';

for(i=0;i<ID_COUNT;i++){
if(strcmp(ID_ARRAY[i],str)==0){
for(j=0;j<l;j++){
if(strcmp(old[j].ID,str)==0){
already_inside=1;
break;
}
}
if(!already_inside){
found=i;
}
break;
}
}

if(found>=0){
strcpy(old[l].ID,ID_ARRAY[found]);
old[l].odate=DOM;
old[l].omonth=MONTH;
old[l].oyear=YEAR;
old[l].osec=SEC;
old[l].omin=MIN;
old[l].ohour=HOUR;
l++;

lcd_cmd(0x01);
lcd_cmd(0x80);
lcd_str("SUCCESS..");
lcd_cmd(0xC0);
lcd_str("ENTRY_CONFIRM");

UART0_TXByte("\r\n");
UART0_TXByte("ENTRY_CONFIRM=");
UART0_TXByte(ID_ARRAY[found]);
UART0_TXByte("\r\n");
UART0_TXByte("------------------------------------------");
UART0_TXByte("\r\n");
UART0_TXByte("ID:");
UART0_TXByte(ID_ARRAY[found]);
UART0_TXByte("\r\n");
send_time_date();
UART0_TXByte("INSIDE=");
UART0_Char((l/10)+48);
UART0_Char((l%10)+48);
UART0_TXByte("\r\n");
UART0_TXByte("------------------------------------------");
UART0_TXByte("\r\n\r\n");
}
else if(already_inside){
lcd_cmd(0x01);
lcd_cmd(0x80);
lcd_str("ALREADY INSIDE");
UART0_TXByte("\r\nALREADY INSIDE: ");
UART0_TXByte(str);
UART0_TXByte("\r\n");
delay_s(1);
}
else{
UART0_TXByte("\r\n");
UART0_TXByte("------------------------------------------");
UART0_TXByte("\r\n");
UART0_TXByte("ID:");
UART0_TXByte(str);
UART0_TXByte(" NOT FOUND, FAILED");
UART0_TXByte("\r\n");
send_time_date();
UART0_TXByte("------------------------------------------");
UART0_TXByte("\r\n");
UART0_TXByte(str);
UART0_TXByte("\r\n");
UART0_TXByte("INVALID ID ");
UART0_TXByte("\r\n");

lcd_cmd(0x01);
lcd_cmd(0x80);
lcd_str("FAILED,INVALID ID");
delay_s(1);
}
delay_s(1);
}
