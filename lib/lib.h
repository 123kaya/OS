#ifndef LIB_H
#define LIB_H
#include "uart_pl011.h"

#define CMD_NEW_PROC  	0x01
#define CMD_SEND_MSG  	0x02
#define CMD_WAIT  	0x03
#define MSG_START	0x12
#define MSG_CONFIRM	0x13
#define MSG_SEND_DATA	0x14
#define MSG_RECV_DATA	0x15
#define MSG_TRANS_OVER	0x16
#define CMD_EXIT	0x70

#define ID_APP		0
#define ID_APP1		1


#define t_msg unsigned int
#define t_id unsigned int
#define t_sp void*


t_id run();
int send_sig(t_id, t_msg);
int wait_sig(t_id, t_msg);
int send_data(t_id, void*, int);
int get_data(t_id, void*);

#endif
