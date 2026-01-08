#include "uart_pl011.h"
char dss[200] = {"lk;j;l"};
void serial_stdio_init(void)
{
}
void serial_putc(char ch) 
{
	uart_putchar(ch);
}
void serial_puts(const char *str)
{
	uart_write(str);
}
int serial_getc(void)
{
	char c;
	uart_getchar(&c);
	return c;
}
int serial_tstc(void)
{
	return 1;
}
