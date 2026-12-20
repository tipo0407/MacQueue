// Local estimates only. Memory headroom is a conservative heuristic, not a
// process limit. Two slots are permitted only for two well-observed classes.
#import <mach/mach.h>
static long long ram14(void){return NSProcessInfo.processInfo.physicalMemory>>20;}
static long long headroom14(void){
    vm_statistics64_data_t vm={};mach_msg_type_number_t count=HOST_VM_INFO64_COUNT;
    mach_port_t port=mach_host_self();
    kern_return_t ok=host_statistics64(port,HOST_VM_INFO64,(host_info64_t)&vm,&count);
    mach_port_deallocate(mach_task_self(),port);
    if(ok!=KERN_SUCCESS)return 0;
    return ((uint64_t)vm.free_count+(uint64_t)vm.inactive_count/2)*vm_page_size>>20;
}
static BOOL class14(NSString *s){return matches(s,@"^(claude|codex|google)[.](suite|web|build|compute)$");}
static NSString *title14(NSString *s){
    NSArray *a=[s componentsSeparatedByString:@"."];
    NSString *family=@{@"suite":MQText(@"Test suites",@"批量测试"),@"web":MQText(@"Browser tests",@"浏览器测试"),@"build":MQText(@"Builds and tools",@"构建与工具"),@"compute":MQText(@"Compute and containers",@"计算与容器")}[a.lastObject];
    return FORMAT(@"%@ · %@",nameOf((int)[families() indexOfObject:a.firstObject]),family);
}
@interface MQLearning : NSObject {
    NSMutableDictionary *profiles,*traces;
    long long stable,previous,backoff,swapFloor,swapTime,updated40;
    BOOL readOnly;
}
@property(nonatomic,copy) NSDictionary *costs;
@property(nonatomic) BOOL cpuLimited,preview40;
@property(nonatomic,copy) NSString *reason;
@property(nonatomic) long long budget,headroom,swap,measured;
@property(nonatomic) int ceiling,total;
@property(nonatomic) long long buffer40;
-(void)reset;
-(void)caution:(long long)now;
-(void)observe:(NSDictionary*)q time:(long long)now pressure:(int)p free:(long long)free swap:(long long)sw ram:(long long)ram learn:(BOOL)on;
-(NSString*)details;
@end
@implementation MQLearning
-(instancetype)init{
    if((self=[super init])){
        profiles=[NSMutableDictionary new];traces=[NSMutableDictionary new];self.costs=@{};self.ceiling=1;
        NSDictionary *state=loadJSON(file(@"adaptive-v14.json"));
        long long now=time(NULL);
        if(val(state,@"schema")==1){
            updated40=val(state,@"updated40");
            if(updated40<=now && now-updated40<14*86400)self.buffer40=MIN(2048LL,val(state,@"buffer40"));
            backoff=MIN(now+600,val(state,@"backoff"));
            NSDictionary *data=Dict(state[@"profiles"]);
            for(NSString *k in data)if(class14(k)){
                NSDictionary *r=Dict(data[k]);
                if(val(r,@"updated")<=now && now-val(r,@"updated")<14*86400)
                    profiles[k]=selectNumbers(r,@[@"n",@"streak",@"risk",@"cost",@"updated"]);
            }
        }
    }return self;
}
-(void)save{
    readOnly=!saveJSON(@{@"schema":@1,@"profiles":profiles,@"backoff":@(backoff),@"updated40":@(updated40),@"buffer40":@(self.buffer40)},file(@"adaptive-v14.json"));
}
-(void)reset{
    [profiles removeAllObjects];[traces removeAllObjects];stable=0;previous=0;
    self.buffer40=updated40=0;self.total=0;self.ceiling=1;self.costs=@{};[self save];
}
-(void)caution:(long long)now{
    backoff=MAX(backoff,now+300);stable=0;self.ceiling=1;self.costs=@{};
    [self save];
}
-(void)observe:(NSDictionary*)q time:(long long)now pressure:(int)p free:(long long)free swap:(long long)sw ram:(long long)ram learn:(BOOL)on{
    BOOL gap=!previous||now<previous||now-previous>5;
    previous=now;self.measured=now;self.headroom=free;self.swap=sw;
    if(gap||(!on&&!self.preview40)){stable=0;swapTime=0;}
    if(gap||!on)[traces removeAllObjects];
    if(!swapTime||now-swapTime>60){swapTime=now;swapFloor=sw;}
    swapFloor=MIN(swapFloor,sw);
    BOOL growth=sw>=0 && sw-swapFloor>=128;
    BOOL risk=p!=1||free<=0||sw<0||growth;
    if(risk||(!on&&!self.preview40))stable=0;
    else if(!stable)stable=now;
    if(on&&(growth||p>=2)&&backoff-now<60)[self caution:now];
    if(growth){swapFloor=sw;swapTime=now;}
    NSMutableSet *running=[NSMutableSet new];NSDictionary *jobs=Dict(q[@"run"]);
    if(on)for(NSDictionary *entry in jobs.allValues){
        NSDictionary *r=Dict(entry);NSString *name=r[@"class14"];
        if(!class14(name)||!val(r,@"seq14")||number(r[@"until"])<=now)continue;
        NSNumber *seq=@(val(r,@"seq14"));[running addObject:seq];
        NSMutableDictionary *trace=traces[seq];
        if(!trace){
            if(number(r[@"at"])<now-4 || !val(r,@"free14") || number(r[@"swap14"])<0)continue;
            trace=[@{@"name":name,@"base":r[@"free14"],@"swap":r[@"swap14"],@"start":r[@"at"]} mutableCopy];
            traces[seq]=trace;
        }
        if(self.cpuLimited)trace[@"congested"]=@1;
        if(val(r,@"pair14")||jobs.count>1)trace[@"shared"]=@1;
        plus(trace,@"ticks",1);
    }
    BOOL changed=NO;
    for(NSNumber *seq in traces.allKeys){
        NSMutableDictionary *t=traces[seq];
        if(risk||sw-val(t,@"swap")>=128)t[@"bad"]=@1;
        peak(t,@"peak",MAX(0LL,val(t,@"base")-free)+MAX(0LL,sw-val(t,@"swap")));
        if([running containsObject:seq])continue;
        [traces removeObjectForKey:seq];
        NSDictionary *done=nil;
        if([q[@"done14"] isKindOfClass:NSArray.class])for(id item in q[@"done14"]){
            if(val(Dict(item),@"seq")==seq.longLongValue){done=Dict(item);break;}
        }
        if(!done||!val(done,@"ok")||number(done[@"at"])-number(t[@"start"])<1.5||!val(t,@"ticks"))continue;
        NSString *k=t[@"name"];NSMutableDictionary *record=[profiles[k] mutableCopy]?:[NSMutableDictionary new];
        if(val(t,@"bad")){
            // One machine-wide penalty per incident, even when two builds overlap.
            if(now-updated40>=60||!updated40){
                self.buffer40=MIN(2048LL,self.buffer40+384);updated40=now;
            }
            plus(record,@"risk",1);record[@"streak"]=@0;backoff=MAX(backoff,now+300);
        }else if(!val(t,@"shared")&&!val(t,@"congested")&&!self.cpuLimited){
            if(self.buffer40&&now>=backoff&&now-updated40>=60){
                self.buffer40=MAX(0LL,self.buffer40-128);updated40=now;
            }
            plus(record,@"n",1);plus(record,@"streak",1);
            long long sample=MAX(384LL,val(t,@"peak")*3/2+192);
            record[@"cost"]=@(MAX(sample,val(record,@"cost")*9/10));
        }else continue;
        record[@"updated"]=@(now);profiles[k]=record;changed=YES;
    }
    for(NSString *k in profiles.allKeys)if(now-val(profiles[k],@"updated")>14*86400){
        [profiles removeObjectForKey:k];changed=YES;
    }
    if(updated40&&now-updated40>=14*86400){updated40=self.buffer40=0;changed=YES;}
    if(changed)[self save];
    self.budget=MAX(0LL,free-MAX(1024LL,ram/12));
    self.ceiling=1;self.total=0;self.costs=@{};
    NSMutableDictionary *ready=[NSMutableDictionary new];
    long long low=LLONG_MAX;
    for(NSString *k in profiles){
        NSDictionary *r=profiles[k];self.total+=(int)MIN(999999LL,val(r,@"n"));
        if(val(r,@"streak")>=3&&val(r,@"cost")>=384&&val(r,@"cost")<ram){
            low=MIN(low,val(r,@"cost"));ready[k]=r[@"cost"];
        }
    }
    if(!on&&!self.preview40)self.reason=MQText(@"Learning paused",@"学习暂停");
    else if(readOnly)self.reason=MQText(@"Cannot save learning data",@"学习记录无法保存");
    else if(risk)self.reason=MQText(@"Pressure or swap increased",@"压力或交换量上升");
    else if(now<backoff)self.reason=FORMAT(MQText(@"Cooldown · %lld s remaining",@"保护期还剩 %lld 秒"),backoff-now);
    else if(ram<12288)self.reason=MQText(@"Low-memory protection",@"小内存保护");
    else if(!ready.count)self.reason=MQText(@"Waiting for three stable runs in one category",@"同类任务稳定完成 3 次后评估");
    else if(!stable||now-stable<30)self.reason=MQText(@"Waiting for 30 s of normal pressure",@"等待压力稳定 30 秒");
    else if(low*2>self.budget)self.reason=MQText(@"Not enough memory headroom",@"内存余量不足");
    else {self.costs=ready;self.ceiling=2;self.reason=MQText(@"Only known tasks within the budget can run together",@"仅已学会且余量足够的组合可并行");}
}
-(NSString*)details{
    NSMutableString *msg=[NSMutableString stringWithFormat:MQText(@"Heavy task limit %d · %@\n\n",@"当前最多 %d 项 · %@\n\n"),self.ceiling,self.reason?:@""];
    if(!profiles.count)[msg appendString:MQText(@"No complete samples yet. Use your apps as usual.\n",@"还没有完整样本。正常使用即可，无需训练命令。\n")];
    for(NSString *k in [profiles.allKeys sortedArrayUsingSelector:@selector(compare:)]){
        NSDictionary *r=profiles[k];[msg appendFormat:MQText(@"%@ · Runs %lld · Budget %lld MB · Warnings %lld\n",@"%@　%lld 次　预算 %lld MB　高压 %lld 次\n"),title14(k),val(r,@"n"),val(r,@"cost"),val(r,@"risk")];
    }
    [msg appendString:MQText(@"\nEach app and category needs three stable runs on its own before a pair can run together. Estimates depend on available memory and include other apps’ activity. Learning data stays on this Mac.",@"\n按应用和任务类型在本机学习。同类重任务需有 3 次稳定、独立的有效样本，再结合系统余量决定是否并行。预算为保守估计，包含同时段其他应用的影响。学习记录不参与同步。")];
    return msg;
}
@end
