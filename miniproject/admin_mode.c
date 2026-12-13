#include"smart_gate.h"

int i;
char k;
int pass=1234;
unsigned char day[][7]={ "SUN","MON" ,"TUES","WEDNES","THRUS","FRI","SATUR" };



//update rtc

void update_RTC(void){
	
	  lcd_cmd(0x01);
	  lcd_cmd(0x80);
  	  lcd_str("update_rtc");
	  delay_s(2);  
	  update_day();
	  update_time();
	  update_dates();
}//fun


//update date
void update_dates(void){
	update_year();
	update_month();
	update_date();
	
}

//year input
void update_year(void)
{
    j: lcd_cmd(0x01);
	   lcd_cmd(0x80);
       lcd_str("enter_year");
       i=5;
       lcd_cmd(0xc0);
       YEAR=0;
       while(i)
       {
           k=find_key();
		   if(k=='*'){
		    YEAR=YEAR/10;;
		    i++;
			lcd_cmd(0x01);	  
	        lcd_cmd(0x80);
            lcd_str("enter_year");
	        lcd_cmd(0xc0);
			lcd_int_num(YEAR);
			continue;		
		  }
           if(k=='#')
           {
               break;
           }
           else
           {
               if(k>='0' && k<='9')
               {
                   lcd_data(k);
                   YEAR=(YEAR*10)+(k-'0');
                   i--;
               }
               else
               {
                   continue;
               }
           }
       }

       if(YEAR<2000 || YEAR>2099)
       {
	       YEAR=0;
           lcd_cmd(0x01);
				 lcd_cmd(0x80);
           lcd_str("enter_valid_year");
           delay_s(1);
           goto j;
       }
      
       lcd_cmd(0x01);
			 lcd_cmd(0x80);
       lcd_str("YEAR_updated");
       lcd_cmd(0xc0);
       lcd_int_num(YEAR);
       delay_s(2);
}



void update_month(void)
{
    j: lcd_cmd(0x01);
	lcd_cmd(0x80);
       lcd_str("enter_month_1-12");
       i=3;
       lcd_cmd(0xc0);
       MONTH=0;
       while(i)
       {
           k=find_key();
		    if(k=='*'){
		    MONTH=MONTH/10;;
		    i++;
			lcd_cmd(0x01);	  
	        lcd_cmd(0x80);
              lcd_str("enter_month_1-12");
	        lcd_cmd(0xc0);
			lcd_int_num(MONTH);
			continue;		
		  }

           if(k=='#')
           {
               break;
           }
           else
           {
               if(k>='0' && k<='9')
               {
                   lcd_data(k);
                   MONTH=(MONTH*10)+(k-'0');
                   i--;
               }
               else
               {
                   continue;
               }
           }
       }

       if(MONTH<1 || MONTH>12)
       {
	    MONTH=0;
           lcd_cmd(0x01);
				   lcd_cmd(0x80);
           lcd_str("enter_valid_month");
           delay_s(2);
           goto j;
       }

       lcd_cmd(0x01);
			 lcd_cmd(0x80);
       lcd_str("MONTH_updated");
       lcd_cmd(0xc0);
       lcd_data((MONTH/10)+48);
       lcd_data((MONTH%10)+48);
       delay_s(2);
}

void update_date(void)
{
    
     int max_date=0,date=0;
 j:
    if(MONTH==1 || MONTH==3 || MONTH==5 || MONTH==7 ||
       MONTH==8 || MONTH==10 || MONTH==12)
    { 
        max_date=31;
    }
    else if(MONTH==4 || MONTH==6 || MONTH==9 || MONTH==11)
    {
        max_date=30;
    }
    else
    {
        if((YEAR%400==0) || (YEAR%4==0 && YEAR%100!=0))
            max_date=29;
        else
            max_date=28;
    }

     lcd_cmd(0x01);
	   lcd_cmd(0x80);
       lcd_str("enter_date_1-");
       lcd_data((max_date/10)+48);
       lcd_data((max_date%10)+48);

       i=3;
       lcd_cmd(0xc0);
       DOM=0;	 
       while(i)
       {
           k=find_key();
		    if(k=='*'){
			DOM=DOM/10;;
		    i++;
			lcd_cmd(0x01);	  
	        lcd_cmd(0x80);
            lcd_str("enter_date_1-");
	        lcd_cmd(0xc0);
			lcd_int_num(DOM);
			continue;		
		  }	//if

           if(k=='#')  {
               break;  
			   }//if

           else if(k>='0' && k<='9')
           {
               lcd_data(k);
               DOM=(DOM*10)+(k-'0');
			   date=(date*10)+(k-'0');
               i--;
           }  //else if
       } //while 

       if(date<1 || date>31)
       {
	         DOM=0;
			date=0;
            lcd_cmd(0x01);
    	    lcd_cmd(0x80);
           lcd_str("enter_valid_date");
           delay_s(2);
           goto j;
       }

       lcd_cmd(0x01);
	   lcd_cmd(0x80);
       lcd_str("DATE_updated");
       lcd_cmd(0xc0);
       lcd_data((DOM/10)+48);
       lcd_data((DOM%10)+48);
       delay_s(2);
}


//update dat function 
void update_day(void){
	lcd_cmd(0x01);
	  lcd_cmd(0x80);
	  lcd_str("enter_day_0-6");
	  i=2;
	  lcd_cmd(0xc0);
	     while(i){
		         k=find_key();
	             if(k=='#'){
			              break;   
						  }
		         
		           else{
		                if(k>='0'  && k<='6' ){
		                               lcd_data(k);
			                             DOW= k-48; 
 i--;											
		                  } 
		                else{
						       i++;
		                      continue;
		                     }
	               	 }
	                	
	              }//while
			 lcd_cmd(0x01);
			 lcd_cmd(0x80);
	         lcd_str("day_updated");
			 lcd_cmd(0xc0);
			 lcd_str(day[DOW]);
			 delay_s(2);
			 
			 
}


void update_time(void){
       update_hour();
	     update_minut();
	     update_sec();
}


//update hour function
void update_hour(void){
 j: lcd_cmd(0x01);
	   lcd_cmd(0x80);
	  lcd_str("enter_hour_0-23");
	  i=3;
	  lcd_cmd(0xc0);
	HOUR=0;
	     while(i){
		         k=find_key();
				  if(k=='*'){
		    HOUR=HOUR/10;;
		    i++;
			lcd_cmd(0x01);	  
	        lcd_cmd(0x80);
            lcd_str("enter_hour_0-23");
	        lcd_cmd(0xc0);
			lcd_int_num(HOUR);
			continue;		
		  }
	             if(k=='#' ){
			              break;
		           }
		           else{
		                if(k>='0'  && k<='9' ){
		                             lcd_data(k);
                      HOUR  = (HOUR*10) + (k - '0');	                         	 
		                  } 
		                else{
		                      continue;
		                     }
	               	 }
	                	 i--;
	              }//while
			 if(HOUR>24){
			 HOUR=0;
			 		lcd_cmd(0x01);
				 lcd_cmd(0x80);
	        lcd_str("enter_valid_HOUR");
				 delay_s(2);
			  goto j;
			 }
								
			 lcd_cmd(0x01);
			 lcd_cmd(0x80);
	    lcd_str("HOUR updated");
			lcd_cmd(0xc0);
			lcd_data((HOUR/10)+48);
		  lcd_data((HOUR%10)+48);
								
			delay_s(2);


}


//update minute funtion
void update_minut(void){
int min=0;
     
	j:
	 
	 lcd_cmd(0x01);
	  lcd_cmd(0x80);
	  lcd_str("enter_min_0-59");
	  i=3;
	  lcd_cmd(0xc0);
	    MIN=0;
	     while(i){
		         k=find_key();
				 		  if(k=='*'){
		    MIN=MIN/10;
		    i++;
			lcd_cmd(0x01);	  
	        lcd_cmd(0x80);
            lcd_str("enter_min_0-59");
	        lcd_cmd(0xc0);
			lcd_int_num(MIN);
			continue;		
		  }
	             if(k=='#' ){
			              break;
		           }
		           else  {
		              if(k>='0'  && k<='9' ){
		              lcd_data(k);
                      MIN  = (MIN*10) + (k -'0');
					  min  = (min*10) + (k -'0');     
                  	 i--;											
		                  } 
		                else{
		                      continue;
		                     }
	               }	 		  
	              }//while

			 if( min>60) {
			     MIN=0;
				 min=0;
		         lcd_cmd(0x01);
				 lcd_cmd(0x80);
	             lcd_str("enter_valid_MIN");
				 delay_s(2);
			     goto j;
			 }
						
			 lcd_cmd(0x01);
			 lcd_cmd(0x80);
	    lcd_str("MIN_updated");
			lcd_cmd(0xc0);
			lcd_data((MIN/10)+48);
		  lcd_data((MIN%10)+48);					
			delay_s(2);

}

//update sec funtion
void update_sec(void){
 int tsec;
	j:
    tsec=0;	
	  lcd_cmd(0x01);
	lcd_cmd(0x80);
	  lcd_str("enter_sec_0-59");
	  i=3;
	  lcd_cmd(0xc0);
	    SEC=0;
	     while(i){
		         k=find_key();
				 if(k=='*'){
		    SEC=SEC/10;;
		    i++;
			lcd_cmd(0x01);	  
	        lcd_cmd(0x80);
            lcd_str("enter_sec_0-59");
	        lcd_cmd(0xc0);
			lcd_int_num(SEC);
			continue;		
		  }
	             if(k=='#' ){
			              break;
		           }
		           else{
		                if((k>='0') && (k<='9') ){
		                             lcd_data(k);
											         tsec= (tsec*10) + (k - '0');
                                  	     
   	 i--;											
		                  } 
		                else{
		                      continue;
		                     }
	               	 }
	             
	              }//while
			 if( tsec>60){
			  tsec=0;
		lcd_cmd(0x01);
				 lcd_cmd(0x80);
	  lcd_str("enter valid SEC");
				 delay_s(2);
			  goto j;
			 } 
			  SEC=tsec;
						
			 lcd_cmd(0x01);
			 lcd_cmd(0x80);
	    lcd_str("SEC updated");
			lcd_cmd(0xc0);
			lcd_data((SEC/10)+48);
		  lcd_data((SEC%10)+48);					
			delay_s(2);

}


void print(void){
	   //set cursor to first position
	     lcd_cmd(0x80);
	   //writr a time
	    lcd_data((HOUR/10)+48);
	    lcd_data((HOUR%10)+48);
	    lcd_data(':');
	    lcd_data((MIN/10)+48);
	    lcd_data((MIN%10)+48);
	    lcd_data(':');
	    lcd_data((SEC/10)+48);
	  	lcd_data((SEC%10)+48);
	
	   //set cursor to position 10
	   lcd_cmd(0x89);
	    //write a day using 2d array
	   lcd_str((day[DOW]));
	  //set cursor to second line
	   lcd_cmd(0xc0);
		  //write a date
	  lcd_data((DOM/10)+48);
		lcd_data((DOM%10)+48);
		lcd_data('/');
		lcd_data((MONTH/10)+48);
		lcd_data((MONTH%10)+48);
		lcd_data('/');
		lcd_int_num(YEAR);
	   delay_s(1);    
}

void menu(void){
	char ch;
	int cnt=0;
//start for pass 
 	int temp=0,l;
	 i=5;

      UART0_TXByte("\r\n");
	  UART0_TXByte("------------------------------------------");
	  UART0_TXByte("\r\n");
	  UART0_TXByte("               ADMIN REQU                  ");
	  UART0_TXByte("\r\n");
	  UART0_TXByte("------------------------------------------");
	    UART0_TXByte("\r\n");
      UART0_TXByte("------------------------------------------");

	   lcd_cmd(0x01);
	   lcd_cmd(0x80);
	   lcd_str("ADMIN_MODE");
	a: lcd_cmd(0x01);
	   lcd_cmd(0x80);
	 lcd_str("ADMIN_ENT_PASS");
	 lcd_cmd(0xc0);
	   delay_ms(2);
	
		 while(i){      
			      k = find_key();
				      if(k=='*'){
		    temp=temp/10;
		    i++;
			lcd_cmd(0x01);	  
	        lcd_cmd(0x80);
             lcd_str("ADMIN_ENT_PASS");
	        lcd_cmd(0xc0);
					l=temp;
					 	 while(l){
						  lcd_data('*');
						 	l/=10;
						 }	
			continue;		
		  }	     
           if(k=='#'){
						break;
					}			 
        if(k>= '0' && k <= '9'){
         lcd_data('*');
         temp = temp*10 + (k - '0');	
        i--;
       }
		 }
		 



     if(temp==pass){
	  UART0_TXByte("\r\n");
	  UART0_TXByte("------------------------------------------");
	  UART0_TXByte("\r\n");
	  UART0_TXByte("ENTER ADMIN MODE ");
	  UART0_TXByte("\r\n");
	  UART0_TXByte("------------------------------------------");
		      	lcd_cmd(0x01);
			    lcd_cmd(0x80);
				//old time and date print yo uart
      UART0_TXByte("\r\n");
	  UART0_TXByte("old");
	  UART0_TXByte("\r\n");                   
	  UART0_TXByte("------------------------------------------");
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


				 lcd_cmd(0x01);
			    lcd_cmd(0x80);
		        lcd_str("correct_pass");

				cnt=0;
		 	     delay_s(1);
			
		 }
     else{

	   //if pass faild
	         temp=0;
			 cnt++;
			 lcd_cmd(0x01);
			 lcd_cmd(0x80);
		     lcd_str("wrong_pass");
			 lcd_data(cnt+48);
			 lcd_str("time");
			 delay_s(1);
			 if(cnt==3){
			  lcd_cmd(0x01);
			 lcd_cmd(0x80);
			 UART0_TXByte("------------------------------------------");
		     lcd_str("authantication fail");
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
UART0_TXByte("AUTHANTICATION FAIL");
UART0_TXByte("\r\n");
UART0_TXByte("------------------------------------------");
UART0_TXByte("\r\n");
 return;

			 }
			 delay_s(1);
			 i=5;
			 goto a;
		 }

while(1){
	
	lcd_cmd(0x01);	
	lcd_cmd(0x80);
	lcd_str("1=rtc 2=day 3=exi");
	lcd_cmd(0xc0);
	lcd_str("4=date 5=time");
	ch=find_key();
	//	 lcd_data(ch); 
		 

		switch(ch){
			case '1': update_RTC();
			          break;
		  case    '2':   update_day();
			           break;
			case '3':
		

UART0_TXByte("\r\n");
UART0_TXByte("------------------------------------------");
UART0_TXByte("\r\n");
UART0_TXByte("new");
	                 UART0_TXByte("\r\n");  
UART0_TXByte("------------------------------------------");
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
								 delay_s(1);
			          return ;
			case '4' : update_dates();
			          break;
			case '5': update_time();
			          break;
			default :       lcd_cmd(0x01);
	            	    	lcd_cmd(0x80);
				            lcd_str("enter valid input");			     
		   } //switch
		}	  //while
}//function end
