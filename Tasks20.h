// The hook confirms a call. Process accounting is always an inference.
// Use only a same-user path to the specific observed client. Never read argv,
// env, conversation transcripts or an agent's files to assign a process.
static BOOL worker20(int role){
    return role==MQPython18||role==MQNode18||role==MQBuild18||role==MQBrowser18||role==MQShell18;
}
static BOOL compatible20(long long kind,int role,NSString *name){
    if(kind>=1&&kind<=6)return role==MQPython18;
    if(kind==7||kind==11)return role==MQBuild18||role==MQNode18||[name.lowercaseString isEqual:@"make"]||[name.lowercaseString isEqual:@"gmake"];
    if(kind==9)return role==MQBrowser18||role==MQNode18;
    if(kind==12||kind==10)return role==MQNode18;
    return NO;
}
static BOOL client20(NSDictionary *p,int app){
    if(!val(p,@"own")||!p[@"start"])return NO;
    NSString *n=[p[@"name"] lowercaseString];
    return app==0?(val(p,@"agLanguage18")||[n isEqual:@"agy"]):app==1?[n isEqual:@"codex"]:[n isEqual:@"claude"]||[n isEqual:@"claude-code"];
}
static int rank20(NSDictionary *task,NSDictionary *v,NSDictionary *tree,int app){
    NSNumber *root=task[@"client"];
    NSDictionary *anchor=tree[root];
    if(!client20(anchor,app)||number(anchor[@"start"])/1e6>number(task[@"pre"]))return 0;
    double go=number(task[@"go"]),end=number(task[@"post"]);
    if(val(task,@"phase")==1||!go||go<number(task[@"pre"])||val(task,@"phase")==5)return 0;
    BOOL found=NO;NSDictionary *r=v;
    for(int d=0;d<40&&r;d++){
        if([r[@"pid"] isEqual:root])return found?1:0;
        if(!val(r,@"own")||!r[@"start"]||!r[@"role18"]||val(r,@"role18")/MQRoleCount18!=app||client20(r,app))return 0;
        double birth=number(r[@"start"])/1e6;
        int role=(int)val(r,@"role18")%MQRoleCount18;
        if(compatible20(val(task,@"kind"),role,r[@"name"])&&birth>=go&&birth-go<=15&&(!end||birth<=end))found=YES;
        NSDictionary *up=tree[r[@"parent"]];
        if(!up||number(up[@"start"])>number(r[@"start"])||![up[@"uid"] isEqual:r[@"uid"]])return 0;
        r=up;
    }
    return 0;
}
static NSDictionary *traceSample20(NSDictionary *tree,NSArray *agents,NSDictionary *ctl,NSDictionary *doc,NSMutableDictionary *peaks,double now){
    BOOL tracking=track21(ctl);
    BOOL valid=tracking&&[ctl[@"scope20"] isKindOfClass:NSString.class]&&[ctl[@"scope20"] isEqual:doc[@"scope"]];
    NSMutableDictionary *s=[@{@"at":@((long long)now)} mutableCopy];
    NSMutableDictionary *byID=[NSMutableDictionary new],*proof=[NSMutableDictionary new];
    NSMutableArray *tasks=[NSMutableArray new];NSArray *names=@[@"google",@"codex",@"claude"];
    s[@"track21"]=@(tracking);s[@"monitor21"]=@(monitor21(ctl));s[@"schedule21"]=@(!!val(ctl,@"on"));
    for(NSString *p in names)s[p]=@(val(Dict(ctl[@"links"]),p)!=1?0:tracking?2:ctl[@"track21"]?9:!val(ctl,@"on")?1:8);
    if(valid)for(id item in Dict(doc[@"items"]).allValues){
        NSDictionary *e=Dict(item);NSString *p=e[@"app"];if(!p||![names containsObject:p]||val(Dict(ctl[@"links"]),p)!=1)continue;
        int app=(int)[names indexOfObject:p];
        double age=now-number(e[@"at"]);long long lane=val(e,@"lane"),phase=val(e,@"phase");
        if(age< -1||age>86400||!val(e,@"seq")||!val(e,@"ordinal")||!val(e,@"client")||!val(e,@"pre")||lane<1||lane>2||!phase||phase>5||val(e,@"kind")>12)continue;
        if((phase==3||phase==4)&&(!val(e,@"post")||number(e[@"post"])<number(e[@"go"])))continue;
        // Keep the freshest paired evidence for this lane even while the next call starts.
        long long score=age>900?7:(phase==3||phase==4?4:2)+lane;

        if(!proof[p]||(score!=7&&(val(s,p)==7||score>val(s,p)))){
            s[p]=@(score);proof[p]=e[@"at"];
        }else if(val(s,p)==score&&number(e[@"at"])>number(proof[p]))proof[p]=e[@"at"];
        NSNumber *num=e[@"seq"];
        BOOL stale=(phase==1&&age>14600)||(phase==2&&age>1800);
        NSMutableDictionary *v=[@{@"name":kind20(val(e,@"kind")),@"id":num,@"agent":e[@"ordinal"],@"group":@(val(e,@"group")),@"app":@(app),@"kind":@(val(e,@"kind")),@"lane":@(lane),@"phase":@(stale?6:phase),@"at":@((long long)number(e[@"at"])),@"mem":@0,@"cpu":@0,@"n":@0,@"py":@0,@"pids":[NSMutableArray new],@"raw":e} mutableCopy];
        if(matches(e[@"short"],@"^[a-fA-F0-9]{8}$"))v[@"short"]=e[@"short"];
        if(matches(e[@"script"],@"^[a-zA-Z0-9_][a-zA-Z0-9_.-]{0,43}\\.py$"))v[@"name"]=e[@"script"];
        v[@"start40"]=@(val(e,@"pre"));
        if(val(e,@"solo40")&&number(e[@"go"])>number(e[@"pre"]))
            v[@"soloMs40"]=@(llround((number(e[@"go"])-number(e[@"pre"]))*1000));
        [tasks addObject:v];byID[num]=v;
    }
    for(NSNumber *k in peaks.allKeys)if(!byID[k])[peaks removeObjectForKey:k];
    NSMutableArray *unknown=[NSMutableArray new];
    for(NSMutableDictionary *v in agents){
        if(!val(v,@"own")||!v[@"start"])continue;
        for(NSString *k in @[@"agent20",@"task20",@"label20",@"conflict20"])[v removeObjectForKey:k];
        int app=(int)val(v,@"role18")/MQRoleCount18,role=(int)val(v,@"role18")%MQRoleCount18;
        if(app>2||(!worker20(role)&&![@[@"make",@"gmake"] containsObject:v[@"name"]]))continue;
        NSMutableDictionary *chosen=nil;int hits=0;
        if(app==0&&role==MQPython18)plus(s,@"pyPeak",val(v,@"mem"));
        if(!tracking || val(Dict(ctl[@"links"]),names[app])!=1)continue;
        for(NSMutableDictionary *a in tasks){
            if(val(a,@"app")!=app||!rank20(a[@"raw"],v,tree,app))continue;
            if(hits){chosen[@"conflict20"]=@1;a[@"conflict20"]=@1;}
            hits++;chosen=a;
        }
        if(hits==1){
            v[@"agent20"]=chosen[@"agent"];v[@"task20"]=chosen[@"id"];v[@"label20"]=chosen[@"name"];
            plus(chosen,@"n",1);plus(chosen,@"mem",val(v,@"mem"));
            chosen[@"cpu"]=@(MIN(100.,number(chosen[@"cpu"])+number(v[@"cpu"])));
            if(val(v,@"rss"))chosen[@"rss"]=@1;
            if(role==MQPython18){plus(chosen,@"py",val(v,@"mem"));if(app==0)plus(s,@"pyMatched",val(v,@"mem"));}
            [chosen[@"pids"] addObject:v[@"pid"]];
        }else{
            if(hits>1)v[@"conflict20"]=@1;
            plus(s,hits>1?@"ambiguous":@"unknown",1);
            if(app==0&&role==MQPython18)plus(s,@"pyUnknown",val(v,@"mem"));
            if(role==MQPython18||hits>1||val(v,@"mem")>=256){
                [unknown addObject:@{@"name":role18(role),@"app":@(app),@"phase":@0,@"mem":v[@"mem"],@"cpu":v[@"cpu"],@"rss":v[@"rss"]?:@0,@"pid":v[@"pid"],@"start":v[@"start"],@"n":@1,@"at":@((long long)(number(v[@"start"])/1e6)),@"conflict20":@(hits>1)}];
            }
        }
    }
    NSMutableArray *top=[NSMutableArray new],*batch=[NSMutableArray new];
    NSMutableDictionary *counts=[NSMutableDictionary new];
    if(active30(ctl))counts[@"mode30"]=@(val(ctl,@"on")?2:1);
    for(NSMutableDictionary *a in tasks){
        NSDictionary *entry=a[@"raw"];[a removeObjectForKey:@"raw"];
        NSNumber *num=a[@"id"];NSMutableDictionary *q=peaks[num]?:[NSMutableDictionary new];
        if((val(a,@"phase")==2&&!q[@"saved30"])||!entry[@"mode30"]){
            peak(q,@"m",val(a,@"mem"));peak(q,@"py",val(a,@"py"));
        }
        forecast30(a,entry,q,ctl,batch,counts,now);
        peaks[num]=q;a[@"peak"]=q[@"m"];a[@"pyPeak"]=q[@"py"];
        if(val(a,@"n")||now-number(a[@"at"])<8){
            NSMutableDictionary *r=[selectNumbers(a,@[@"id",@"agent",@"group",@"app",@"kind",@"phase",@"lane",@"n",@"at",@"py"]) mutableCopy];
            r[@"m"]=a[@"mem"];r[@"cpu"]=@(llround(number(a[@"cpu"])*10));[top addObject:r];
        }
    }
    learn30(batch,ctl,now);
    if(counts.count)[s addEntriesFromDictionary:counts];
    [tasks addObjectsFromArray:unknown];
    s[@"top"]=[top sortedArrayUsingDescriptors:@[[NSSortDescriptor sortDescriptorWithKey:@"m" ascending:NO],[NSSortDescriptor sortDescriptorWithKey:@"at" ascending:NO]]];
    return @{@"evidence20":safe20(s),@"checked20":proof,@"tasks20":tasks};
}
static NSString *evidence20(NSDictionary *report,NSString *p){
    NSDictionary *s=report[@"evidence20"];long long t=val(report[@"checked20"],p);
    if(!s)return MQText(@"Checking…",@"检查中…");
    NSString *status=link20(val(s,p));
    return t?FORMAT(@"%@ · %@",status,whenText(t)):status;
}
