// Isolated test client. This fixture never runs against a real Home directory.
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
static void hook(const char *name){
    FILE *p=popen("/usr/bin/perl -f Agent.pl hook google","w");assert(p);
    fprintf(p,"{\"conversationId\":\"private-test-abc\",\"rootConversationId\":\"private-test-parent\",\"hookEventName\":\"%s\",\"toolCall\":{\"id\":\"mq21-test\",\"name\":\"run_command\",\"args\":{\"CommandLine\":\"python3 -c 'import time;time.sleep(3)'\"}}}",name);
    assert(pclose(p)==0);
}
int main(){
    assert(!strncmp(getenv("HOME"),"/private/tmp/MQTestAG21.",strlen("/private/tmp/MQTestAG21.")));
    hook("PreToolUse");
    int code=system("/usr/bin/python3 -c 'import time; a=bytearray(14*1024*1024); time.sleep(3)'");assert(code==0);
    hook("PostToolUse");return 0;
}
