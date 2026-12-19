#define MQ_TEST 1
#define main mqAppMain
#import "MacQueue.m"
#undef main
#include <assert.h>
static NSDictionary *row(NSString *name,int parent,int birth,int rss,long long ns){
    return @{@"name":name,@"parent":@(parent),@"start":@(birth),@"mem":@(rss),@"ticks":@(llround(ns/nanosPerTick15()))};
}
int main(void){@autoreleasepool{
    int n=(int)NSProcessInfo.processInfo.activeProcessorCount;
    MQProcesses *live=[MQProcesses new];NSNumber *selfID=@(getpid());
    int misses=0; NSDictionary *before=all17(&misses);
    printf("Visible %lu · system %ld · skipped %d · RSS fallbacks %ld\n",(unsigned long)before.count,(long)[[before.allValues filteredArrayUsingPredicate:[NSPredicate predicateWithFormat:@"own == NO"]] count],misses,(long)[[before.allValues filteredArrayUsingPredicate:[NSPredicate predicateWithFormat:@"rss == YES"]] count]); if(before[selfID]){
        double start=NSProcessInfo.processInfo.systemUptime;
        [live measure:@{selfID:before[selfID]} time:start cores:n];
        uint64_t cpuStart=clock_gettime_nsec_np(CLOCK_PROCESS_CPUTIME_ID);
        while(clock_gettime_nsec_np(CLOCK_PROCESS_CPUTIME_ID)-cpuStart<180000000){}
        NSDictionary *after=snapshot15();double stop=NSProcessInfo.processInfo.systemUptime;
        double expected=(clock_gettime_nsec_np(CLOCK_PROCESS_CPUTIME_ID)-cpuStart)*1e-7/((stop-start)*n);
        NSDictionary *measured=[live measure:@{selfID:after[selfID]} time:stop cores:n];
        double got=number(measured[@"cpu"][@"value"]);
        printf("Measured CPU %.2f%% vs CPU clock %.2f%% · Mach factor %.3f\n",got,expected,nanosPerTick15());
        assert(fabs(got-expected)<MAX(0.6,expected*.15));
    }
    MQCapacity c={};
    for(int i=100;i<104;i++){step15(&c,i,97,12,8);assert(!c.blocked&&c.single);}
    step15(&c,104,97,12,8);assert(c.blocked&&room15(c,6144,1,NO)==0);
    step15(&c,105,70,12,8);step15(&c,109,73,12,8);assert(c.blocked&&c.seconds==4);
    step15(&c,110,84,12,8);assert(c.blocked&&!c.seconds);
    for(int i=111;i<119;i++){step15(&c,i,35,4,8);assert(c.blocked);}
    step15(&c,119,35,4,8);assert(!c.blocked&&c.single);
    assert(room15(c,5760,1,NO)==15&&room15(c,5760,2,NO)==0&&room15(c,5760,1,YES)==0);
    step15(&c,140,27,37,8);assert(!c.blocked&&!c.single);
    for(int i=141;i<=145;i++)step15(&c,i,87,13,8);
    assert(c.blocked);step15(&c,146,-1,-1,8);assert(!c.blocked&&c.single&&room15(c,9999,1,NO)==0);
    puts("CPU burst, high load plus utilization, dual conditions, clock gap, cool-off restart and room estimate OK");
    MQProcesses *tracker=[MQProcesses new];
    NSDictionary *node=row(@"node",100,111,90,0),*gone=row(@"node",1,111,90,0);
    [tracker measure:@{@100:row(@"codex",1,50,10,0),@123:node} time:100 cores:8];
    for(int i=104;i<=136;i+=4){
        NSDictionary *x=[tracker measure:@{@123:gone,@222:row(@"node",1,22,10,0)} time:i cores:8];
        assert([x[@"suspects"] count]==(i==136?1:0));
        if(i==136)assert([x[@"suspects"][0][@"app"] isEqual:@"Codex"]);
    }
    NSDictionary *reuse=[tracker measure:@{@123:row(@"node",1,333,300,0)} time:140 cores:8];
    assert([reuse[@"suspects"] count]==0);
    NSDictionary *next=[tracker measure:@{@123:row(@"node",1,333,300,4000000000LL)} time:144 cores:8];
    assert(fabs(number(next[@"cpu"][@"value"])-12.5)<.001);
    puts("Agent lineage, 30s grace, PID reuse, unrelated detached tools, per-Mac CPU share OK");
    MQProcesses *heavy=[MQProcesses new];
    for(int i=0;i<=3;i++){
        NSDictionary *readings=[heavy measure:@{@123:row(@"ChatGPT",1,333,40,4000000000LL*i),@124:row(@"codex",1,334,ram14()/10,0)} time:200+i*4 cores:8];
        assert(val(readings[@"groups17"][@"2"],@"busy")== (i>=2?1:0));
        assert(val(readings[@"groups17"][@"28"],@"busy")== (i>=3?1:0));
    }
    puts("System-wide high footprint and sustained CPU, isolated from build admission OK");
    NSDictionary *mix=[heavy measure:@{@1:row(@"codex",0,1,600,0),@2:row(@"node",1,11,350,0),@3:row(@"node",1,12,330,0),@4:row(@"python3",1,13,80,0)} time:220 cores:8][@"groups17"];
    assert(val(mix[@"2"],@"m")==600&&val(mix[@"32"],@"m")==680&&val(mix[@"32"],@"n")==2&&val(mix[@"33"],@"m")==80);
    assert([groupTitle17(32) isEqual:@"Codex · Node"]);
    puts("Provider and runtime memory separated without double-counting OK");
    return 0;
}}
