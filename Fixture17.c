// Disposable local test children. No network connections. Auto-exit on timeout.
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <signal.h>
#include <string.h>
int main(int argc,char **argv){
    if(argc!=2)return 3;
    alarm(110);
    if(!strcmp(argv[1],"quiet")||!strcmp(argv[1],"listener")){
        int fd=open("/dev/null",O_RDWR);if(fd<0)return 4;
        for(int i=0;i<3;i++)dup2(fd,i);
        for(int i=3;i<1024;i++)close(i);
        volatile char *memory=malloc(12<<20);if(!memory)return 5;
        for(int i=0;i<12<<20;i+=4096)memory[i]=42;
        if(argv[1][0]=='l'&&socket(AF_UNIX,SOCK_STREAM,0)<0)return 6;
        sleep(96);return memory[0]==42?0:7;
    }
    if(setsid()<0&&isatty(0))return 8;
    pid_t a=fork();if(!a){execl(argv[1],"node","quiet",NULL);_exit(9);}
    pid_t b=fork();if(!b){execl(argv[1],"node","listener",NULL);_exit(9);}
    printf("%d %d\n",a,b);fflush(stdout);sleep(5);return 0;
}
