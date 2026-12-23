// Replay and comparison are local only. Never pass this store into History.h.
// Values come from a fixed set of counters, never arbitrary keys or text.
static NSArray *points40(void){
    return @[@"t",@"p",@"cpu",@"block",@"free",@"swap",@"run",@"wait",@"guard",@"cause",@"mode",
             @"sample",@"app",@"floor",@"group",@"mem",@"workers",@"python",@"tracked",@"matched",
             @"heavy",@"owner",@"task",@"cost",@"incomplete",@"resumes",@"forecast",@"fallback"];
}
static NSArray *daily40(void){
    return @[@"observed",@"hot",@"cpu",@"focus",@"queued",@"resumed",@"expired",@"lostWaiter",
             @"bypassed",@"waitMs",@"expiredMs40",@"bypassedMs40",@"review",@"reviewMs",@"checked",
             @"longResumed",@"guardWait40",@"community"];
}
static NSDictionary *point40(long long t,NSDictionary *ctl,NSDictionary *q,NSDictionary *report){
    NSMutableDictionary *s=[NSMutableDictionary new];
    s[@"t"]=@(t);s[@"p"]=@(val(ctl,@"pressure"));
    s[@"cpu"]=@(number(ctl[@"cpuPct"])<0?101:val(ctl,@"cpuPct"));
    s[@"block"]=@(val(ctl,@"cpuHold"));s[@"guard"]=@(val(ctl,@"guard40"));
    s[@"free"]=@(val(ctl,@"headroom"));s[@"swap"]=@(number(ctl[@"swapMiB"])<0?0:val(ctl,@"swapMiB"));
    s[@"mode"]=@(val(ctl,@"on")?2:val(ctl,@"shadow30")?1:0);
    s[@"tracked"]=@(track21(ctl));s[@"resumes"]=@(val(q,@"resumed"));
    for(id row in Dict(q[@"run"]).allValues)if(number(Dict(row)[@"until"])>t)plus(s,@"run",1);
    for(id row in Dict(q[@"wait"]).allValues){
        NSDictionary *v=Dict(row);if(fabs(t-number(v[@"seen"]))>16)continue;
        plus(s,@"wait",1);if(val(v,@"forecast30"))s[@"forecast"]=@1;
    }
    s[@"cause"]=@(val(s,@"p")>=2?1:val(s,@"block")?2:val(ctl,@"guardHold40")?3:
                   val(ctl,@"hold")>t?4:val(s,@"forecast")?5:val(s,@"wait")?6:0);
    if(!report[@"groups17"]||fabs(number(report[@"wall"])-t)>7)return s;
    s[@"sample"]=@1;
    s[@"incomplete"]=@(val(report,@"skipped")>0);
    for(int i=0;i<3;i++){
        NSDictionary *z=report[@"baseline31"][clients31()[i]];
        if(val(z,@"high")&&!val(z,@"partial")&&val(z,@"floor")>val(s,@"floor")){
            s[@"floor"]=@(val(z,@"floor"));s[@"app"]=@(i);
        }
    }
    for(int k=1;k<groupNames17().count;k++){
        NSDictionary *v=report[@"groups17"][@(k).stringValue];long long m=val(v,@"m");
        if(k>=29){plus(s,@"workers",m);if((k-29)%3==1)plus(s,@"python",m);}
        if(val(v,@"f"))s[@"fallback"]=@1;
        if(m>val(s,@"mem")){s[@"mem"]=@(m);s[@"group"]=@(k);}
    }
    if(track21(ctl))for(NSDictionary *a in report[@"tasks20"]){
        if(val(a,@"phase")!=2||!val(a,@"n")||val(a,@"rss")||val(a,@"conflict20"))continue;
        plus(s,@"matched",1);
        if(val(a,@"mem")>=384)plus(s,@"heavy",1);
        if(val(a,@"mem")>val(s,@"cost")){
            s[@"owner"]=@(val(a,@"app"));s[@"task"]=@(val(a,@"kind"));
            s[@"cost"]=@(val(a,@"mem"));
        }
    }
    return s;
}
static NSString *why40(NSDictionary *s){
    NSArray *labels=@[MQText(@"No hold observed",@"未见拦截"),MQText(@"Memory pressure",@"内存压力"),
        MQText(@"CPU hold",@"CPU 繁忙"),MQText(@"Foreground reserve",@"前台保护"),
        MQText(@"Recovery interval",@"恢复期"),MQText(@"Forecast budget",@"预测预算不足"),
        MQText(@"Waiting for a turn",@"等待名额")];
    return labels[MIN(6LL,val(s,@"cause"))];
}
static NSString *advice40(NSDictionary *s){
    if(!val(s,@"sample"))return MQText(@"No fresh process sample. Check Resources before attributing this event.",@"缺少新鲜的进程样本。请先检查资源监测，暂不归因。");
    if(val(s,@"heavy")>=2)return MQText(@"Several measured heavy tasks overlapped. Try Responsive mode and compare future waits.",@"多个实测重任务重叠。可试用流畅优先，再比较后续等待时间。");
    if(val(s,@"floor")&&val(s,@"workers")<384)return FORMAT(MQText(@"%@ stayed above %@ for 5 min. Review unused workspaces before tightening the queue.",@"%@ 核心组件 5 分钟内持续占用至少 %@。先检查闲置工作区，再考虑收紧队列。"),app18((int)MIN(2LL,val(s,@"app"))),unit31(val(s,@"floor")));
    if(val(s,@"block"))return MQText(@"CPU saturation was measured. Check the CPU column in Tasks & resources.",@"检测到 CPU 持续繁忙。查看「任务与资源」里的 CPU 排名。");
    if(val(s,@"group")>=4&&val(s,@"group")<=6&&val(s,@"mem")>=floorLimit31(ram14()))
        return MQText(@"Browser memory was high. Inspect unused tabs. Queueing will not release their memory.",@"浏览器占用偏高。先检查闲置标签页，排队无法释放这部分内存。");
    if(val(s,@"workers")>=384&&!val(s,@"matched"))return MQText(@"Workers are visible without a clear task match. Check pairing. An empty queue does not establish inactivity.",@"看到了工作进程，未能可靠匹配任务。请检查回调配对，队列为空仍可能有任务在运行。");
    return MQText(@"No clear cause. Compare adjacent samples. A pressure reading alone cannot prove a stall or leak.",@"原因尚不明确。请对照前后读数，单次压力告警无法证明卡顿或泄漏。");
}
// Non-overlapping 60 s intervals. Match by client, task kind and starting
// CPU/headroom/pressure. Compare only strata with both modes, not raw totals.
static NSDictionary *comparison40(NSArray *windows){
    NSMutableDictionary *groups=[NSMutableDictionary new];
    for(NSDictionary *w in windows){
        long long m=val(w,@"mode");if(m<1||m>2||val(w,@"hot")>60)continue;
        NSNumber *key=@(val(w,@"bucket"));
        NSMutableDictionary *g=groups[key]?:[NSMutableDictionary new];groups[key]=g;
        plus(g,m==1?@"a":@"b",1);plus(g,m==1?@"x":@"y",val(w,@"hot"));
    }
    double x=0,y=0;long long pairs=0;
    for(NSDictionary *g in groups.allValues){
        long long a=val(g,@"a"),b=val(g,@"b"),n=MIN(a,b);if(!n)continue;
        pairs+=n;x+=n*(double)val(g,@"x")/a;y+=n*(double)val(g,@"y")/b;
    }
    return @{@"pairs":@(pairs),@"shadow":@(x/MAX(1LL,pairs)),@"live":@(y/MAX(1LL,pairs))};
}
@interface MQReview40 : NSObject {
    NSMutableArray *ring,*windows;
    NSMutableDictionary *days,*receipts,*pending;
    NSDictionary *last;
    long long edge,saved;
    BOOL manual;
    NSUInteger liveCount;
    long long segment41;
    BOOL coldHot41,awaiting41;
    dispatch_queue_t writer;
}
@property(nonatomic,strong) NSMutableArray *episodes;
@property(atomic) BOOL failed;
-(void)flag;
-(void)pause;
-(void)flush;
-(void)clear;
-(NSDictionary*)summary;
-(void)record:(long long)t control:(NSDictionary*)ctl jobs:(NSDictionary*)q report:(NSDictionary*)r;
@end
@implementation MQReview40
-(instancetype)init{
    if((self=[super init])){
        writer=dispatch_queue_create("local.macqueue.review",DISPATCH_QUEUE_SERIAL);
        ring=[NSMutableArray new];windows=[NSMutableArray new];days=[NSMutableDictionary new];
        receipts=[NSMutableDictionary new];_episodes=[NSMutableArray new];
        NSDictionary *doc=loadJSON(file(@"review-v40.json"));
        if(val(doc,@"v")!=1)return self;
        long long now=time(NULL);
        for(NSString *key in recentDays())if(Dict(doc[@"days"])[key])
            days[key]=selectNumbers(Dict(doc[@"days"][key]),daily40());
        if([doc[@"windows"] isKindOfClass:NSArray.class])for(id w in doc[@"windows"]){
            long long t=val(Dict(w),@"t");
            if(t<=now&&t>now-604800&&windows.count<1024)
                [windows addObject:selectNumbers(w,@[@"t",@"bucket",@"mode",@"hot"])];
        }
        if([doc[@"episodes"] isKindOfClass:NSArray.class])for(id raw in doc[@"episodes"]){
            NSDictionary *e=Dict(raw);long long at=val(e,@"at");
            if(at<=now-604800||at>now||_episodes.count>=12||![e[@"rows"] isKindOfClass:NSArray.class])continue;
            NSMutableArray *a=[NSMutableArray new];
            for(id item in e[@"rows"]){
                long long t=val(Dict(item),@"t");
                if(t>=at-60&&t<=at+120&&t<=now&&a.count<181&&t>val(a.lastObject,@"t"))
                    [a addObject:selectNumbers(item,points40())];
            }
            if(a.count)[_episodes addObject:@{@"at":@(at),@"flag":@(val(e,@"flag")),@"late41":@(!!val(e,@"late41")),@"rows":[a copy]}];
        }
    }
    return self;
}
-(void)save{
    NSMutableDictionary *copy=[NSMutableDictionary new];
    for(NSString *k in days)copy[k]=[days[k] copy];
    NSDictionary *doc=@{@"v":@1,@"days":copy,@"episodes":[self.episodes copy],@"windows":[windows copy]};
    dispatch_async(writer,^{@autoreleasepool{self.failed=!saveJSON(doc,file(@"review-v40.json"));}});
}
-(void)flush{if(last)[self save];dispatch_sync(writer,^{});}
-(void)flag{manual=YES;}
-(void)pause{
    if(last)[self save];
    last=nil;pending=nil;liveCount=0;edge=0;manual=NO;[ring removeAllObjects];
}
-(void)clear{
    [self pause];[self.episodes removeAllObjects];[windows removeAllObjects];
    [self save];[self flush];
}
-(NSDictionary*)summary{
    NSMutableDictionary *total=[NSMutableDictionary new];
    for(NSDictionary *d in days.allValues)for(NSString *k in daily40())plus(total,k,val(d,k));
    [total addEntriesFromDictionary:comparison40(windows)];return total;
}
-(void)record:(long long)t control:(NSDictionary*)ctl jobs:(NSDictionary*)q report:(NSDictionary*)r{
    if(!val(ctl,@"collect")||!monitor21(ctl)){[self pause];return;}
    long long dt=t-val(last,@"t");
    if(last&&dt==0){
        if(manual){
            NSMutableDictionary *mark=[@{@"at":@(t),@"flag":@1,@"late41":@0,@"rows":[ring copy]} mutableCopy];
            if(val(_episodes.lastObject,@"at")==t){
                mark[@"rows"]=_episodes.lastObject[@"rows"];
                _episodes[_episodes.count-1]=[mark copy];
            }else{
                [_episodes addObject:[mark copy]];liveCount=MIN(12UL,liveCount+1);
                if(_episodes.count>12)[_episodes removeObjectAtIndex:0];
            }
            edge=t;manual=NO;awaiting41=NO;[self save];
        }
        return;
    }
    if(!last||dt<0||dt>5){
        if(last&&liveCount)[self save];
        [ring removeAllObjects];last=nil;pending=nil;liveCount=0;edge=0;dt=0;
        segment41=t;coldHot41=NO;awaiting41=NO;
    }
    NSDictionary *s=point40(t,ctl,q,r);
    NSArray *recent=recentDays();NSString *today=recent.firstObject;
    for(NSString *k in days.allKeys)if(![recent containsObject:k])[days removeObjectForKey:k];
    NSMutableDictionary *day=days[today]?:[NSMutableDictionary new];days[today]=day;
    for(NSString *k in recent){
        NSDictionary *stat=Dict(Dict(q[@"daily12"])[k]);if(!stat.count)continue;
        NSMutableDictionary *d=days[k]?:[NSMutableDictionary new];days[k]=d;
        for(NSString *metric in @[@"queued",@"resumed",@"expired",@"lostWaiter",@"bypassed",@"waitMs",@"expiredMs40",@"bypassedMs40",@"longResumed",@"guardWait40"]){
            long long total=0;
            for(NSString *app in @[@"codex",@"claude",@"google",@"community"])total+=val(Dict(stat[app]),metric);
            d[metric]=@(total);
        }
        d[@"community"]=@(val(stat[@"community"],@"heavy")+val(stat[@"community"],@"light"));
    }
    BOOL known=val(last,@"p")==1||val(last,@"p")==2||val(last,@"p")==4;
    if(known)plus(day,@"observed",dt);
    if(val(last,@"p")>=2)plus(day,@"hot",dt);
    if(val(last,@"block"))plus(day,@"cpu",dt);
    if(val(last,@"guard"))plus(day,@"focus",dt);
    while(windows.count && (val(windows.firstObject,@"t")<=t-604800||val(windows.firstObject,@"t")>t))[windows removeObjectAtIndex:0];
    for(NSNumber *n in receipts.allKeys)if(t-number(receipts[n])>90)[receipts removeObjectForKey:n];
    long long mode=val(s,@"mode");
    if(pending){
        if(!known||val(pending,@"mode")!=mode||!val(ctl,@"predict30")||!track21(ctl))pending=nil;
        else{
            long long left=val(pending,@"t")+60-val(last,@"t");
            if(val(last,@"p")>=2)plus(pending,@"hot",MIN(dt,left));
            if(left<=dt){
                [windows addObject:[pending copy]];pending=nil;
                if(windows.count>1024)[windows removeObjectAtIndex:0];
            }
        }
    }
    if(track21(ctl)&&val(ctl,@"predict30")&&[ctl[@"scope20"] isEqual:r[@"scoreScope31"]]&&val(s,@"sample")){
        for(NSDictionary *a in r[@"tasks20"]){
            if(!val(a,@"id")||!val(a,@"managed30")||!val(a,@"mode30"))continue;
            NSNumber *seq=a[@"id"];long long age=t-val(a,@"at");
            if(age>=-1&&age<=30&&val(a,@"mode30")==2&&val(a,@"scored30")&&val(a,@"phase")==3&&
               val(a,@"soloMs40")&&!receipts[seq]){
                receipts[seq]=@(t);plus(day,@"checked",1);
                if([class31(a) isEqual:@"fp"]){plus(day,@"review",1);plus(day,@"reviewMs",val(a,@"soloMs40"));}
            }
            if(!pending&&last&&mode&&known&&val(last,@"mode")==mode&&val(a,@"mode30")==mode&&
               val(a,@"start40")+4>=t&&val(a,@"start40")<=t&&
               val(last,@"cpu")<=100&&val(last,@"free")&&val(a,@"start40")>=val(windows.lastObject,@"t")+60){
                long long bucket=val(a,@"app")*100000+val(a,@"kind")*1000+val(last,@"p")*100+
                     (val(last,@"cpu")/25)*10+MIN(9LL,val(last,@"free")/1024);
                pending=[@{@"mode":@(mode),@"bucket":@(bucket),@"t":@(t)} mutableCopy];
            }
        }
    }
    [ring addObject:s];while(ring.count&&val(ring.firstObject,@"t")<t-60)[ring removeObjectAtIndex:0];
    while(_episodes.count&&(val(_episodes.firstObject,@"at")<=t-604800||val(_episodes.firstObject,@"at")>t))
        [_episodes removeObjectAtIndex:0];
    BOOL hot=val(s,@"p")>=2||val(s,@"block"),was=val(last,@"p")>=2||val(last,@"block");
    // A warning already present on the first reading is not a measured
    // transition. Short maintenance wakes used to consume all twelve slots.
    // Keep sampling and scheduling. Only defer creating the automatic replay.
    if(!hot){coldHot41=NO;awaiting41=NO;}
    if(hot&&!was){coldHot41=!last;awaiting41=YES;}
    BOOL workload=val(s,@"run")||val(s,@"wait")||val(s,@"matched");
    BOOL warm=t-segment41>=(coldHot41?60:6);
    BOOL ready=val(s,@"sample")&&(warm||workload);
    BOOL trigger=manual||(awaiting41&&ready&&(!edge||t-edge>120));
    BOOL delayed=!manual&&trigger&&coldHot41;
    if(trigger||(edge&&t-edge<=120))awaiting41=NO;
    // A second manual mark must not truncate the first event. Never append
    // to a replay restored from disk or across a gap in monitoring.
    liveCount=MIN(liveCount,_episodes.count);
    for(NSUInteger i=_episodes.count-liveCount;i<_episodes.count;i++){
        NSDictionary *prev=_episodes[i];long long age=t-val(prev,@"at");
        if(age<0||age>120)continue;
        _episodes[i]=@{@"at":prev[@"at"],@"flag":@(val(prev,@"flag")),@"late41":@(!!val(prev,@"late41")),@"rows":[prev[@"rows"] arrayByAddingObject:s]};
    }
    if(trigger){
        edge=t;[_episodes addObject:@{@"at":@(t),@"flag":@(manual),@"late41":@(delayed),@"rows":[ring copy]}];
        liveCount=MIN(12UL,liveCount+1);
        if(_episodes.count>12)[_episodes removeObjectAtIndex:0];
    }
    manual=NO;last=s;
    if(trigger||t-saved>=30||t<saved){saved=t;[self save];}
}
@end
