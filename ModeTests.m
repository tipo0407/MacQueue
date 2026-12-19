#define MQ_TEST 1
#define main standardEntry
#import "MacQueue.m"
#undef main
#include <assert.h>
int main(int argc,const char **argv){@autoreleasepool{
    assert(argc==2);
    NSString *dir=S(argv[1]);assert([dir hasPrefix:@"/private/tmp/MQTestAG21."]);
    base=join(dir,@"Library/Application Support/MacQueue");
    NSDictionary *ctl=@{@"monitor21":@0,@"track21":@1,@"on":@0,@"collect":@1,@"links":@{@"google":@1},@"scope20":NSUUID.UUID.UUIDString,@"pressure":@4,@"cpuHold":@1};
    assert(saveJSON(ctl,file(@"control.json")));
    MQProcesses *probe=[MQProcesses new];MQHistory *h=[MQHistory new];[h preferences:YES sync:NO];
    NSTask *child=[NSTask new];child.environment=@{@"HOME":dir,@"PATH":@"/bin:/usr/bin"};
    child.executableURL=[NSURL fileURLWithPath:join(dir,@"agy")];assert([child launchAndReturnError:NULL]);
    BOOL found=NO,paired=NO;long long task=0;
    for(int i=0;i<40;i++){@autoreleasepool{
        [probe scan];[NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:.20]];
        NSDictionary *r=probe.report,*state=r[@"evidence20"];
        if(!state)continue;
        assert(!r[@"groups17"]&&!r[@"items"]&&!r[@"agents18"]&&!val(state,@"monitor21")&&val(state,@"schedule21")==0&&val(state,@"track21")==1);
        h.resources17=r;[h sample:4 swap:10 slots:1 force:NO mark:NO];
        for(NSDictionary *a in r[@"tasks20"]){
            if(!a[@"agent"])continue;
            assert(val(a,@"kind")==2&&val(a,@"app")==0&&val(a,@"lane")==1);
            if(val(state,@"pyMatched")>=14){found=YES;task=val(a,@"id");}
            if(val(state,@"google")==5&&val(a,@"phase")==3&&val(a,@"peak")>=14&&val(a,@"id")==task)paired=YES;
        }
        if(paired)break;
    }}
    [child waitUntilExit];assert(child.terminationStatus==0&&found&&paired);
    [h flush];NSString *f=reportPath(join(file(@"Reports"),deviceID()),recentDays().firstObject);
    NSDictionary *d=summary(loadJSON(f)),*s=d[@"tasks20"],*stats=d[@"totals"];
    assert(!d[@"groups17"]&&!d[@"roles18"]&&!stats[@"swapPeakMiB"]&&!stats[@"googleRSSMiB"]&&!stats[@"criticalSec"]&&!stats[@"cpuPeakPct"]);
    assert(val(s,@"google")==5&&val(s,@"pyMatched")>=14&&val(s,@"track21")==1&&!val(s,@"monitor21")&&!val(s,@"schedule21"));
    assert(![d.description containsString:@"private-test"]&&![[NSFileManager defaultManager]fileExistsAtPath:file(@"jobs.json")]);
    printf("PASS isolated Antigravity test client, no scheduling or monitor, Python matched %lld MiB, paired, no full resource fields\n",val(s,@"pyMatched"));
}}
