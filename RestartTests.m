#define MQ_TEST 1
#define MQ_FIXTURE19 1
#define main normalMain
#import "MacQueue.m"
#undef main
#include <assert.h>
static void spin19(double secs){[NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:secs]];}
int main(int argc,const char **argv){@autoreleasepool{
    assert(argc==2);umask(0077);[NSApplication sharedApplication];
    NSString *dir=S(argv[1]);assert([dir hasPrefix:@"/private/tmp/MQRelaunch."]);
    base=join(dir,@"Library/Application Support/MacQueue");assert([NSFileManager.defaultManager createDirectoryAtPath:base withIntermediateDirectories:YES attributes:nil error:NULL]);
    assert(saveJSON(@{@"run":@{},@"wait":@{}},file(@"jobs.json")));
    NSURL *u=[NSURL fileURLWithPath:join(dir,@"Sample.app") isDirectory:YES];
    assert(![NSRunningApplication runningApplicationsWithBundleIdentifier:MQ_BUNDLE19].count);
    NSWorkspaceOpenConfiguration *cfg=NSWorkspaceOpenConfiguration.configuration;cfg.activates=NO;
    [NSWorkspace.sharedWorkspace openApplicationAtURL:u configuration:cfg completionHandler:^(NSRunningApplication *a,NSError *e){if(!a)NSLog(@"Fixture start error %@",e);}];
    MQRecovery19 *probe=[MQRecovery19 new];MQProcesses *mq=[MQProcesses new];int previous=-1;long last=-1;
    for(int i=0;i<195;i++){@autoreleasepool{
        spin19(.5);
        NSRunningApplication *a=desktopApp19();
        if(a)assert([a.bundleURL.path isEqual:u.path]);
        NSDictionary *rep=@{};
        if(a){
            NSMutableDictionary *p=[readProcess17(a.processIdentifier) mutableCopy];
            if(p){p[@"name"]=@"Antigravity";NSMutableDictionary *r=[[mq measure:@{p[@"pid"]:p} time:NSProcessInfo.processInfo.systemUptime cores:8]mutableCopy];
                r[@"wall"]=@(NSDate.date.timeIntervalSince1970);rep=r;}
        }
        [probe tick:rep enabled:YES];
        assert(saveJSON(@{@"on":@1,@"scope19":probe.scope?:@"",@"desktop19":@(a.processIdentifier),@"links":@{@"google":@1}},file(@"control.json")));
        long s=val(probe.activity,@"state");
        if(s!=last||i%20==0)NSLog(@"Fixture %d · state %ld · %@",i,s,probe.description19);
        if(i==6||i==75)NSLog(@"Observation %@ url %@ canonical %@ valid=%d ready=%d finished=%d launch %@ reader %@",probe.last,a.bundleURL.path,a.bundleURL.URLByResolvingSymlinksInPath.path,installedApp19(a),probe.ready,a.finishedLaunching,a.launchDate,rep[@"roles18"]);
        last=s;
        if(i==13&&(!installedApp19(a)||!probe.last))return 31;
        if(i>26&&previous<0&&s!=MQSettling19&&s!=MQIdle19){NSLog(@"Unexpected idle state");return 23;}
        if(previous<0&&probe.ready){
            assert([a.bundleURL.path isEqual:u.path]);
            long long seq=val(probe.activity,@"seq");
            assert(![probe request:@"expired" seq:seq]);
            assert(![probe request:probe.scope seq:seq+1]);
            assert(saveJSON(@{@"run":@{@"r":@{@"app":@"google"}}},file(@"jobs.json")));
            assert(![probe request:probe.scope seq:seq]);
            assert(saveJSON(@{},file(@"jobs.json")));
            previous=a.processIdentifier;assert([probe request:probe.scope seq:seq]);
            NSLog(@"PASS refused changed app, new activity, busy job, then requested normal fixture exit");
        }
        if(probe.result){
            assert(previous>1&&a&&a.processIdentifier!=previous&&[a.bundleURL.path isEqual:u.path]&&val(probe.result,@"assisted")==1);
            assert(val(probe.result,@"before")&&val(probe.result,@"after"));
            NSLog(@"PASS new fixture PID, measured 30s, %@",probe.description19);
            [a terminate];return 0;
        }
    }}return 11;
}}
