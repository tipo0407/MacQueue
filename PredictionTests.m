#define MQ_TEST 1
#define main productionMain
#import "MacQueue.m"
#undef main
#include <assert.h>
int main(int argc,const char **argv){@autoreleasepool{
    umask(0077);assert(argc==2);
    NSString *dir=S(argv[1]);assert([dir hasPrefix:@"/private/tmp/MQ30AG."]);
    base=join(dir,@"Library/Application Support/MacQueue");assert(prepare30(YES));
    NSString *scope=NSUUID.UUID.UUIDString;
    NSMutableDictionary *c=[@{@"scope20":scope,@"links":@{@"google":@1},@"monitor21":@1,@"track21":@1,@"collect":@1,@"predict30":@1,@"on":@0,@"shadow30":@1,@"cpuPct":@7,@"slots":@1,@"budget":@200,@"wait16":@1,@"pressure":@1} mutableCopy];
    NSMutableDictionary *scores=[NSMutableDictionary new],*seen=[NSMutableDictionary new];
    for(int i=1;i<=5;i++){@autoreleasepool{
        BOOL real=i>=4;
        if(i<5&& (signalLevel()!=1||headroom14()<1750)){puts("Skip heavy fixture until normal pressure and headroom");return 77;}
        c[@"on"]=@(real);c[@"shadow30"]=@(!real);c[@"measured"]=@(time(NULL));
        c[@"budget"]=@200;c[@"pressure"]=@1;
        assert(saveJSON(c,file(@"control.json")));
        NSTask *child=[NSTask new];child.executableURL=[NSURL fileURLWithPath:join(dir,@"agy")];
        child.environment=@{@"HOME":dir,@"PATH":@"/bin:/usr/bin"};child.arguments=@[@(i).stringValue];
        assert([child launchAndReturnError:NULL]);
        MQProcesses *probe=[MQProcesses new];BOOL finished=NO,waited=NO;int holds=0;
        for(int j=0;j<65;j++){@autoreleasepool{
            [probe scan];[NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:.22]];
            NSDictionary *r=probe.report,*s=r[@"evidence20"];
            NSDictionary *jobs=readJSON(@"jobs.json");
            if(!real&&i<4)assert(![[NSFileManager defaultManager]fileExistsAtPath:file(@"jobs.json")]);
            if(real&&[jobs[@"wait"] count]){
                if(!holds)assert(val([jobs[@"wait"] allValues][0],@"forecast30"));
                holds++;waited=YES;
                c[@"budget"]=@2048;c[@"pressure"]=holds<5?@2:@1;
            }
            c[@"measured"]=@(time(NULL));assert(saveJSON(c,file(@"control.json")));
            accumulate31(scores,seen,r,c,NSDate.date.timeIntervalSince1970);
            assert(!accumulate31(scores,seen,r,c,NSDate.date.timeIntervalSince1970));
            for(NSDictionary *a in r[@"tasks20"]){
                if(val(a,@"id")!=i||val(a,@"phase")!=3)continue;
                assert(val(a,@"samples30")== (i==5?0:i-1));
                if(i<5)assert(val(a,@"peak")>=384&&val(a,@"scored30"));
                if(i==3||i==4)assert(val(a,@"estimate30")>=384&&val(a,@"reason30")==1);
                if(i==4)assert(waited&&holds>=5&&val(jobs,@"resumed")==1&&![jobs[@"wait"] count]&&![jobs[@"run"] count]);
                if(i==3)assert(val(s,@"would30")==1&&val(s,@"tested30")==1);
                if(i==5)assert(!val(a,@"estimate30")&&!val(a,@"reason30")&&val(a,@"budget30")==200&&a[@"reason30"]);
                printf("AG fixture #%d · previous %lld · predicted %lld · reserve %lld · sampled %lld MiB · reason %lld · waits %d\n",i,val(a,@"samples30"),val(a,@"estimate30"),val(a,@"reserve30"),val(a,@"peak"),val(a,@"reason30"),holds);fflush(stdout);
                assert(![s.description containsString:@"secret"]&&![s.description containsString:@"key30"]&&![s.description containsString:@"process_data"]&&![s.description containsString:@"estimate30"]);
                finished=YES;
            }
            if(finished)break;
        }}
        assert(finished);[child waitUntilExit];assert(child.terminationStatus==0);
        NSDictionary *model=loadJSON(modelPath30());
        assert(![model.description containsString:@"private"]&&![model.description containsString:@"process_data"]);
        assert([Dict(model[@"profiles"]) count]==1&&[[Dict(model[@"profiles"]) allValues][0] count]==MIN(4,i));
        assert(![readJSON(@"tasks20.json").description containsString:@"private-example"]);
    }}
    NSDictionary *shadow=scores[@"shadow"][@"googlePy"],*live=scores[@"live"][@"googlePy"];
    assert(val(shadow,@"coldHeavy")==2&&val(shadow,@"tp")==1&&val(shadow,@"budgetWait")==1);
    assert(val(live,@"tp")==1&&val(live,@"budgetWait")==1&&val(live,@"unmeasured")==1);
    puts("PASS Antigravity Python actual peaks, 2 cold heavy + 1 shadow TP + 1 live TP, 1 unmeasured, no duplicate");
    NSDictionary *d=loadJSON(modelPath30());
    NSDictionary *e=@{@"key30":[d[@"profiles"] allKeys][0],@"epoch30":d[@"epoch"],@"mode30":@1,@"app":@"google",@"post":@22};
    for(int i=0;i<5;i++){
        NSMutableDictionary *r=[@{@"m":@1800,@"first30":@19,@"last30":@(i==2?19:21)} mutableCopy];
        NSMutableDictionary *row=[@{@"phase":@(i==1?4:3),@"rss":@(i==3),@"conflict20":@(i==4)} mutableCopy];
        NSMutableArray *items=[NSMutableArray new];
        forecast30(row,e,r,c,items,[NSMutableDictionary new],23);
        assert(items.count==(i==0));
        if(i==0){assert(prepare30(YES));learn30(items,c,23);assert(![loadJSON(modelPath30())[@"profiles"] count]);}
    }
    NSDictionary *safe=safe20(@{@"at":@1,@"mode30":@1,@"key30":@"secret",@"known30":@"secret",@"would30":@8888});
    assert(!safe[@"key30"]&&!safe[@"known30"]&&!safe[@"would30"]);
    puts("PASS learned promotion, simulated decision, real hold, pressure guard, recovery, path separation, failure/RSS/ambiguous/short exclusions, reset and numeric privacy");
}}
