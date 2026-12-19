// Isolated, protocol-compatible fixture. Does not invoke the desktop app.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static void hook(const char *event,int i){
    FILE *p=popen("/usr/bin/perl -f Agent.pl hook google","w");assert(p);
    fprintf(p,"{\"conversationId\":\"private-session-%d\",\"hookEventName\":\"%s\",\"toolCall\":{\"id\":\"fixture-%d\",\"name\":\"run_command\",\"args\":{\"Cwd\":\"%s\",\"CommandLine\":\"python3 process_data.py --label private-example\"}}}",i,event,i,i==5?"/another-private-test":getenv("HOME"));
    assert(pclose(p)==0);
}
int main(int argc,char **argv){
    assert(argc==2&&!strncmp(getenv("HOME"),"/private/tmp/MQ30AG.",strlen("/private/tmp/MQ30AG.")));
    int i=atoi(argv[1]);
    hook("PreToolUse",i);
    if(i<5)assert(system("cd \"$HOME\" && /usr/bin/python3 process_data.py --label private-example")==0);
    hook("PostToolUse",i);
}
