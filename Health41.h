// Local health checks never run an external client's hooks or repair settings.
// The previous run's close marker is meaningful only after acquiring running.lock.
enum { MQStarted41=1, MQClosed41=2, MQMenuQuit41=3 };
static BOOL lifecycle41(int state,long long now){
    return saveJSON(@{@"v":@1,@"state":@(state),@"at":@(now)},file(@"lifecycle-v41.json"));
}
static int priorRun41(NSDictionary *d){
    long long k=val(d,@"state");
    return val(d,@"v")==1&&k>=1&&k<=3&&val(d,@"at")?(int)k:0;
}
static int linked41(NSDictionary *links){
    int mask=0;
    for(int i=0;i<3;i++)if(integer(links[key(i)])==1)mask|=1<<i;
    return mask;
}
static int recommendation41(long long ramMiB){return ramMiB>0&&ramMiB<=16384?0:1;}
static NSString *previousText41(int state){
    if(state==MQMenuQuit41)return MQText(@"Last exit from the menu",@"上次从菜单退出");
    if(state==MQClosed41)return MQText(@"Last run ended normally",@"上次正常退出");
    if(state==MQStarted41)return MQText(@"No clean exit recorded last time",@"上次没有完整退出记录");
    return MQText(@"First check on this version",@"本版首次检查");
}
static BOOL handler41(id raw,NSString *command){
    NSDictionary *h=Dict(raw);
    return [h[@"command"] isEqual:command]&&[h[@"type"] isEqual:@"command"]&&
           (!h[@"timeout"]||val(h,@"timeout")>0);
}
static BOOL validHook41(NSDictionary *d,int i){
    if(!d||[Dict(d)[@"disableAllHooks"] isEqual:@YES])return NO;
    NSDictionary *g=Dict(d[i==2?@"macqueue-local-v1":@"hooks"]);
    if([g[@"enabled"] isEqual:@NO])return NO;
    NSString *cmd=FORMAT(@"/usr/bin/perl -f \"$HOME/Library/Application Support/MacQueue/Agent.pl\" hook %@",key(i));
    NSString *matcher=i==2?@"^(run_command|invoke_subagent)$":@"^(Bash|Agent|Task|spawn_agent)$";
    for(NSString *event in @[@"PreToolUse",@"PostToolUse",@"PostToolUseFailure",@"SessionStart",@"PreInvocation",@"Stop"]){
        BOOL lifecycle=![event containsString:@"ToolUse"];
        if((lifecycle&&i!=2)||([event hasSuffix:@"Failure"]&&i!=0))continue;
        if(![g[event] isKindOfClass:NSArray.class])return NO;
        int count=0;
        for(id item in g[event]){
            if(lifecycle){if(handler41(item,cmd))count++;continue;}
            NSDictionary *group=Dict(item);
            if(![group[@"hooks"] isKindOfClass:NSArray.class])continue;
            for(id h in group[@"hooks"])if([Dict(h)[@"command"] isEqual:cmd]){
                if(![group[@"matcher"] isEqual:matcher]||!handler41(h,cmd))return NO;
                count++;
            }
        }
        if(count!=1)return NO;
    }
    return YES;
}
static int checkHooks41(int mask,NSString *home,NSString *bundleScript){
    if(!mask)return 0;
    NSString *local=join(home,@"Library/Application Support/MacQueue/Agent.pl");
    if(!goodFile(local)||![NSFileManager.defaultManager contentsEqualAtPath:local andPath:bundleScript])return mask;
    int failed=0;
    for(int i=0;i<3;i++)if(mask&(1<<i)){
        NSString *path=join(home,[configPath(i) substringFromIndex:2]);
        if(!validHook41(loadJSON(path),i))failed|=1<<i;
    }
    return failed;
}
static BOOL freshScan41(NSDictionary *r,long long now){
    return r[@"groups17"]&&val(r,@"count")>0&&fabs(number(r[@"wall"])-now)<=10;
}
static BOOL recentPair41(NSDictionary *r,NSString *client,long long now){
    long long proof=val(Dict(r[@"checked20"]),client),kind=val(Dict(r[@"evidence20"]),client);
    return (kind==5||kind==6)&&proof&&proof<=now+1&&now-proof<=900&&fabs(number(r[@"wall"])-now)<=10;
}
static BOOL monitorLost41(BOOL on,long long since,NSDictionary *r,long long now){
    return on&&since&&now-since>=12&&!freshScan41(r,now);
}
static NSString *healthState41(BOOL writeOK,BOOL scanLost,int bad,BOOL interrupted,BOOL paused){
    if(!writeOK)return MQText(@"Check local storage",@"请检查本机存储权限");
    if(scanLost)return MQText(@"Resource samples interrupted",@"资源采样中断");
    if(bad)return MQText(@"Check client hooks",@"请检查客户端钩子");
    if(interrupted)return MQText(@"Previous run interrupted",@"上次退出未确认");
    if(paused)return MQText(@"Resource monitor paused",@"资源监测已暂停");
    return nil;
}
