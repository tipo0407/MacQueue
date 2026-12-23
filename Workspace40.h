// App methods. No web views, external assets, plugin discovery or code loading.
-(void)build40 {
    hub40=[[NSWindow alloc]initWithContentRect:NSMakeRect(0,0,650,508)
        styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskMiniaturizable
        backing:NSBackingStoreBuffered defer:NO];
    hub40.title=MQText(@"MacQueue  ·  Review & policy",@"MacQueue  ·  回放与策略");
    hub40.releasedWhenClosed=NO;[hub40 center];hub40.contentView=[[Panel alloc]initWithFrame:hub40.contentView.bounds];NSView *root=hub40.contentView;
    tabs40=[NSSegmentedControl segmentedControlWithLabels:@[MQText(@"Replay",@"压力回放"),MQText(@"Outcomes",@"调度效果"),MQText(@"Policy",@"调度策略"),MQText(@"Adapters",@"社区接入"),MQText(@"Setup & health",@"接入与检查")] trackingMode:0 target:self action:@selector(refresh40:)];
    tabs40.frame=box40(23,15,604,32);tabs40.segmentDistribution=NSSegmentDistributionFillEqually;
    tabs40.selectedSegment=0;[root addSubview:tabs40];
    for(int i=0;i<5;i++){
        NSView *page=[[NSView alloc]initWithFrame:root.bounds];pages40[i]=page;
        [root addSubview:page positioned:NSWindowBelow relativeTo:tabs40];page.hidden=i!=0;
    }
    [self buildSetup41:pages40[4]];
    NSView *a=pages40[0];
    events40=[[NSPopUpButton alloc]initWithFrame:box40(23,61,403,30) pullsDown:NO];
    events40.target=self;events40.action=@selector(select40:);[a addSubview:events40];
    [events40 setAccessibilityLabel:MQText(@"Pressure event",@"压力事件")];
    flag40=action40(a,MQText(@"Flag lag now",@"标记当前卡顿"),432,58,197,self,@selector(mark40:));
    legend40=label40(a,@"",100,38,12,NO);
    timeline40=[[MQTimeline40 alloc]initWithFrame:box40(26,138,598,94)];[a addSubview:timeline40];
    slider40=[NSSlider sliderWithValue:0 minValue:0 maxValue:1 target:self action:@selector(scrub40:)];
    slider40.controlSize=NSControlSizeSmall;slider40.frame=box40(30,235,590,25);slider40.continuous=YES;[a addSubview:slider40];
    [slider40 setAccessibilityLabel:MQText(@"Time within replay",@"回放时间")];
    instant40=label40(a,@"",269,29,16,YES);
    sample40=label40(a,@"",302,89,13,NO);rule40(a,392);
    hint40=label40(a,@"",406,58,13,YES);
    footer40=label40(a,@"",473,22,11,NO);footer40.frame=box40(26,473,450,24);
    action40(a,MQText(@"Clear replays…",@"清除回放…"),476,462,152,self,@selector(clear40:));

    a=pages40[1];
    label40(a,MQText(@"This Mac  /  Last seven days",@"本机  /  最近七天"),65,30,19,YES);
    action40(a,MQText(@"Full 7-day report",@"完整七天报告"),438,58,190,self,@selector(week:));
    for(int i=0;i<3;i++){
        int y=104+i*119;rule40(a,y);
        label40(a,(@[MQText(@"Memory pressure and CPU",@"内存与 CPU 压力"),MQText(@"Queue outcomes",@"排队结果"),MQText(@"Forecast-only delays",@"仅因内存预测而等待")])[i],y+12,20,12,NO);
        metrics40[i]=label40(a,@"",y+35,26,16,YES);
        notes40[i]=label40(a,@"",y+65,52,12,NO);
    }
    label40(a,MQText(@"Local observations only. A release means the hook returned, not that the job succeeded.",@"仅限本机观测。放行表示钩子已返回，任务本身仍可能失败。"),466,36,12,NO);

    a=pages40[2];
    label40(a,MQText(@"Automatic scheduling",@"智能调度"),68,30,19,YES);
    style40=[NSSegmentedControl segmentedControlWithLabels:profiles40() trackingMode:0 target:self action:@selector(apply40:)];
    style40.frame=box40(23,104,604,32);style40.segmentDistribution=NSSegmentDistributionFillEqually;[a addSubview:style40];
    reserve40=label40(a,@"",150,48,14,YES);
    model40=label40(a,@"",201,60,13,NO);
    rule40(a,264);
    protect40=[NSButton checkboxWithTitle:MQText(@"Protect meeting and creative apps in the foreground",@"保护前台会议与创作应用") target:self action:@selector(apply40:)];
    protect40.frame=box40(24,277,598,26);[a addSubview:protect40];
    label40(a,MQText(@"Recognizes selected apps such as Zoom, Teams, Final Cut Pro, Photoshop and OBS while frontmost. For browser calls or background recording, use the 30-minute timer.",@"识别前台的 Zoom、Teams、Final Cut Pro、Photoshop、OBS 等应用。浏览器会议或后台录制可用 30 分钟专注计时。"),311,54,13,NO);
    timer40=action40(a,@"",20,369,219,self,@selector(focus40:));
    focusState40=label40(a,@"",377,45,13,YES);focusState40.frame=box40(248,376,375,43);
    rule40(a,418);
    label40(a,MQText(@"Protection reserves more RAM and limits new heavy work to one at a time. It holds new heavy work at high CPU use or low headroom. Running tasks continue. Shadow Mode previews only.",@"保护期间额外保留内存，同时最多放行一项重任务。CPU 忙或余量不足时暂缓新的重任务。运行中的任务继续执行，影子模式只预演。"),432,70,13,NO);

    a=pages40[3];
    label40(a,MQText(@"Local adapter protocol  /  v1",@"本机适配器协议  /  v1"),66,30,19,YES);
    label40(a,MQText(@"Allow a client you trust to request a turn in the same queue. A client must implement the protocol. Adding a name does not install or run any software.",@"允许你信任的客户端使用同一条队列。客户端需自行实现协议，添加名称不会安装或运行软件。"),108,54,13,NO);
    slug40=[[NSTextField alloc]initWithFrame:box40(26,171,414,27)];
    slug40.placeholderString=MQText(@"Adapter ID, e.g. my-agent",@"接入标识，例如 my-agent");[a addSubview:slug40];
    [slug40 setAccessibilityLabel:slug40.placeholderString];
    action40(a,MQText(@"Allow adapter",@"允许接入"),444,167,185,self,@selector(add40:));
    list40=[[NSPopUpButton alloc]initWithFrame:box40(23,215,420,32) pullsDown:NO];[a addSubview:list40];
    [list40 setAccessibilityLabel:MQText(@"Allowed adapters",@"已允许的适配器")];
    remove40=action40(a,MQText(@"Remove",@"移除"),444,211,185,self,@selector(remove40:));
    adapterState40=label40(a,@"",265,58,13,YES);rule40(a,327);
    label40(a,MQText(@"The client reports light or heavy work, an opaque call ID and completion. It receives a queue decision only. This interface has no process inspection or prediction support. IDs are local labels, not proof of identity. Other programs running as you may use them.",@"客户端只需提供轻重类型、随机调用标识与结束事件，接收排队决定。此接口不支持进程归属与预测。标识仅是本机标签，同一用户运行的其他程序也能使用。"),344,91,13,NO);
    action40(a,MQText(@"Open local protocol guide",@"打开本机接入指南"),20,444,245,self,@selector(guide40:));
    [self reload40];
}
-(void)open40:(id)sender {
    [pop performClose:nil];if(!hub40)[self build40];[self refresh40:nil];
    [NSApp activateIgnoringOtherApps:YES];[hub40 makeKeyAndOrderFront:self];
}
-(void)reload40 {
    [list40 removeAllItems];[list40 addItemsWithTitles:policy40.adapters];
    if(!list40.numberOfItems)[list40 addItemWithTitle:MQText(@"No adapters allowed",@"未允许任何适配器")];
    list40.enabled=remove40.enabled=policy40.adapters.count>0;
    adapterState40.stringValue=FORMAT(MQText(@"%lu / 12 allowed  ·  %@\nShared queue only. Enable Scheduling in the menu to hold calls.",@"已允许 %lu / 12 个  ·  %@\n仅支持共用队列。请在菜单开启自动调度，才会拦截调用。"),(unsigned long)policy40.adapters.count,enabled?MQText(@"Scheduling on",@"调度已开启"):MQText(@"Scheduling off",@"调度已关闭"));
}
-(void)guide40:(id)sender {
    NSURL *url=[NSBundle.mainBundle URLForResource:@"ADAPTERS" withExtension:@"md"];
    if(url)[NSWorkspace.sharedWorkspace openURLs:@[url] withApplicationAtURL:[NSURL fileURLWithPath:@"/System/Applications/TextEdit.app"] configuration:NSWorkspaceOpenConfiguration.configuration completionHandler:nil];
}
-(void)saveAdapters40:(NSArray*)names {
    policy40.adapters=adapters40(names);[NSUserDefaults.standardUserDefaults setObject:policy40.adapters forKey:@"Adapters40"];
    BOOL active=NO;for(NSString *k in families())if(val(installed,k)==1)active=YES;
    if(!active&&!names.count)enabled=NO;
    if(!active&&!enabled)[NSUserDefaults.standardUserDefaults setInteger:1 forKey:@"MonitorOnly"];
    [self updatePolicy];[self reload40];[self redraw];
}
-(void)add40:(id)sender {
    NSString *s=[slug40.stringValue stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
    if(!validAdapter40(s)||policy40.adapters.count>=12||[policy40.adapters containsObject:s]){
        adapterState40.stringValue=MQText(@"Use a unique ID with 2–31 lowercase letters, digits or hyphens. Start with a letter. Built-in names are reserved. Limit 12.",@"请使用 2–31 位未占用标识。小写字母开头，可含数字和连字符。内置标识保留，最多 12 个。");return;
    }
    [self saveAdapters40:[policy40.adapters arrayByAddingObject:s]];slug40.stringValue=@"";
}
-(void)remove40:(id)sender {
    NSMutableArray *a=[policy40.adapters mutableCopy];[a removeObject:list40.titleOfSelectedItem];[self saveAdapters40:a];
}
-(void)apply40:(id)sender {
    policy40.style=(int)style40.selectedSegment;policy40.automatic=protect40.state!=0;
    [NSUserDefaults.standardUserDefaults setInteger:policy40.style+1 forKey:@"Style40"];
    [NSUserDefaults.standardUserDefaults setBool:policy40.automatic forKey:@"Protect40"];
    [self updatePolicy];[self refresh40:nil];
}
-(void)focus40:(id)sender {
    policy40.focusUntil=policy40.focusUntil>time(NULL)?0:time(NULL)+1800;
    [self updatePolicy];[self refresh40:nil];
}
-(void)mark40:(id)sender {[self mark:nil];chosen40=0;[self refresh40:nil];}
-(void)clear40:(id)sender {
    if(alert(MQText(@"Clear pressure replays?",@"清除压力回放？"),MQText(@"Remove local replay samples and matched comparisons. Existing daily queue totals and learning stay in place.",@"移除本机回放采样和匹配对照。已有的每日队列计数和学习记录会保留。"),MQText(@"Clear",@"清除"),YES)){
        [review40 clear];chosen40=0;[self refresh40:nil];
    }
}
-(void)select40:(id)sender {chosen40=[events40.selectedItem.representedObject longLongValue];[self refresh40:nil];}
-(void)scrub40:(id)sender {
    NSArray *rows=timeline40.rows;
    if(!rows.count)return;
    NSInteger i=MAX(0,MIN((NSInteger)rows.count-1,(NSInteger)llround(slider40.doubleValue)));
    timeline40.index=i;[timeline40 setNeedsDisplay:YES];
    NSDictionary *s=rows[i];long long cpu=val(s,@"cpu"),at=val(s,@"t");
    instant40.stringValue=FORMAT(@"%@   ·   %+lld s   ·   %@   ·   CPU %@",whenText(at),at-timeline40.event,level40(val(s,@"p")),cpu<=100?FORMAT(@"%lld%%",cpu):@"—");
    NSString *task=!val(s,@"tracked")?MQText(@"Tracking off",@"追踪已关"):!val(s,@"cost")?MQText(@"No reliable task match",@"无可靠任务匹配"):
      FORMAT(@"%@ · %@ · %@",app18((int)MIN(2LL,val(s,@"owner"))),kind20(val(s,@"task")),unit31(val(s,@"cost")));
    NSString *group=!val(s,@"sample")||!val(s,@"mem")?@"—":FORMAT(@"%@  %@",groupTitle17((int)val(s,@"group")),unit31(val(s,@"mem")));
    sample40.stringValue=FORMAT(MQText(@"Available %@    ·    Swap %@    ·    Largest named group %@\nAgent Python %@    ·    Largest matched task %@\n%lld queued    ·    %lld managed    ·    +%lld resumed since start    ·    %@\n%@    ·    %@",@"可用 %@    ·    交换空间 %@    ·    最大已知分组 %@\n助手 Python %@    ·    最大匹配任务 %@\n排队 %lld 项    ·    在管 %lld 项    ·    片段内放行 %lld 项    ·    %@\n%@    ·    %@"),
      unit31(val(s,@"free")),unit31(val(s,@"swap")),group,val(s,@"sample")?unit31(val(s,@"python")):@"—",task,val(s,@"wait"),val(s,@"run"),MAX(0LL,val(s,@"resumes")-val(rows.firstObject,@"resumes")),why40(s),
      val(s,@"mode")==2?MQText(@"Scheduled",@"调度中"):val(s,@"mode")==1?MQText(@"Shadow",@"影子模式"):MQText(@"Observed",@"仅观测"),
      val(s,@"incomplete")||val(s,@"fallback")?MQText(@"Incomplete or estimated readings",@"含缺失或估算读数"):MQText(@"Sampled values",@"采样读数"));
    hint40.stringValue=advice40(s);
}
-(void)refresh40:(id)sender {
    if(!hub40)return;
    NSInteger page=tabs40.selectedSegment;
    for(int i=0;i<5;i++)pages40[i].hidden=i!=page;
    if(page==4){[self refresh41:nil];return;}
    if(page==0){
        NSArray *all=review40.episodes;NSDictionary *chosen=all.lastObject;
        if((all.count&&events40.numberOfItems!=all.count)||[events40.itemArray.firstObject.representedObject longLongValue]!=val(chosen,@"at")){
            [events40 removeAllItems];
            for(NSDictionary *e in all.reverseObjectEnumerator){
                [events40 addItemWithTitle:FORMAT(@"%@   ·   %@",whenText(val(e,@"at")),val(e,@"flag")?MQText(@"Flagged lag",@"手动标记"):val(e,@"late41")?MQText(@"Already under pressure",@"采样开始时已有压力"):MQText(@"Pressure detected",@"压力触发"))];
                events40.lastItem.representedObject=e[@"at"];
            }
        }
        for(NSDictionary *e in all)if(val(e,@"at")==chosen40)chosen=e;
        BOOL on=history.recording&&monitoring;
        flag40.enabled=on&&time(NULL)-markAt>=4;events40.enabled=all.count>0;
        footer40.stringValue=review40.failed?MQText(@"Cannot save locally. Check storage.",@"无法保存到本机，请检查存储空间。"):on?MQText(@"Only on this Mac  ·  Up to 12 events in 7 days",@"仅限本机  ·  近 7 天最多保留 12 次"):MQText(@"Paused  ·  Needs Resources and Local stats",@"已暂停  ·  需要资源监测和运行记录");
        if(!all.count){
            if(!events40.numberOfItems)[events40 addItemWithTitle:MQText(@"No events recorded",@"还没有记录事件")];
            legend40.stringValue=MQText(@"Memory warnings and CPU holds start replays after sampling settles. You can flag lag immediately.",@"采样稳定后，内存告警或 CPU 暂缓会触发回放。也可随时手动标记卡顿。");
            timeline40.hidden=slider40.hidden=YES;
            instant40.stringValue=MQText(@"Waiting for the first event",@"等待第一次事件");
            sample40.stringValue=MQText(@"When recording is on, MacQueue keeps up to 60 seconds before an event and 120 seconds after it. Sleep or a sampling gap ends the recording.",@"开启记录后，MacQueue 最多保留事件前 60 秒和后 120 秒的采样。休眠或采样中断时结束本次记录。");
            hint40.stringValue=MQText(@"No commands, file names or session identifiers are stored in replays.",@"回放中不记录命令、文件名或会话标识。");timeline40.rows=@[];return;
        }
        [events40 selectItemAtIndex:[events40 indexOfItemWithRepresentedObject:chosen[@"at"]]];
        BOOL changed=timeline40.event!=val(chosen,@"at")||timeline40.hidden;
        timeline40.hidden=slider40.hidden=NO;timeline40.rows=chosen[@"rows"];timeline40.event=val(chosen,@"at");
        double maximum=MAX(1.,(double)timeline40.rows.count-1);
        if(slider40.maxValue!=maximum)slider40.maxValue=maximum;slider40.enabled=timeline40.rows.count>1;
        if(changed){
            NSInteger index=0;for(NSDictionary *s in timeline40.rows)if(val(s,@"t")<timeline40.event)index++;
            // Older recordings may begin before a process sample is available.
            // Select an actual reading, without backfilling a missing observation.
            if(index>=timeline40.rows.count)index=timeline40.rows.count-1;
            for(NSInteger j=index;j<timeline40.rows.count;j++)
                if(val(timeline40.rows[j],@"sample")){index=j;break;}
            slider40.doubleValue=index;
        }
        legend40.stringValue=FORMAT(MQText(@"%@ — %@    ·    CPU line 0–100%%    ·    Dashed event marker\nMemory     Green  Normal     Orange  Warning     Red  Critical     Gray  Unknown",@"%@ — %@    ·    折线为 CPU 0–100%%    ·    虚线为事件时刻\n内存压力    绿色 正常    橙色 告警    红色 危急    灰色 未知"),whenText(val(timeline40.rows.firstObject,@"t")),whenText(val(timeline40.rows.lastObject,@"t")));
        long long before=timeline40.event-val(timeline40.rows.firstObject,@"t");
        long long after=val(timeline40.rows.lastObject,@"t")-timeline40.event;
        if(!review40.failed&&on)footer40.stringValue=FORMAT(MQText(@"Local  ·  %lld s before  /  %lld s after  ·  %@",@"本机  ·  之前 %lld 秒  /  之后 %lld 秒  ·  %@"),before,after,
            val(chosen,@"late41")?MQText(@"Onset unknown",@"起点未知"):before<55||after<115?MQText(@"Partial window",@"片段未满"):MQText(@"Full window",@"完整片段"));
        [self scrub40:nil];
    }else if(page==1){
        NSDictionary *d=review40.summary;
        long long n=val(d,@"observed"),hot=val(d,@"hot"),pairs=val(d,@"pairs"),ok=val(d,@"resumed"),expired=val(d,@"expired");
        long long resolved=ok+expired+val(d,@"lostWaiter")+val(d,@"bypassed");
        metrics40[0].stringValue=n?FORMAT(MQText(@"High %@ / %@  ·  %.1f%%     CPU holds %@",@"高压 %@ / %@  ·  %.1f%%     CPU 暂缓 %@"),duration(hot),duration(n),100.*hot/n,duration(val(d,@"cpu"))):MQText(@"No valid memory intervals yet",@"暂无有效内存区间");
        notes40[0].stringValue=pairs>=3?FORMAT(MQText(@"Matched load · %lld pairs · Average high-pressure time in 60 s\nShadow %.1f s    /    Scheduled %.1f s    ·    Observational comparison only.",@"相似负载 %lld 对 · 60 秒内平均内存告警时长\n影子 %.1f 秒    /    调度 %.1f 秒    ·    仅供对照，不能证明因果。"),pairs,number(d[@"shadow"]),number(d[@"live"])):FORMAT(MQText(@"Matched windows %lld / 3 minimum. Requires both Shadow and Scheduling, with similar tasks and initial load. No savings estimate.",@"相似负载 %lld / 至少 3 对。需要影子与调度两种模式下的同类任务和近似初始负载。样本不足，不估算收益。"),pairs);
        metrics40[1].stringValue=FORMAT(MQText(@"%lld released  ·  %lld expired  ·  %@ resumed  ·  Wait %@",@"放行 %lld  ·  超时 %lld  ·  恢复率 %@  ·  等待 %@"),ok,expired,resolved?FORMAT(@"%.1f%%",100.*ok/resolved):@"—",span40(val(d,@"waitMs")+val(d,@"expiredMs40")+val(d,@"bypassedMs40")));
        notes40[1].stringValue=FORMAT(MQText(@"%lld bypassed · %lld lost · %lld resumed after 8 min · %lld held for focus\nRate covers resolved waits. Time excludes lost clients and unfinished calls.",@"直通退出 %lld · 客户端失联 %lld · 超过 8 分钟后放行 %lld · 前台保护暂缓 %lld\n恢复率按结束排队的请求计算。时长不含失联与未结束的请求。"),val(d,@"bypassed"),val(d,@"lostWaiter"),val(d,@"longResumed"),val(d,@"guardWait40"));
        metrics40[2].stringValue=val(d,@"checked")?FORMAT(MQText(@"%lld / %lld worth reviewing  ·  Wait %@",@"值得复核 %lld / %lld 项  ·  等待 %@"),val(d,@"review"),val(d,@"checked"),span40(val(d,@"reviewMs"))):MQText(@"No measured forecast-only waits yet",@"暂无仅因预测而等待的有效实测");
        notes40[2].stringValue=MQText(@"Measured below 384 MiB after a heavy forecast and a budget-only wait. This does not establish that an earlier start would have been safe.",@"预测为重任务、仅因预算等待，放行后峰值实测低于 384 MiB。不能据此认定提前执行一定安全。");
    }else if(page==2){
        style40.selectedSegment=policy40.style;protect40.state=policy40.automatic;
        style40.enabled=!mode14;
        reserve40.stringValue=FORMAT(MQText(@"Reserve %@  ·  Budget %@  ·  Heavy limit %d\nLearned extra %@  ·  Foreground extra %@",@"预留 %@  ·  预算 %@  ·  重任务上限 %d\n学习追加 %@  ·  前台追加 %@"),unit31(policy40.reserve),unit31(model.budget),slots,unit31(!mode14&&history.recording?model.buffer40:0),unit31(policy40.extra));
        model40.stringValue=mode14?MQText(@"Manual limit active. Select Auto in Settings to use profiles. Foreground and pressure protection still apply.",@"手动上限生效。在设置中选择智能即可使用策略。前台和压力保护仍生效。"):FORMAT(MQText(@"%@\nTwo slots require known costs and stable readings. CPU ceiling for pairing in this profile is %d%%.",@"%@\n两项并行需要成本已知且读数稳定。当前策略的并行 CPU 阈值为 %d%%。"),model.reason?:@"",policy40.style==0?45:policy40.style==1?60:70);
        long long left=policy40.focusUntil-time(NULL);
        timer40.title=left>0?MQText(@"End focus timer",@"结束专注计时"):MQText(@"Protect for 30 min",@"专注保护 30 分钟");
        focusState40.stringValue=FORMAT(@"%@  ·  %@",left>0?duration(left):guardName40(policy40.guardKind),!enabled?MQText(@"Scheduling off",@"调度未开"):policy40.hold?MQText(@"Holding heavy work",@"暂缓重任务"):MQText(@"No focus hold",@"前台未拦截"));
    }else if(sender)[self reload40];
}
