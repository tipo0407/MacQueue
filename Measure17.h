@implementation MQProcesses
-(NSDictionary*)measure:(NSDictionary*)rows time:(double)t cores:(int)cores{
    NSMutableDictionary *next=[NSMutableDictionary new],*groups=[NSMutableDictionary new],*cats=[NSMutableDictionary new];
    NSMutableArray *orphans=[NSMutableArray new],*items=[NSMutableArray new];
    long long memoryLimit=MAX(512LL,ram14()/20);
    double cpuLimit=MAX(5.,50./MAX(1,cores));
    NSMutableDictionary *roles=[NSMutableDictionary new];NSMutableArray *agents=[NSMutableArray new];
    int growing=0,idle=0,eligible=0,large=0;NSDictionary *worst=nil,*biggest=nil;
    double dt=t-prevTime;BOOL continuous=dt>0&&dt<=10;
    for(NSNumber *pid in rows){@autoreleasepool{
        NSDictionary *row=rows[pid],*prev=prior[pid];
        NSString *name=row[@"name"];
        if(!continuous||!same17(prev,row))prev=nil;
        NSMutableDictionary *record=[row mutableCopy];
        NSDictionary *parent=row;NSString *owner=nil;
        int cat=groupID17(name),runtime=cat;
        for(int d=0;d<32&&parent;d++){
            NSString *label=parent[@"name"];
            owner=owner15(label);if(owner){cat=groupID17(label);break;}
            int kind=groupID17(label);
            if(kind==4||kind==5||kind==6||kind==7||kind==8||kind==9||kind==14||kind==21||kind==23){cat=kind;break;}
            NSDictionary *up=rows[parent[@"parent"]];
            if(!up||[up[@"start"] longLongValue]>[parent[@"start"] longLongValue]||[up[@"uid"] intValue]!=[row[@"uid"] intValue])break;
            parent=up;
        }
        if(!owner&&[row[@"agLanguage18"] boolValue]){owner=@"Antigravity";cat=1;}
        if(cat==28)owner=nil;
        // Charge each process once. Keep the provider and its worker class
        // distinct without exposing names or introducing arbitrary report keys.
        if(cat>=1&&cat<=3&&runtime>=10&&runtime<=13)cat=29+3*(cat-1)+MIN(2,runtime-10);
        BOOL own=!row[@"own"]||[row[@"own"] boolValue];
        if(!own&&!cat)cat=19;
        NSString *group=cat?groupTitle17(cat):name;
        double cpu=prev?MIN(100.,100.*nanosPerTick15()*MAX(0.,number(row[@"ticks"])-number(prev[@"ticks"]))/(1e9*dt*MAX(1,cores))):0.;
        if(row[@"estimate"])cpu=number(row[@"estimate"]);
        record[@"cpu"]=@(cpu);record[@"group"]=group;record[@"pid"]=pid;
        if(val(row,@"mem")>=memoryLimit)record[@"bigSince"]=prev[@"bigSince"]?:@(t);
        if(cpu>=cpuLimit)record[@"busySince"]=prev[@"busySince"]?:@(t);
        BOOL big=record[@"bigSince"]&&t-number(record[@"bigSince"])>=8;
        BOOL hotCPU=record[@"busySince"]&&t-number(record[@"busySince"])>=8;
        if(big||hotCPU)record[@"heavy"]=big&&hotCPU?MQText(@"CPU + memory",@"CPU + 内存"):big?MQText(@"Memory",@"内存"):@"CPU";
        if(!limited21&&own&&isTool15(name)){
            if(owner){record[@"origin"]=owner;record[@"parentBirth"]=rows[row[@"parent"]][@"start"]?:@0;}
            else if([row[@"parent"] intValue]==1&&prev[@"origin"]&&[prev[@"parentBirth"] longLongValue]>0){
                NSDictionary *oldParent=rows[prev[@"parent"]];
                if(prev[@"lost"]||!oldParent||![oldParent[@"start"] isEqual:prev[@"parentBirth"]]){
                    record[@"origin"]=prev[@"origin"];record[@"parentBirth"]=prev[@"parentBirth"];
                    record[@"lost"]=prev[@"lost"]?:@(t);
                    record[@"idleSince"]=prev[@"idleSince"]&&quiet17(prev,row,dt)?prev[@"idleSince"]:@(t);
                    long age=(long)(t-number(record[@"lost"])),idle=(long)(t-number(record[@"idleSince"]));
                    if(age>=30){
                        record[@"age"]=@(age);record[@"app"]=prev[@"origin"];record[@"idle"]=@(idle);
                        NSString *why=hotCPU?MQText(@"Active CPU",@"CPU 活跃"):idle<60?FORMAT(MQText(@"Quiet %ld / 60 s",@"静置 %ld / 60 秒"),idle):guard17(row);
                        record[@"why"]=why?:MQText(@"Ready for review",@"可确认退出");
                        record[@"eligible"]=@(!why);[orphans addObject:record];
                    }
                }
            }
        }
        if(own&&(owner||record[@"lost"])){
            NSDictionary *up=rows[row[@"parent"]];record[@"up18"]=up[@"start"]?:@0;
            int role=code18(owner?:record[@"origin"],name,up[@"name"],runtime,record[@"lost"]!=nil);
            if(role>=0){
                if(limited21){
                    record[@"role18"]=@(role);[agents addObject:record];
                    next[pid]=record;continue;
                }
                trend18(record,prev,role,t,dt);
                if(val(record,@"large19")){
                    large++;
                    if(!biggest||val(record,@"mem")>val(biggest,@"mem"))biggest=record;
                }
                if([record[@"growth18"] boolValue]){
                    growing++;
                    if(!worst||val(record,@"delta18")>val(worst,@"delta18"))worst=record;
                }
                if([record[@"idle18"] boolValue])idle++;
                if([record[@"eligible"] boolValue])eligible++;
                collect18(roles,record);[agents addObject:record];
            }
        }
        next[pid]=record;
        if(limited21)continue;
        [items addObject:record];
        NSString *key=@(cat).stringValue;
        NSMutableDictionary *g=groups[group],*c=cats[key];
        if(!g){g=[@{@"name":group,@"cpu":@0,@"mem":@0} mutableCopy];groups[group]=g;}
        if(!c){c=[NSMutableDictionary new];cats[key]=c;}
        long long bytes=row[@"bytes"]?[row[@"bytes"] longLongValue]:(val(row,@"mem")<<20);
        for(NSMutableDictionary *a in @[g,c]){
            a[@"bytes"]=@([a[@"bytes"] longLongValue]+bytes);
            a[@"cpu"]=@(MIN(100.,number(a[@"cpu"])+cpu));plus(a,@"n",1);
            if(record[@"heavy"])plus(a,@"busy",1);
            if([row[@"rss"] boolValue])plus(a,@"f",1);
        }
        g[@"mem"]=@(([g[@"bytes"] longLongValue]+524288)>>20);
    }}
    NSMutableDictionary *numeric=[NSMutableDictionary new];
    for(NSString *key in cats){
        NSDictionary *c=cats[key];
        numeric[key]=@{@"m":@(([c[@"bytes"] longLongValue]+524288)>>20),@"c":@(llround(10*number(c[@"cpu"]))),@"n":c[@"n"],@"busy":c[@"busy"]?:@0,@"f":c[@"f"]?:@0};
    }
    prior=next;prevTime=t;
    if(limited21)return @{@"time":@(t),@"agents18":agents};
    return @{@"cpu":rank15(groups,@"cpu"),@"mem":rank15(groups,@"mem"),@"suspects":orphans,@"time":@(t),@"count":@(rows.count),
        @"roles18":roles,@"agents18":agents,@"large19":@(large),@"biggest19":biggest?:@{},@"growing18":@(growing),@"idle18":@(idle),@"eligible18":@(eligible),@"worst18":worst?:@{},
        @"items":items,@"groups":groups.allValues,@"groups17":numeric,@"wired":@(wired17()),@"compressed":@(compressed15())};
}
-(void)scan{
    if(self.busy)return;
    self.busy=YES;
    NSUInteger generation=self.generation21;
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_UTILITY,0),^{@autoreleasepool{
        NSDictionary *ctl=loadJSON(file(@"control.json"));
        BOOL full=ctl&&monitor21(ctl),trace=track21(ctl);
        NSDictionary *doc=trace?loadJSON(file(@"tasks20.json")):nil;
        int skipped=0;
        double wall=NSDate.date.timeIntervalSince1970;
        NSDictionary *rows=full?all17(&skipped):children21(ctl,doc,wall);
        if(limited21==full||fabs(wall-number(self.report[@"wall"]))>10)self->prior=nil;
        limited21=!full;
        double now=NSProcessInfo.processInfo.systemUptime;
        NSMutableDictionary *r=rows?[[self measure:rows time:now cores:(int)NSProcessInfo.processInfo.activeProcessorCount] mutableCopy]:[NSMutableDictionary new];
        if(!peaks20||!trace)peaks20=[NSMutableDictionary new];
        [r addEntriesFromDictionary:traceSample20(rows?self->prior:nil,r[@"agents18"],ctl,doc,peaks20,wall)];
        if(trace&&ctl[@"scope20"])r[@"scoreScope31"]=ctl[@"scope20"];
        if(!full||!rows||generation!=baselineGeneration31||!windows31)windows31=[NSMutableDictionary new];
        baselineGeneration31=generation;
        if(full&&rows)r[@"baseline31"]=baseline31(r[@"agents18"],windows31,wall,ram14());
        if(!full)[r removeObjectForKey:@"agents18"];
        r[@"wall"]=@(wall);r[@"skipped"]=@(skipped);
        dispatch_async(dispatch_get_main_queue(),^{
            if(generation==self.generation21)self.report=r;
            self.busy=NO;
        });
    }});
}
// Only a local confirmed row from this scanner can reach this method.
// Do not use report files, a supplied PID or a past scan alone to signal a process.
-(BOOL)requestExit:(NSDictionary*)target{
    NSDictionary *live=self.report;
    double age=NSProcessInfo.processInfo.systemUptime-number(live[@"time"]);
    if(live[@"wall"]&&fabs(NSDate.date.timeIntervalSince1970-number(live[@"wall"]))>7)return NO;
    if(age<0||age>7||![target[@"eligible"] boolValue])return NO;
    for(NSDictionary *v in live[@"suspects"]){
        if(![v[@"eligible"] boolValue]||!same17(target,v)||![target[@"idleSince"] isEqual:v[@"idleSince"]]||val(v,@"idle")<60)continue;
        pid_t pid=[v[@"pid"] intValue];
        if(guard17(v))return NO;
        NSDictionary *r=readProcess17(pid);
        if(!same17(v,r)||![r[@"own"] boolValue]||[r[@"tty"] boolValue]||val(r,@"parent")!=1||!quiet17(v,r,age))return NO;
        return kill(pid,SIGTERM)==0;
    }
    return NO;
}
@end
static NSString *shortName15(NSString *name){if(!name.length)return @"—";return name.length<=16?name:[[name substringWithRange:[name rangeOfComposedCharacterSequencesForRange:NSMakeRange(0,14)]] stringByAppendingString:@"…"];}
