// Sampled physical footprint. A sustained role-level baseline can span multiple
// processes. It says nothing about leaks, ownership of an individual byte or
// whether a specific process is safe to close.
static BOOL core31(int x){
    return x==MQMain18||x==MQRender18||x==MQGPU18||x==MQLanguage18||
           x==MQExtension18||x==MQBridge18||x==MQHelper18;
}
static long long floorLimit31(long long ram){return MAX(1024LL,MIN(4096LL,ram/8));}
static NSDictionary *baseline31(NSArray *agents,NSMutableDictionary *windows,double now,long long ram){
    NSMutableDictionary *out=[NSMutableDictionary new];
    for(int ix=0;ix<3;ix++){
        NSString *key=clients31()[ix];
        long long total=0,py=0,other=0;BOOL seen=NO,bad=NO;
        NSMutableDictionary *sample=[@{@"t":@(now)} mutableCopy];
        for(NSDictionary *row in agents){
            if(!row[@"role18"]||!val(row,@"own"))continue;
            int code=(int)val(row,@"role18"),x=code%MQRoleCount18;
            if(code/MQRoleCount18!=ix||x==MQDetached18)continue;
            seen=YES;
            if(val(row,@"rss")){bad=YES;continue;}
            long long m=val(row,@"mem");
            if(core31(x)){total+=m;plus(sample,@(x).stringValue,m);}
            else if(x==MQPython18)py+=m;else other+=m;
        }
        NSMutableArray *history=windows[key]?:[NSMutableArray new];
        if(!seen||bad){[windows removeObjectForKey:key];if(!seen)continue;}
        NSMutableDictionary *v=[@{@"at":@((long long)now),@"base":@(total),@"py":@(py),@"work":@(other),@"limit":@(floorLimit31(ram))} mutableCopy];
        out[key]=v;
        if(bad){v[@"partial"]=@1;continue;}
        double prev=number([history lastObject][@"t"]);
        if(now<=prev||now-prev>10)[history removeAllObjects];
        sample[@"base"]=@(total);[history addObject:sample];windows[key]=history;
        // Keep one reading at or before the left edge of the window.
        while(history.count>1&&(number(history[1][@"t"])<=now-300||history.count>400))[history removeObjectAtIndex:0];
        long long elapsed=(long long)(now-number([history firstObject][@"t"]));
        v[@"sec"]=@(MIN(300LL,elapsed));
        if(elapsed<300)continue;
        long long floor=total,best=0;int role=0;
        for(NSDictionary *a in history)floor=MIN(floor,val(a,@"base"));
        for(int x=0;x<MQRoleCount18;x++)if(core31(x)){
            NSString *k=@(x).stringValue;long long low=val(sample,k);
            if(low<=best)continue;
            for(NSDictionary *a in history){low=MIN(low,val(a,k));if(!low)break;}
            if(low>best){role=x;best=low;}
        }
        v[@"floor"]=@(floor);v[@"role"]=@(role);v[@"low"]=@(best);
        v[@"high"]=@(floor>=floorLimit31(ram));
        v[@"quiet"]=@(py+other<384);
    }
    return out;
}
static NSDictionary *safeBase31(id raw){
    NSMutableDictionary *out=[NSMutableDictionary new];
    for(NSString *k in clients31()){
        NSDictionary *v=Dict(Dict(raw)[k]);
        if(!val(v,@"at")||val(v,@"at")>4102444800LL)continue;
        NSMutableDictionary *z=selectNumbers(v,@[@"at",@"base",@"py",@"work",@"limit",@"partial",@"sec",@"floor",@"low",@"high",@"quiet",@"peak",@"highSec",@"quietWarnSec"]);
        if(v[@"role"]&&val(v,@"role")<MQRoleCount18&&core31((int)val(v,@"role")))z[@"role"]=@(val(v,@"role"));
        out[k]=z;
    }
    return out;
}
static NSDictionary *combineBase31(NSDictionary *old,NSDictionary *next,BOOL rollup,int secs,BOOL pressure){
    NSMutableDictionary *out=[safeBase31(old) mutableCopy];
    NSDictionary *newRows=safeBase31(next);
    for(NSString *k in newRows){
        NSDictionary *a=out[k],*b=newRows[k];
        NSMutableDictionary *v=[(val(a,@"at")>val(b,@"at")?a:b) mutableCopy];
        v[@"peak"]=@(MAX(val(a,@"peak"),MAX(val(b,@"peak"),val(b,@"floor"))));
        BOOL high=val(b,@"high")&&val(b,@"sec")==300&&!val(b,@"partial");
        v[@"highSec"]=@(val(a,@"highSec")+(rollup?val(b,@"highSec"):high?secs:0));
        v[@"quietWarnSec"]=@(val(a,@"quietWarnSec")+(rollup?val(b,@"quietWarnSec"):high&&pressure&&val(b,@"quiet")?secs:0));
        out[k]=v;
    }
    return out;
}
static NSString *unit31(long long n){return n>=1024?FORMAT(@"%.2f GiB",n/1024.):FORMAT(@"%lld MiB",n);}
static NSString *roleLow31(NSDictionary *v){
    return val(v,@"low")&&v[@"role"]?FORMAT(@"%@ %@",role18((int)val(v,@"role")),unit31(val(v,@"low"))):@"—";
}
static NSString *baseLine31(NSDictionary *v){
    if(val(v,@"partial"))return MQText(@"Incomplete footprint · Baseline paused",@"足迹数据不完整 · 常驻诊断暂停");
    if(val(v,@"sec")<300)return FORMAT(MQText(@"Core %@ · Baseline %lld/300 s · Python %@ · Other workers %@",@"常驻组件 %@ · 观察 %lld/300 秒 · Python %@ · 其他工作进程 %@"),unit31(val(v,@"base")),val(v,@"sec"),unit31(val(v,@"py")),unit31(val(v,@"work")));
    return FORMAT(MQText(@"5m floor %@ · %@ · Python %@ · Other workers %@",@"5 分钟常驻下限 %@ · %@ · Python %@ · 其他工作进程 %@"),unit31(val(v,@"floor")),roleLow31(v),unit31(val(v,@"py")),unit31(val(v,@"work")));
}
static void renderBase31(NSMutableString *h,NSDictionary *baseStats){
    NSDictionary *apps=safeBase31(baseStats);if(!apps.count)return;
    [h appendString:MQText(@"<h3>Persistent app memory · Last readings</h3>",@"<h3>常驻内存诊断 · 各应用最近读数</h3>")];
    for(int i=0;i<3;i++){
        NSDictionary *v=apps[clients31()[i]];if(!v.count)continue;
        [h appendFormat:@"<p><b>%@ · %@</b>　%@<br>%@",app18(i),whenText(val(v,@"at")),baseLine31(v),val(v,@"high")?(val(v,@"quiet")?MQText(@"High baseline with light workers. Review open workspaces.",@"常驻偏高且工作进程占用较低，可检查闲置工作区。"):MQText(@"High baseline alongside worker memory.",@"常驻偏高，工作进程也有占用。")):@""];
        [h appendFormat:MQText(@" Daily peak floor %@ · Threshold %@ · High %@ · High during pressure with light workers %@</p>",@" 当日最高常驻下限 %@ · 阈值 %@ · 超阈值 %@ · 工作进程占用低且系统有压力时超阈值 %@</p>"),val(v,@"peak")?unit31(val(v,@"peak")):@"—",unit31(val(v,@"limit")),duration(val(v,@"highSec")),duration(val(v,@"quietWarnSec"))];
    }
    [h appendString:MQText(@"<p>Floor is the lowest observed core footprint over five continuous minutes. Core includes the app, renderers, language server and helpers. The leading role is part of that total. Workers below 384 MiB count as light. A high floor cannot establish a leak or safe reclaimable memory.</p>",@"<p>常驻下限取连续 5 分钟内主程序、渲染、语言服务器及辅助组件的合计足迹最低值。首要角色也取同期最低值，包含在常驻组件中。工作进程合计低于 384 MiB 视为低占用。常驻偏高无法证明泄漏或可安全回收。</p>")];
}
