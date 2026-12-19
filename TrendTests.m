#define MQ_TEST 1
#define main mqAppMain
#import "MacQueue.m"
#undef main
#include <assert.h>
static NSDictionary *sample18(int pid,NSString *name,int parent,int mem,int birth,long long io){
    return @{@"pid":@(pid),@"uid":@(getuid()),@"own":@YES,@"start":@(birth),@"birth":@(birth),@"parent":@(parent),
        @"ioValid":@YES,@"io":@(io),@"rss":@NO,@"mem":@(mem),@"bytes":@((long long)mem<<20),@"resident18":@(mem/3),@"ticks":@0,@"name":name};
}
static NSDictionary *find18(NSDictionary *rep,int pid){
    for(NSDictionary *v in rep[@"agents18"])if(val(v,@"pid")==pid)return v;
    return nil;
}
int main(){@autoreleasepool{
    MQProcesses *mq=[MQProcesses new];
    for(int t=0;t<=620;t+=4){@autoreleasepool{
        NSDictionary *p=@{
            @12:sample18(12,@"Antigravity",1,100,2,0),
            @13:sample18(13,@"Antigravity Helper (Renderer)",12,t>600?268:520+t,3,0),
            @14:sample18(14,@"language_server",12,2048,4,t>300?1:0),
            @15:sample18(15,@"Antigravity Helper",14,48,5,0),
            @16:sample18(16,@"Antigravity Helper (GPU)",12,t<260?340:1240,6,0),
            @17:sample18(17,@"node",12,640+t,t<360?7:70,0),
            @18:sample18(18,@"node",12,880,8,0),
            @19:sample18(19,@"Codex",1,530,9,0),
            @20:sample18(20,@"python3",19,352+(t%60)*12,10,0),
            @21:sample18(21,@"Claude",1,380,11,0),
            @22:sample18(22,@"Claude Helper (Plugin)",21,460,12,0),
            @23:sample18(23,@"unrelated",1,3200+t,13,0),
            @24:sample18(24,@"ChatGPT",1,540,14,0)
        };
        NSDictionary *r=[mq measure:p time:1000+t cores:8];mq.report=r;
        assert([r[@"agents18"] count]==11&&val(find18(r,15),@"role18")==MQWorker18);
        assert(val(find18(r,14),@"role18")==MQLanguage18&&val(find18(r,16),@"role18")==MQGPU18);
        assert(val(find18(r,20),@"role18")==MQRoleCount18+MQPython18);
        assert(val(find18(r,22),@"role18")==2*MQRoleCount18+MQExtension18);
        assert(val(find18(r,18),@"idle18")== (t>=300));
        assert(!val(r,@"eligible18")&&![r[@"suspects"] count]);
        if(t==300){assert(val(find18(r,14),@"idle18")&&![mq requestExit:find18(r,18)]);}
        if(t==304)assert(val(find18(r,14),@"quietAge18")==0);
        assert(!val(find18(r,16),@"growth18")&&!val(find18(r,17),@"growth18"));
        assert(!val(find18(r,20),@"growth18"));
        assert(val(r,@"growing18")== (t==600));
        if(t==600){
            assert(val(r[@"worst18"],@"pid")==13&&val(r[@"worst18"],@"delta18")==600);
            assert(val(r[@"roles18"][@"1"],@"l")==1&&val(r[@"roles18"][@"1"],@"d")==600);
            assert(val(r[@"roles18"][@"6"],@"n")==2&&val(r[@"roles18"][@"6"],@"i")==1);
            assert(val(r[@"roles18"][@"6"],@"one")==1240);
        }
    }}
    NSDictionary *fresh=[mq measure:@{@12:sample18(12,@"Antigravity",1,100,2,0)} time:1900 cores:8];
    assert(!val(find18(fresh,12),@"seen18")&&!val(fresh,@"idle18"));
    long long limit=highThreshold19();
    for(int t=0;t<=304;t+=4){
        NSDictionary *r=[mq measure:@{@19:sample18(19,@"Codex",1,(int)limit-(t>300),10,0)} time:3000+t cores:8];
        assert(val(r,@"large19")== (t==300));
        assert(val(r[@"roles18"][@"15"],@"a")== (t==300));
        assert(!val(r,@"growing18")&&!val(r,@"eligible18"));
    }
    NSString *k=[@"a" stringByPaddingToLength:64 withString:@"a" startingAtIndex:0];
    NSDictionary *d=@{@"at":@10000,@"scope":@"test",@"entries":@{k:@{@"at":@10000,@"state":@2,@"seen":@1}},@"seq":@1};
    assert(val(activity19(@"test",d,@{},10028),@"state")==MQSettling19);
    assert(val(activity19(@"test",d,@{},10031),@"state")==MQIdle19);
    assert(val(activity19(@"test",d,@{},10901),@"state")==MQExpired19);
    assert(val(activity19(@"new",d,@{},10031),@"state")==MQUnknown19);
    assert(val(activity19(@"test",d,@{@"wait":@{@"j":@{@"app":@"google"}}},10031),@"state")==MQQueue19);
    assert(val(activity19(@"test",d,nil,10031),@"state")!=MQIdle19);
    assert(val(activity19(@"test",nil,@{},10031),@"state")!=MQIdle19);
    puts("PASS 5 min high plateau, reset, no exit, idle age, stale scope, queue, unknown");
    puts("PASS app roles, subprocess attribution, 5 min low activity, I/O reset, 10 min warning and recovery, bursts, PID reuse, sampling gap, protected attached tools");
}return 0;}
