#include "lib.h"
#include <stdio.h>
char buf[100];
int main(void)
{
	sprintf(buf,"APP1:   Hello1!\n");
       uart_write(buf);
       wait_sig(ID_APP1,MSG_START);
       uart_write("APP1:    got start sig\n");
       wait_sig(ID_APP,MSG_START);
       if(get_data(ID_APP,buf)>0)
       {
	       uart_write("APP1:   the message from app is:   ");
	       uart_write(buf);
       }
       else
       {

	       uart_write("APP1:   nothing from app except:   ");
	       uart_write(buf);
       }
	return 0;

}


