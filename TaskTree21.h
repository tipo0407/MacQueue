// With the system monitor off, ask the kernel only for children of verified
// calling clients. Do not enumerate global resource usage or orphan candidates.
static NSDictionary *children21(NSDictionary *ctl,NSDictionary *doc,double wall){
    if(!track21(ctl)||![ctl[@"scope20"] isEqual:doc[@"scope"]])return @{};
    NSMutableDictionary *tree=[NSMutableDictionary new];
    NSMutableArray *todo=[NSMutableArray new];
    NSArray *apps=@[@"google",@"codex",@"claude"];
    for(id raw in Dict(doc[@"items"]).allValues){
        NSDictionary *e=Dict(raw);NSString *p=e[@"app"];NSNumber *pid=e[@"client"];
        if(!p||![apps containsObject:p]||val(Dict(ctl[@"links"]),p)!=1||!val(e,@"pre")||
           ![pid isKindOfClass:NSNumber.class]||pid.intValue<2||tree[pid])continue;
        double age=wall-number(e[@"at"]);if(age<0||age>86400||!val(e,@"go"))continue;
        NSDictionary *a=readProcess17(pid.intValue);
        if(!client20(a,(int)[apps indexOfObject:p])||number(a[@"start"])/1e6>number(e[@"pre"]))continue;
        tree[pid]=a;[todo addObject:pid];
    }
    for(NSUInteger i=0;i<todo.count && todo.count<2048;i++){
        NSNumber *pid=todo[i];NSDictionary *up=tree[pid];
        pid_t children[512]={};
        int bytes=proc_listpids(PROC_PPID_ONLY,pid.intValue,children,sizeof children);
        for(int j=0;j<MIN(512,bytes/(int)sizeof(pid_t))&&todo.count<2048;j++){
            NSNumber *key=@(children[j]);if(tree[key])continue;
            NSDictionary *r=readProcess17(children[j]);
            if(!val(r,@"own")||![r[@"parent"] isEqual:pid]||![r[@"uid"] isEqual:up[@"uid"]]||
                number(r[@"start"])<number(up[@"start"])||owner15(r[@"name"])||val(r,@"agLanguage18"))continue;
            tree[key]=r;[todo addObject:key];
        }
    }
    return tree;
}
