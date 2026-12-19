// Only the app writes this file. A single atomic snapshot holds both the
// installation secret and bounded samples. No command text or paths.
static NSString *modelPath30(void){ return file(@"predictions-v30.json"); }
static BOOL writeModel30(NSDictionary *d) {
    if(!saveJSON(d,modelPath30()))return NO;
    return chmod(modelPath30().fileSystemRepresentation,0600)==0;
}
static BOOL prepare30(BOOL clear){
    @synchronized([NSProcessInfo processInfo]){
        NSDictionary *old=loadJSON(modelPath30());
        if(!clear&&val(old,@"schema")==1&&matches(old[@"secret"],@"^[a-f0-9]{64}$")&&matches(old[@"epoch"],@"^[A-F0-9-]{36}$")&&[old[@"profiles"] isKindOfClass:NSDictionary.class])return YES;
        unsigned char b[32];arc4random_buf(b,sizeof b);
        NSMutableString *s=[NSMutableString new];for(int i=0;i<32;i++)[s appendFormat:@"%02x",b[i]];
        return writeModel30(@{@"schema":@1,@"secret":s,@"epoch":NSUUID.UUID.UUIDString,@"profiles":@{}});
    }
}
static BOOL active30(NSDictionary *c){
    return track21(c)&&val(c,@"collect")&&val(c,@"predict30")&&(val(c,@"on")||(monitor21(c)&&val(c,@"shadow30")));
}
static void learn30(NSArray *samples,NSDictionary *ctl,double now){
    if(!samples.count||!active30(ctl))return;
    @synchronized([NSProcessInfo processInfo]){
        NSDictionary *current=loadJSON(file(@"control.json"));
        if(!active30(current)||![current[@"scope20"] isEqual:ctl[@"scope20"]])return;
        NSDictionary *model=loadJSON(modelPath30());
        if(val(model,@"schema")!=1||!matches(model[@"secret"],@"^[a-f0-9]{64}$"))return;
        NSMutableDictionary *profiles=[NSMutableDictionary new];
        NSMutableArray *applied=[NSMutableArray new];
        NSDictionary *old=Dict(model[@"profiles"]);
        for(NSString *k in old){
            if(!matches(k,@"^[0-9a-f]{64}$")||![old[k] isKindOfClass:NSArray.class])continue;
            NSMutableArray *window=[NSMutableArray new];
            for(id r in old[k]){
                long long at=val(Dict(r),@"at"),m=val(Dict(r),@"m");
                if(at>now||now-at>=14*86400||m<=0||m>1048576)continue;
                [window addObject:@{@"at":@(at),@"m":@(m)}];
                if(window.count>8)[window removeObjectAtIndex:0];
            }
            if(window.count)profiles[k]=window;
        }
        for(NSDictionary *s in samples){
            NSDictionary *r=s[@"entry"];NSMutableDictionary *q=s[@"record"];
            NSString *k=r[@"key30"];
            if(!matches(k,@"^[0-9a-f]{64}$")||![model[@"epoch"] isEqual:r[@"epoch30"]]||val(Dict(current[@"links"]),r[@"app"])!=1)continue;
            NSMutableArray *a=profiles[k]?:[NSMutableArray new];
            [a addObject:@{@"at":@((long long)now),@"m":q[@"m"]}];
            if(a.count>8)[a removeObjectAtIndex:0];
            profiles[k]=a;[applied addObject:q];
        }
        if(!applied.count)return;
        if(profiles.count>256){
            NSArray *keys=[profiles keysSortedByValueUsingComparator:^NSComparisonResult(NSArray *a,NSArray *b){return [a.lastObject[@"at"] compare:b.lastObject[@"at"]];}];
            [profiles removeObjectsForKeys:[keys subarrayWithRange:NSMakeRange(0,keys.count-256)]];
        }
        if(writeModel30(@{@"schema":@1,@"epoch":model[@"epoch"],@"secret":model[@"secret"],@"profiles":profiles}))
            for(NSMutableDictionary *q in applied)q[@"saved30"]=@1;
    }
}
// Snapshot of recent calls in this launch. Never sum across overlapping scans.
static void forecast30(NSMutableDictionary *a,NSDictionary *e,NSMutableDictionary *q,NSDictionary *ctl,NSMutableArray *batch,NSMutableDictionary *counts,double now) {
    if(!val(e,@"mode30"))return;
    [a addEntriesFromDictionary:selectNumbers(e,@[@"mode30",@"managed30",@"samples30",@"estimate30",@"reserve30",@"reason30",@"budget30",@"fallback30"])];
    if(!active30(ctl))return;
    if(val(a,@"rss"))q[@"rss31"]=@1;
    if(val(a,@"conflict20"))q[@"ambiguous31"]=@1;
    if(q[@"rss31"]||q[@"ambiguous31"])q[@"uncertain"]=@1;
    if(q[@"rss31"])a[@"rss31"]=@1;
    if(q[@"ambiguous31"])a[@"ambiguous31"]=@1;
    if(val(a,@"phase")==2&&val(a,@"n")&&val(a,@"mem")){
        if(!q[@"first30"])q[@"first30"]=@(now);
        q[@"last30"]=@(now);
    }
    BOOL valid=val(a,@"phase")==3&&val(q,@"m")&&val(q,@"m")<=1048576&&!q[@"uncertain"]&&q[@"first30"]&&
        number(q[@"last30"])-number(q[@"first30"])>=.5&&number(q[@"last30"])<=number(e[@"post"])&&
        number(e[@"post"])-number(q[@"last30"])<8&&now-number(e[@"post"])<30;
    if(valid&&!q[@"saved30"]&&e[@"key30"])[batch addObject:@{@"entry":e,@"record":q}];
    if(q[@"saved30"]||valid)a[@"scored30"]=@1;
    BOOL shadow=val(e,@"mode30")==1;
    if(shadow)plus(counts,@"sim30",1);
    if(val(e,@"reason30"))plus(counts,shadow?@"would30":@"queued30",1);
    if(val(e,@"reason30")==1)plus(counts,@"budgetWait30",1);
    if(q[@"saved30"]||valid){
        plus(counts,@"observed30",1);
        if(val(e,@"estimate30")){
            plus(counts,@"tested30",1);
            plus(counts,@"absErr30",llabs(val(q,@"m")-val(e,@"estimate30")));
            if(val(q,@"m")>val(e,@"reserve30"))plus(counts,@"over30",1);
        }
    }
    if(val(e,@"estimate30"))plus(counts,@"known30",1);
}
