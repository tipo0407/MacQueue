// Uses live Perl hook processes, an isolated HOME, and scripted memory readings.
// The task sleeps simulate elapsed command time. No model or private data is used.
#define MQ_TEST 1
#define main appEntry14
#import "MacQueue.m"
#undef main
#include <assert.h>
static MQLearning *policy;
static NSString *home14,*agent14;
static void emitControl(long long now,int pressure){
    [policy observe:readJSON(@"jobs.json") time:now pressure:pressure free:4200 swap:200 ram:16384 learn:YES];
    NSDictionary *ctl=@{@"pressure":@(pressure),@"on":@1,@"collect":@1,@"adaptive":@1,@"slots":@(policy.ceiling),
        @"measured":@(now),@"budget":@(policy.budget),@"costs":policy.costs,@"headroom":@(policy.headroom),@"swapMiB":@(policy.swap)};
    assert(saveJSON(ctl,file(@"control.json")));
}
static NSTask *hook14(int n,BOOL enter,BOOL wait){
    NSString *event=enter?@"PreToolUse":@"PostToolUse";
    NSDictionary *payload=@{@"hook_event_name":event,@"tool_name":@"Bash",@"session_id":@"synthetic",@"tool_use_id":@(n).stringValue,@"tool_input":@{@"command":@"make build"}};
    NSPipe *in=[NSPipe pipe];NSTask *p=[NSTask new];p.executableURL=[NSURL fileURLWithPath:@"/usr/bin/perl"];
    p.arguments=@[@"-f",agent14,@"hook",@"codex"];p.environment=@{@"HOME":home14,@"PATH":@"/usr/bin:/bin"};
    p.standardInput=in;assert([p launchAndReturnError:NULL]);
    [in.fileHandleForWriting writeData:[NSJSONSerialization dataWithJSONObject:payload options:0 error:NULL]];
    [in.fileHandleForWriting closeFile];
    if(wait){
        for(int j=0;j<60 && p.running;j++)[NSThread sleepForTimeInterval:.05];
        if(p.running){[p terminate];assert(0);}
        assert(p.terminationStatus==0);
    }return p;
}
int main(void){@autoreleasepool{
    umask(0077);char tmp[]="/private/tmp/MQIntegrated.XXXXXXXX";assert(mkdtemp(tmp));home14=S(tmp);
    agent14=join(NSFileManager.defaultManager.currentDirectoryPath,@"Agent.pl");
    base=join(home14,@"Library/Application Support/MacQueue");
    assert([NSFileManager.defaultManager createDirectoryAtPath:base withIntermediateDirectories:YES attributes:nil error:NULL]);
    policy=[MQLearning new];long long start=time(NULL)-35;
    for(int j=0;j<=35;j++)emitControl(start+j,1);
    for(int i=1;i<=3;i++){
        hook14(i,YES,YES);emitControl(time(NULL),1);
        [NSThread sleepForTimeInterval:1.65];hook14(i,NO,YES);emitControl(time(NULL),1);
        assert(policy.total==i && policy.ceiling==(i==3?2:1));
    }
    hook14(4,YES,YES);hook14(5,YES,YES);
    assert([readJSON(@"jobs.json")[@"run"] count]==2);
    emitControl(time(NULL),2);assert(policy.ceiling==1);
    hook14(4,NO,YES);hook14(5,NO,YES);
    NSTask *blocked=hook14(6,YES,NO);[NSThread sleepForTimeInterval:.5];
    assert(blocked.running && [readJSON(@"jobs.json")[@"wait"] count]==1);
    emitControl(time(NULL),1);assert(policy.ceiling==1);
    for(int j=0;j<60 && blocked.running;j++)[NSThread sleepForTimeInterval:.05];
    assert(!blocked.running && [readJSON(@"jobs.json")[@"run"] count]==1);
    hook14(6,NO,YES);assert([readJSON(@"jobs.json")[@"run"] count]==0);
    puts("PASS: 3 real paired callbacks -> two admitted -> warning stops the next -> resume with one slot");
    [NSFileManager.defaultManager removeItemAtPath:home14 error:NULL];return 0;
}}
