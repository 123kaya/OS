#include "lib.h"
#include <stdio.h>
char buf[100];
int main(void)
{
	sprintf(buf,"APP:    Hello world!\n");
       uart_write(buf);
       if(run()==9)
	       uart_write("APP:    swi run ok\n");
       else 
	       uart_write("APP:    swi run no ok\n");

       send_sig(ID_APP1,MSG_START);
       uart_write("APP:    sent start sig\n");
       //wait_sig(ID_APP1,MSG_CONFIRM);

	sprintf(buf,"this is the message from APP\n");
	send_data(ID_APP1,buf, 20);
       
	return 0;

}


