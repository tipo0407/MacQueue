// Included inside Inspector17. Do not expose exit/restart actions here.
-(void)showAudit31:(id)sender {
    if(self.window.attachedSheet)return;
    NSAlert *a=[NSAlert new];a.messageText=MQText(@"Prediction accuracy today",@"今日预测统计");
    NSMutableString *s=[NSMutableString new];
    NSDictionary *today=source.history31.today31;
    for(NSString *modeKey in @[@"shadow",@"live"]){
        NSDictionary *part=today[modeKey];if(!part.count)continue;
        [s appendFormat:@"%@\n",[modeKey isEqual:@"shadow"]?MQText(@"Shadow Mode",@"影子模式"):MQText(@"Scheduling",@"自动调度")];
        for(NSString *k in groups31()){
            NSDictionary *z=part[k];if(!z.count)continue;
            [s appendFormat:MQText(@"%@ · %lld/%lld predicted · Heavy caught %lld/%lld · FP %lld · FN %lld · Excluded %lld\n",@"%@ · 预测 %lld/%lld · 重任务命中 %lld/%lld · 误判 %lld · 漏判 %lld · 未计分 %lld\n"),groupTitle31(k),tested31(z),valid31(z),val(z,@"tp"),heavy31(z),val(z,@"fp"),val(z,@"fn"),invalid31(z)];
        }
        [s appendString:@"\n"];
    }
    if(!s.length)[s appendString:MQText(@"No completed calls today. Enable Task tracking, Local stats and Task predictions.\n\n",@"今日暂无已结束调用。请开启任务追踪、运行记录与任务预测。\n\n")];
    [s appendString:MQText(@"Heavy starts at 384 MiB. FP means a light task predicted heavy. FN means a heavy task predicted light. Missing estimates affect coverage only. Python is a subset. See the 7-day report for errors and ≥4 GiB calls.",@"重任务从 384 MiB 起算。误判指轻任务预测为重，漏判指重任务预测为轻。未覆盖不算预测错误。Python 为子集。近 7 天报告可查看比率与 ≥4 GiB 大任务。")];
    a.informativeText=s;[a addButtonWithTitle:MQText(@"Done",@"完成")];[a beginSheetModalForWindow:self.window completionHandler:nil];
}
-(NSString *)decision30:(NSDictionary *)a {
    BOOL wait=val(a,@"reason30")>0,shadow=val(a,@"mode30")==1;
    if(val(a,@"fallback30"))return MQText(@"Solo retry",@"单项试行");
    if(shadow)return wait?MQText(@"Would wait",@"建议等待"):MQText(@"Would run",@"建议放行");
    return wait?MQText(@"Queued",@"曾排队"):MQText(@"Admitted",@"直接放行");
}
-(void)taskDetails20{
    NSDictionary *v=[self selected];
    if(!v || !val(v,@"mode30")){
        hint.stringValue=MQText(@"Select a task to compare its prediction and sampled peak. Matching uses client ancestry, start time and type. An asterisk marks an RSS estimate. A paired return alone does not prove success.",@"点选任务可对照预测和实测峰值。归属依据为客户端进程树、启动时间和任务类型。* 表示驻留内存估算，配对回传不代表执行成功。");
    }else{
        NSArray *reasons=@[val(v,@"managed30")?MQText(@"within limits",@"符合规则"):MQText(@"light command",@"轻任务直通"),MQText(@"memory budget",@"内存预算不足"),MQText(@"pressure or settling",@"内存压力或恢复期"),MQText(@"CPU busy",@"CPU 繁忙"),MQText(@"stale sensors",@"采样过期"),MQText(@"queue or slot",@"排队或名额"),MQText(@"foreground protection",@"前台保护")];
        long long predicted=val(v,@"estimate30"),samples=val(v,@"samples30");
        NSString *value=predicted?FORMAT(MQText(@"Peak forecast %lld MiB · Reserve %lld MiB · %lld samples",@"预测峰值 %lld MiB · 预留 %lld MiB · %lld 个样本"),predicted,val(v,@"reserve30"),samples):FORMAT(MQText(@"Learning · %lld / 2 previous measurements",@"学习中 · 此前有效样本 %lld / 2"),samples);
        NSString *err=predicted&&val(v,@"scored30")?FORMAT(MQText(@" · Actual − forecast %+lld MiB",@" · 实测减预测 %+lld MiB"),val(v,@"peak")-predicted):@"";
        hint.stringValue=FORMAT(@"%@  ·  %@  ·  %@  ·  %@ %lld MiB\n%@    %@%@",val(v,@"mode30")==1?MQText(@"Shadow Mode",@"影子模式"):MQText(@"Scheduling",@"自动调度"),[self decision30:v],reasons[MIN(6LL,val(v,@"reason30"))],MQText(@"Budget",@"当时预算"),val(v,@"budget30"),value,val(v,@"peak")?FORMAT(MQText(@"Sampled peak %lld MiB",@"实测峰值 %lld MiB"),val(v,@"peak")):MQText(@"No peak yet",@"尚无峰值"),err);
    }
    if(!v){
        outcome.stringValue=MQText(@"Select a task for its local session suffix, process IDs and call evidence.",@"点选任务查看本机会话尾号、进程编号和调用证据。");
        return;
    }
    NSString *grade=classTitle31(class31(v));
    if(grade.length)hint.stringValue=FORMAT(@"%@\n%@",hint.stringValue,grade);
    NSString *pids=v[@"pid"]?[v[@"pid"] stringValue]:[v[@"pids"] componentsJoinedByString:@", "];
    NSString *who=v[@"agent"]?FORMAT(@"A%@%@%@",v[@"agent"],v[@"short"]?FORMAT(@" · …%@",v[@"short"]):@"",
        ![v[@"agent"] isEqual:v[@"group"]]?FORMAT(MQText(@" · parent group A%@",@" · 主会话 A%@"),v[@"group"]):@""):MQText(@"No attribution",@"未归属");
    NSString *e=v[@"pid"]?(val(v,@"conflict20")?MQText(@"Overlapping calls",@"多个候选调用"):MQText(@"No matching client, time or task type",@"客户端、启动时间或类型未能匹配")):
       FORMAT(@"%@ · %@",val(v,@"lane")==2?MQText(@"Desktop",@"桌面端"):MQText(@"Client",@"客户端"),phase20(val(v,@"phase")));
    outcome.stringValue=FORMAT(@"%@  ·  %@  ·  %@  ·  PID %@",who,whenText(val(v,@"at")),e,pids.length?pids:@"—");
    outcome.toolTip=outcome.stringValue;
}
-(void)showTasks20:(NSDictionary*)r old:(NSDictionary*)old{
    NSArray *list=r[@"tasks20"]?:@[];
    BOOL cpu=order.selectedSegment==1;
    rows=[list sortedArrayUsingDescriptors:@[[NSSortDescriptor sortDescriptorWithKey:cpu?@"cpu":@"mem" ascending:NO],
        [NSSortDescriptor sortDescriptorWithKey:@"at" ascending:NO],[NSSortDescriptor sortDescriptorWithKey:@"id" ascending:NO]]];
    NSInteger paired=0,live=0,unresolved=0;
    for(NSString *p in families()){long long a=val(r[@"evidence20"],p);paired+=a==5||a==6;}
    for(NSDictionary *a in rows){if(a[@"pid"])unresolved++;else if(val(a,@"n"))live++;}
    status.stringValue=FORMAT(MQText(@"%ld / 3 paired    ·    Matched tasks %ld    ·    Unassigned %ld",@"%ld / 3 已配对    ·    %ld 项匹配到进程    ·    %ld 行未归属"),(long)paired,(long)live,(long)unresolved);
    context.stringValue=MQText(@"Paired means the same client sent both hooks in the last 15 min. A return does not establish success.",@"配对表示近 15 分钟内同一客户端的调用有前后回调。回传不代表任务成功。");
    int idx=0;
    for(NSString *p in @[@"google",@"codex",@"claude"]){
        NSTextField *l=checks20[idx];long long stage=val(r[@"evidence20"],p);
        l.stringValue=FORMAT(@"%@   %@",app18(idx),evidence20(r,p));
        l.textColor=(stage==5||stage==6)?actionColor():stage==3||stage==4?Orange:Ink;
        l.toolTip=l.stringValue;idx++;
    }
    NSArray *titles=@[MQText(@"App · agent / task",@"应用 · 助手 / 任务"),MQText(@"Now",@"当前足迹"),MQText(@"Peak",@"峰值"),@"CPU",MQText(@"Signal",@"状态"),MQText(@"Task · process link",@"任务 · 进程归属")];
    for(int i=0;i<6;i++){table.tableColumns[i].hidden=NO;table.tableColumns[i].title=titles[i];}
    [order setEnabled:NO forSegment:2];
    empty.hidden=rows.count!=0;
    empty.stringValue=MQText(@"Run a local command in a new session to check the connection.",@"在新会话中运行一个本地命令，验证接入。");
    hint.stringValue=MQText(@"Open a new session in each app and run a local command. For Codex, review Hooks first. Check Task tracking and the app switch. Inferred = one matching client tree, start window and task type. Older or overlapping work may remain unassigned. * RSS estimate.",@"在各应用的新会话里运行本地命令。Codex 需要先确认 Hooks 授权，请检查任务追踪和应用接入开关。推断依据为唯一匹配的客户端进程树、启动时间与任务类别。共享、旧进程及多个候选均可能无法归属。* 表示驻留内存估算。");
    NSDictionary *state=r[@"evidence20"];
    if(state[@"track21"]&&!track21(state)){
        status.stringValue=MQText(@"Task tracking off",@"任务追踪已关");
        context.stringValue=MQText(@"Enable Task tracking on the MQ panel for new calls.",@"在 MQ 首页开启任务追踪，查看后续调用。");
        empty.stringValue=MQText(@"No live task records",@"未采集实时任务");hint.stringValue=@"";
    }else if(state[@"schedule21"]&&!val(state,@"schedule21")){
        context.stringValue=MQText(@"Scheduling off · Calls bypass the queue. Pairs show callbacks received in the past 15 min.",@"自动调度已关 · 任务直接运行。配对表示近 15 分钟内收到同一调用的前后回调。");
    }
    if(val(state,@"mode30")){
        context.stringValue=FORMAT(MQText(@"%@   ·   %lld predicted   ·   %lld measured   ·   %lld would wait in Shadow Mode",@"%@   ·   已预测 %lld   ·   已实测 %lld   ·   影子模式建议等待 %lld"),val(state,@"mode30")==1?MQText(@"Shadow Mode · No holds",@"影子模式 · 不拦截"):MQText(@"Predictive scheduling",@"预测式调度"),val(state,@"known30"),val(state,@"observed30"),val(state,@"would30"));
    }
    NSDictionary *part=source.history31.today31[val(state,@"mode30")==1?@"shadow":@"live"];
    if(val(state,@"mode30")&&part.count)context.stringValue=FORMAT(@"%@   ·   %@",val(state,@"mode30")==1?MQText(@"Shadow today",@"今日影子模式"):MQText(@"Scheduling today",@"今日自动调度"),line31(total31(part)));
    context.toolTip=context.stringValue;
    end.hidden=YES;openApp.hidden=YES;restart19.hidden=YES;hint.hidden=NO;
    [table deselectAll:nil];[table reloadData];
    if(old)for(NSInteger i=0;i<rows.count;i++){
        if((old[@"id"]&&[old[@"id"] isEqual:rows[i][@"id"]])||(old[@"pid"]&&[old[@"pid"] isEqual:rows[i][@"pid"]]&&[old[@"start"] isEqual:rows[i][@"start"]])){
            [table selectRowIndexes:[NSIndexSet indexSetWithIndex:i] byExtendingSelection:NO];break;
        }
    }
    [self taskDetails20];
}
-(void)cell20:(NSTextField*)f field:(NSString*)key value:(NSDictionary*)v{
    BOOL assigned=v[@"agent"]!=nil;
    NSInteger n=val(v,@"n");
    NSString *label=assigned?FORMAT(@"%@ · A%@ / T%@",app18((int)val(v,@"app")),v[@"agent"],v[@"id"]):FORMAT(@"%@ · PID %@",app18((int)val(v,@"app")),v[@"pid"]);
    NSString *reason=!assigned?(val(v,@"conflict20")?MQText(@"ambiguous",@"多个候选"):MQText(@"unknown",@"归属未知")):n?FORMAT(MQText(@"%ld inferred",@"推断 %ld 个进程"),(long)n):@"";
    NSString *desc=reason.length?FORMAT(@"%@ · %@",v[@"name"],reason):v[@"name"];
    if([key isEqual:@"name"])f.stringValue=label;
    else if([key isEqual:@"mem"])f.stringValue=n?FORMAT(@"%@%@",val(v,@"mem")?memText(val(v,@"mem")):@"<1 MB",val(v,@"rss")?@"*":@""):@"—";
    else if([key isEqual:@"resident"])f.stringValue=memText(val(v,@"peak"));
    else if([key isEqual:@"cpu"])f.stringValue=n?FORMAT(@"%.1f%%",number(v[@"cpu"])):@"—";
    else if([key isEqual:@"change"])f.stringValue=phase20(val(v,@"phase"));
    else if(val(v,@"mode30"))f.stringValue=FORMAT(@"%@ · %@",[self decision30:v],v[@"name"]);
    else f.stringValue=desc;
    f.textColor=([key isEqual:@"change"]&&(!assigned||val(v,@"phase")==4))?Orange:Ink;
    f.toolTip=FORMAT(@"%@ · %@ · %@",label,desc,whenText(val(v,@"at")));
}
