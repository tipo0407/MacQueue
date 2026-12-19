#define MQ_TEST 1
#define main mqAppMain
#import "MacQueue.m"
#undef main
#include <assert.h>
int main(int argc,char **argv){@autoreleasepool{
    assert(argc==3);
    char template[]="/private/tmp/MQfixture.XXXXXX";char *dir=mkdtemp(template);assert(dir);
    NSString *parent=join(S(dir),@"codex"),*child=join(S(dir),@"node");
    assert([NSFileManager.defaultManager copyItemAtPath:S(argv[1]) toPath:parent error:NULL]);
    assert([NSFileManager.defaultManager copyItemAtPath:S(argv[2]) toPath:child error:NULL]);
    NSPipe *io=[NSPipe pipe];NSTask *test=[NSTask new];test.executableURL=[NSURL fileURLWithPath:parent];test.arguments=@[child];test.standardOutput=io;
    assert([test launchAndReturnError:NULL]);
    NSString *ids=[[NSString alloc]initWithData:io.fileHandleForReading.availableData encoding:NSUTF8StringEncoding];
    int a=0,b=0;assert(sscanf(ids.UTF8String,"%d %d",&a,&b)==2&&a>1&&b>1);
    sleep(1);
    NSDictionary *src=readProcess17(a),*sock=readProcess17(b);
    assert([src[@"parent"] intValue]==test.processIdentifier&&[sock[@"parent"] intValue]==test.processIdentifier);
    assert([src[@"name"] isEqual:@"node"]&&[sock[@"name"] isEqual:@"node"]);
    MQProcesses *mq=[MQProcesses new];
    for(int i=0;i<=18;i++){@autoreleasepool{
        NSDictionary *pool=snapshot15();
        assert(same17(pool[@(a)],src)&&same17(pool[@(b)],sock));
        NSMutableDictionary *subset=[@{@(a):pool[@(a)],@(b):pool[@(b)]} mutableCopy];
        if(pool[@(test.processIdentifier)])subset[@(test.processIdentifier)]=pool[@(test.processIdentifier)];
        mq.report=[mq measure:subset time:NSProcessInfo.processInfo.systemUptime cores:8];
        if(i==0)assert(subset.count==3);
        if(i==3){printf("Detached parent %d · quiet guard %s · connected guard %s\n",[pool[@(a)][@"parent"] intValue],(guard17(pool[@(a)])?:@"OK").UTF8String,(guard17(pool[@(b)])?:@"ERROR").UTF8String);fflush(stdout);}
        for(NSDictionary *v in mq.report[@"suspects"]){
            assert(same17(v,src)||same17(v,sock));
            if(i<=15||same17(v,sock))assert(![v[@"eligible"] boolValue]);
        }
        if(i==18){
            assert([mq.report[@"suspects"] count]==2);
            BOOL tested=NO;
            for(NSDictionary *v in mq.report[@"suspects"])if(same17(v,src)){
                printf("Idle %lld s  · footprint %lld MiB · %s\n",val(v,@"idle"),val(v,@"mem"),[v[@"why"] UTF8String]);fflush(stdout);
                assert([v[@"eligible"] boolValue]&&[v[@"pid"] intValue]==a);
                NSMutableDictionary *fake=[v mutableCopy];fake[@"start"]=@42;assert(![mq requestExit:fake]);
                assert([mq requestExit:v]);tested=YES;
            }
            sleep(2);
            assert(tested&&kill(a,0)!=0&&errno==ESRCH&&same17(readProcess17(b),sock));
            puts("Only disposable quiet child terminated. Stale identity denied. Socket child protected.");
        }else sleep(4);
    }}
}return 0;}
