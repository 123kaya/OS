#include "uart_pl011.h"
#include <fs.h>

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

#define PROC_CLOSE	0
#define PROC_RUNNING	1
#define PROC_SUSPENT	2

#define ADDR_BASE_APP	0x70800000
#define ADDR_BASE_APP1	0x70a00000
#define SP_BASE_APP	0x70900000
#define SP_BASE_APP1	0x70b00000
#define HINT	"  ls: list files in mmc 0.\n  ld [filename]: load the file to 0x%x.\n  run: run the file in 0x%x.\nll [filename]: load the file to 0x%x.\n  go: run the file in 0x%x.\n"


struct t_pcb {
	int id;
	void* sp;
	int state;
	unsigned wait_sig;
} pcb[2];
int app_id=-1;
struct t_sig{
	int id;
	unsigned int sig;
	int length;
	unsigned int* sbuf;
	unsigned int* rbuf;
} sig;
char tmpchr[256];


char buf[128];
uint8_t buf_idx = 0u;
static  int  do_fat_ls(cmd_tbl_t *cmdtp, int flag, int argc,const char *argv[]){
	return do_ls(cmdtp, flag, argc, argv,FS_TYPE_FAT);
}
int  do_fat_fsload(cmd_tbl_t *cmdtp, int flag, int argc, char* const argv[]){
	return do_load(cmdtp, flag, argc, argv,FS_TYPE_FAT);
}
static void parse_cmd(void) {
    if (!strncmp("help\r", buf, strlen("help\r"))) {
	    sprintf(tmpchr,HINT,ADDR_BASE_APP,ADDR_BASE_APP,ADDR_BASE_APP1,ADDR_BASE_APP1);
        uart_write(tmpchr);
    } else if (!strncmp("ls\r", buf, strlen("ls\r"))) {
	cmd_tbl_t cmdtp;
	int flag=0;
	int argc=3;
	char*  argv[3];
	char str1[]="fatls";
	char str2[]=" mmc ";
	char str3[]="0";
	argv[0]=str1;
	argv[1]=str2;
	argv[2]=str3;
	cmdtp.name = str1;
	cmdtp.maxargs = 4;
	cmdtp.repeatable = 1;
	cmdtp.cmd = do_fat_ls;
	cmdtp.usage = str2;
	cmdtp.help = str3;

       int ret=do_ls(&cmdtp,flag,argc, argv,FS_TYPE_FAT);
/*	if(ret==0)
        uart_write("do_ls 0\n");
	else 
            uart_write("do_ls 1\n");
*/		 
    }else if(!strncmp("ld",buf,strlen("ld"))){
    
	cmd_tbl_t cmdtp;
	int flag=0;
	int argc=5;
	char*  argv[5];
	char str1[]="fatload";
	char str2[]=" mmc ";
	char str3[]="0";
	char str4[]="0x70800000";
	char str5[16]="";
	char* tmpstr;


	argv[0]=str1;
	argv[1]=str2;
	argv[2]=str3;
        sprintf(tmpchr,"0x%x",ADDR_BASE_APP);
	argv[3]=str4;
	argv[4]=str5;
	cmdtp.name = str1;
	cmdtp.maxargs = 4;
	cmdtp.repeatable = 1;
	cmdtp.cmd = do_fat_fsload;
	cmdtp.usage = str2;
	cmdtp.help = str3;

	tmpstr = &buf[2];
	if (*tmpstr==' '){
                                 
		while(*tmpstr==' ')
			tmpstr++;
		strcpy(str5, tmpstr);
		tmpstr = strrchr(str5,'\r');
		*tmpstr = '\0';
	//	uart_write(str5);
		

       		int ret=do_load(&cmdtp,flag,argc, argv,FS_TYPE_FAT);
	if(!ret)
       	     uart_write("load file ok!\n");
	else 
            uart_write("load file file failed!\n");
	}

    }else if(!strncmp("run",buf,strlen("run"))){
	    void (*app)(void *,int);
	    app  = ADDR_BASE_APP;//load address

	    app_id=ID_APP;
	    pcb[app_id].id=app_id;
	    pcb[app_id].state = PROC_RUNNING;
	    pcb[app_id].sp=SP_BASE_APP;

	    uart_write("SYSTEM:     run  app.bin\n");
	    app(SP_BASE_APP,0);//app stack end
	    uart_write("SYSTEM:     run app.bin ok!\n");
    }else if(!strncmp("go",buf,strlen("go"))){
	    void (*app)(void *, int);
            app  = ADDR_BASE_APP1;//load address


	    app_id=ID_APP1;
	    pcb[app_id].id=app_id;
	    pcb[app_id].sp=SP_BASE_APP1;
	    pcb[app_id].state = PROC_RUNNING;


            uart_write("run1 app1\n");
            app(SP_BASE_APP1,0);//app stack end
            uart_write("run1 app1 ok!\n");
    }else if(!strncmp("ll",buf,strlen("ll"))){

        cmd_tbl_t cmdtp;
        int flag=0;
        int argc=5;
        char*  argv[5];
        char str1[]="fatload";
        char str2[]=" mmc ";
        char str3[]="0";
        char str4[]="0x70a00000";
        char str5[16]="";
        char* tmpstr;

        argv[0]=str1;
        argv[1]=str2;
        argv[2]=str3;

        sprintf(tmpchr,"0x%x",ADDR_BASE_APP1);
        argv[3]=str4;
	argv[4]=str5;
        cmdtp.name = str1;
        cmdtp.maxargs = 4;
        cmdtp.repeatable = 1;
	cmdtp.cmd = do_fat_fsload;
        cmdtp.usage = str2;
        cmdtp.help = str3;

        tmpstr = &buf[2];
        if (*tmpstr==' '){

                while(*tmpstr==' ')
                        tmpstr++;
                strcpy(str5, tmpstr);
                tmpstr = strrchr(str5,'\r');
                *tmpstr = '\0';
        //      uart_write(str5);


                int ret=do_load(&cmdtp,flag,argc, argv,FS_TYPE_FAT);
        if(!ret)
             uart_write("load file ok!\n");
        else
            uart_write("load file file failed!\n");
        }

    }
    else{
	    sprintf(tmpchr,HINT,ADDR_BASE_APP,ADDR_BASE_APP,ADDR_BASE_APP1,ADDR_BASE_APP1);
        uart_write(tmpchr);}

}

void go(char * nfile){
/*
        cmd_tbl_t cmdtp;
        int flag=0;
        int argc=5;
        char*  argv[5];
        char str1[]="fatload";
        char str2[]=" mmc ";
        char str3[]="0";
        char str4[]="0x70a00000";
        char str5[16]="";
        char* tmpstr;

        argv[0]=str1;
        argv[1]=str2;
        argv[2]=str3;
        argv[3]=str4;
        argv[4]=str5;
        cmdtp.name = str1;
        cmdtp.maxargs = 4;
        cmdtp.repeatable = 1;
	cmdtp.cmd = do_fat_fsload;
        cmdtp.usage = str2;
        cmdtp.help = str3;

        tmpstr = nfile;
                int ret=do_load(&cmdtp,flag,argc, argv,FS_TYPE_FAT);
        if(!ret)
             uart_write("ll ok!\n");
        else
            uart_write("load file file failed!\n");
	    return;
	    */
//run the app
	    void (*app1)(void *,int);
            app1  = ADDR_BASE_APP1;//load address

	    app_id=ID_APP1;
	    pcb[app_id].id=app_id;
	    pcb[app_id].state = PROC_RUNNING;
	    pcb[app_id].sp=SP_BASE_APP1;

            uart_write("SYSTEM:       run1 app1\n");
            app1(SP_BASE_APP1,1);//app stack end
}

int swi_call(unsigned int a, unsigned int b, void* c, void* d){
	char ss[100];
//	sprintf(ss, "SYSTEM :     swi a=%d, b=0x%x, c=0x%x, d=0x%x\n",a,b,c,d);
//	uart_write(ss);
	pcb[app_id].sp=d;

	switch (a){

		case CMD_NEW_PROC:

			pcb[app_id].state = PROC_SUSPENT;
			pcb[app_id].sp=d;
			go("app1.bin");
			uart_write("SYSTEM:    app1 return to system\n");
			/*return the stack pointer*/
			return d;
		case CMD_SEND_MSG:
			sig.id=app_id;
			sig.sig=b;
			if((pcb[ID_APP].state==PROC_SUSPENT)&&
					(pcb[ID_APP].wait_sig==b)){
				app_id = ID_APP;
				pcb[app_id].state = PROC_RUNNING;
				pcb[app_id].wait_sig = 0;
				if(pcb[app_id].sp!=NULL)
					return pcb[app_id].sp;
			}

			if((pcb[ID_APP1].state==PROC_SUSPENT)&&
					(pcb[ID_APP1].wait_sig==b)){
				app_id = ID_APP1;
				pcb[app_id].state = PROC_RUNNING;
				pcb[app_id].wait_sig = 0;
				if(pcb[app_id].sp!=NULL)
					return pcb[app_id].sp;
			}

			return d;
		case CMD_WAIT:
			pcb[app_id].state = PROC_SUSPENT;
			pcb[app_id].wait_sig = b;
			if(app_id==ID_APP){
				app_id=ID_APP1;
				pcb[app_id].state = PROC_RUNNING;
				if(pcb[app_id].sp!=NULL)
					return pcb[app_id].sp;
			}else if(app_id==ID_APP1){
				app_id=ID_APP;
				pcb[app_id].state = PROC_RUNNING;
				if(pcb[app_id].sp!=NULL)
					return pcb[app_id].sp;
			}
			return d;
		case MSG_SEND_DATA:
//			uart_write("SYSTEM:   send data\n");
			pcb[app_id].state = PROC_SUSPENT;
			pcb[app_id].wait_sig = MSG_RECV_DATA;
			sig.id = app_id;
			sig.sig = a;
			sig.length = b;
			sig.sbuf = c;
			if(app_id==ID_APP){
				app_id=ID_APP1;
				pcb[app_id].state = PROC_RUNNING;
				if(pcb[app_id].sp!=NULL)
					return pcb[app_id].sp;
			}else if(app_id==ID_APP1){
				app_id=ID_APP;
				pcb[app_id].state = PROC_RUNNING;
				if(pcb[app_id].sp!=NULL)
					return pcb[app_id].sp;
			}
			return d;
		case MSG_RECV_DATA:

/*			uart_write("SYSTEM:   receive data\n");

			if((sig.sig != MSG_SEND_DATA))
				uart_write("SYSTEM:   sig is not MSG_SEND_DATA\n");
			if((sig.sbuf == NULL))
				uart_write("SYSTEM:   sbuf is null\n");
			if((c == NULL))
				uart_write("SYSTEM:   c is null\n");*/
			if((sig.sig==MSG_SEND_DATA)&&(sig.sbuf!=NULL)&&(c!=NULL)){
//			uart_write("SYSTEM:   copy data\n");
				int ti;
				sig.rbuf = c;
				for(ti = 0;ti<sig.length;ti++)
					sig.rbuf[ti]=sig.sbuf[ti];
				int* tt;
				tt = b;
				*tt = sig.length;

			}

			return d;
		default:
			return d;

	}

}


int main() {

	pcb[ID_APP].id = ID_APP;
	pcb[ID_APP].sp = NULL;
	pcb[ID_APP].state = PROC_CLOSE;
	pcb[ID_APP].wait_sig = 0;

	pcb[ID_APP1].id = ID_APP1;
	pcb[ID_APP1].sp = NULL;
	pcb[ID_APP1].state = PROC_CLOSE;
	pcb[ID_APP1].wait_sig = 0;



	mmc_initialize(NULL);
        uart_config config = {
            .data_bits = 8,
            .stop_bits = 1,
            .parity = false,
            .baudrate = 9600
        };
        uart_configure(&config);

        uart_putchar('A');
        uart_putchar('B');
        uart_putchar('C');
        uart_putchar('\n');

        uart_write("I love drivers!\n");
        uart_write("Type below...\n");

        while (1) {
            char c;
            if (uart_getchar(&c) == UART_OK) {
                uart_putchar(c);
                buf[buf_idx % 64] = c;
                buf_idx++;
                if (c == '\r') {
                    uart_write("\n");
                    buf_idx = 0u;
                    parse_cmd();
                }
            }
        }

        return 0;
}
