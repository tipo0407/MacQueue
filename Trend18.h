// In-memory observations only. No inspection of arguments, windows or files.
static BOOL language18(NSString *n){
    return [n containsString:@"language_server"]||[n containsString:@"language-server"]||[n hasSuffix:@"-lsp"]||[n isEqual:@"gopls"]||[n isEqual:@"sourcekit-lsp"];
}
static int code18(NSString *owner,NSString *label,NSString *parent,int runtime,BOOL detached){
    int a=[owner isEqual:@"Antigravity"]?0:[owner isEqual:@"Codex"]?1:[owner isEqual:@"Claude"]?2:-1;
    if(a<0)return -1;
    NSString *n=label.lowercaseString;int r=MQOther18;
    if(detached)r=MQDetached18;
    else if(language18(n))r=MQLanguage18;
    else if([n containsString:@"(renderer"]||[n hasSuffix:@" renderer"])r=MQRender18;
    else if([n containsString:@"(gpu"]||[n hasSuffix:@" gpu"])r=MQGPU18;
    else if([n containsString:@"(plugin"]||[n containsString:@"extension host"])r=MQExtension18;
    else if([n hasPrefix:@"agy-desktop"])r=MQBridge18;
    else if([@[@"antigravity",@"agy",@"codex",@"claude",@"claude-code"] containsObject:n])r=MQMain18;
    else if(runtime==10)r=MQNode18;
    else if(runtime==11)r=MQPython18;
    else if(runtime==12||runtime==13)r=MQBuild18;
    else if(runtime==25)r=MQBrowser18;
    else if([@[@"bash",@"sh",@"zsh",@"fish"] containsObject:n])r=MQShell18;
    else if(language18(parent.lowercaseString))r=MQWorker18;
    else if([n containsString:@"helper"])r=MQHelper18;
    return MQRoleCount18*a+r;
}
// Retain one low-water mark per minute and at most 10 completed intervals.
// Smooth high-water spikes by comparing the lows and the current footprint.
static long long highThreshold19(void){
    return MAX(2048LL,MIN(8192LL,ram14()/4));
}
static void trend18(NSMutableDictionary *v,NSDictionary *prev,int role,double t,double dt){
    v[@"role18"]=@(role);
    if(!prev[@"lows18"]||![prev[@"role18"] isEqual:@(role)]||![prev[@"parent"] isEqual:v[@"parent"]]||
       ![prev[@"up18"] isEqual:v[@"up18"]]||dt<=0||dt>10||[prev[@"rss"] boolValue])prev=nil;
    if([v[@"rss"] boolValue]||![v[@"ioValid"] boolValue]||![v[@"own"] boolValue])return;
    long long m=val(v,@"mem");
    if(m>=highThreshold19()){
        v[@"largeStart19"]=prev[@"largeStart19"]?:@(t);
        v[@"largeAge19"]=@((long long)(t-number(v[@"largeStart19"])));
        v[@"large19"]=@(val(v,@"largeAge19")>=300);
    }
    BOOL still=prev&&[prev[@"ioValid"] boolValue]&&[v[@"io"] isEqual:prev[@"io"]]&&
        number(v[@"ticks"])>=number(prev[@"ticks"])&&
        (number(v[@"ticks"])-number(prev[@"ticks"]))*nanosPerTick15()<=dt*2000000.&&
        llabs(m-val(prev,@"quietBase18"))<=16;
    v[@"quietStart18"]=still?prev[@"quietStart18"]:@(t);
    v[@"quietBase18"]=still?prev[@"quietBase18"]:@(m);
    long long quiet=(long long)(t-number(v[@"quietStart18"]));
    v[@"quietAge18"]=@(quiet);v[@"idle18"]=@(quiet>=300);
    v[@"since18"]=prev[@"since18"]?:@(t);
    double elapsed=t-number(v[@"since18"]);
    v[@"seen18"]=@((long long)elapsed);
    int minute=(int)(elapsed/60);
    NSArray *lows=prev[@"lows18"]?:@[];
    if(!prev||minute>val(prev,@"minute18")){
        if(prev){
            NSMutableArray *history=[lows mutableCopy];[history addObject:prev[@"low18"]];
            if(history.count>10)[history removeObjectAtIndex:0];lows=history;
        }
        v[@"low18"]=@(m);
    }else v[@"low18"]=@(MIN(m,val(prev,@"low18")));
    v[@"minute18"]=@(minute);v[@"lows18"]=lows;
    if(lows.count<10)return;
    long long start=[lows.firstObject longLongValue],last=start,delta=m-start;
    int rising=0;BOOL drop=NO;
    for(int i=1;i<=10;i++){
        long long current=i==10?val(v,@"low18"):[lows[i] longLongValue];
        if(current-last>=8)rising++;
        if(last-current>=MAX(64LL,last/10))drop=YES;
        last=current;
    }
    v[@"delta18"]=@(delta);
    long long threshold=MAX(256LL,MIN(1024LL,(start+3)/4));
    v[@"growth18"]=@(m>=512&&rising>=7&&!drop&&MIN(delta,last-start)>=threshold);
}
static void collect18(NSMutableDictionary *bins,NSMutableDictionary *v){
    NSString *key=[v[@"role18"] stringValue];if(!key)return;
    NSMutableDictionary *g=bins[key];if(!g){g=[NSMutableDictionary new];bins[key]=g;}
    long long m=val(v,@"mem");plus(g,@"m",m);plus(g,@"r",val(v,@"resident18"));peak(g,@"one",m);
    plus(g,@"n",1);plus(g,@"c",llround(number(v[@"cpu"])*10));
    if([v[@"rss"] boolValue])plus(g,@"f",1);
    if([v[@"idle18"] boolValue]){plus(g,@"i",1);plus(g,@"im",m);peak(g,@"is",val(v,@"quietAge18"));}
    if([v[@"large19"] boolValue]){plus(g,@"a",1);peak(g,@"as",val(v,@"largeAge19"));}
    if([v[@"growth18"] boolValue])plus(g,@"l",1);
    if(val(v,@"delta18")>0)peak(g,@"d",val(v,@"delta18"));
    if([v[@"eligible"] boolValue])plus(g,@"e",1);
}
