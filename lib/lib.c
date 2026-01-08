#include "lib.h"
extern int call_sys(unsigned int, unsigned int, void*);


t_id run(void){
	t_id res;
	 res=call_sys(CMD_NEW_PROC,2,NULL);
	 return res;
}
int send_sig(t_id pid,t_msg msg){
	int res;
	res=call_sys(CMD_SEND_MSG, msg,NULL);
	return res;
}
int wait_sig( t_id pid,t_msg msg){
	int res;
	res=call_sys(CMD_WAIT, msg,NULL);
	return res;
}
int send_data( t_id pid,void* buf, int length){
	int res;
	res=call_sys(MSG_SEND_DATA, length, buf);
	return res;
}

int get_data( t_id pid,void* buf){
	int res;
	int length=0;
	res=call_sys(MSG_RECV_DATA, &length, buf);
	return length;
}

