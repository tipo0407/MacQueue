// Nonmodal inspector. The scheduler keeps ticking while a sheet is open.
@interface Inspector17 : NSWindowController <NSTableViewDataSource,NSTableViewDelegate>{
    MQProcesses *source;
    NSTableView *table;
    NSTextField *status,*context,*hint,*empty,*outcome;
    NSSegmentedControl *mode,*order;
    NSPopUpButton *apps;
    NSButton *openApp,*restart19,*auditButton31;
    NSTextField *baseLabel31;
    MQRecovery19 *recovery;
    NSTextField *lifecycle19,*changes19;
    NSTextField *checks20[3];
    BOOL firstView;
    NSButton *end;
    NSDictionary *shown;
    NSArray *rows;
    BOOL pending;
}
-(instancetype)initWithSource:(MQProcesses*)s recovery:(MQRecovery19*)rec;
-(void)refresh;
-(void)focusWarning;
-(void)focusTasks21;
#ifdef MQ_QA
-(void)verifyViews;
#endif
@end
@implementation Inspector17
#import "TaskView20.h"
#ifdef MQ_QA
-(void)verifyViews{
    for(int i=0;i<3;i++)for(int j=0;j<2;j++){
        mode.selectedSegment=i;order.selectedSegment=j;[self change:nil];
        if((i!=2&&(rows.count<5||![table viewAtColumn:1 row:0 makeIfNecessary:YES]))||end.enabled)exit(58);
        if(i==1&&rows.count!=val(source.report,@"count"))exit(59);
    }
    mode.selectedSegment=3;
    for(int i=0;i<3;i++){
        [apps selectItemAtIndex:i];order.selectedSegment=2;[self change:nil];
        for(NSDictionary *entry in rows)if(val(entry,@"role18")/MQRoleCount18!=i)exit(61);
        if(rows.count){[table selectRowIndexes:[NSIndexSet indexSetWithIndex:0] byExtendingSelection:NO];if(end.enabled)exit(62);}
    }
    [apps selectItemAtIndex:0];mode.selectedSegment=4;order.selectedSegment=0;[self change:nil];
    if(!end.hidden||!restart19.hidden||checks20[0].hidden)exit(91);
}
#endif
-(NSTextField *)label:(NSRect)rect size:(int)size bold:(BOOL)bold{
    NSTextField *f=[NSTextField labelWithString:@""];
    f.font=[NSFont systemFontOfSize:size weight:bold?NSFontWeightSemibold:NSFontWeightRegular];
    f.textColor=bold?Ink:Muted;f.frame=rect;[self.window.contentView addSubview:f];return f;
}
-(instancetype)initWithSource:(MQProcesses*)s recovery:(MQRecovery19*)rec{
    NSWindow *w=[[NSWindow alloc]initWithContentRect:NSMakeRect(0,0,838,572) styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskMiniaturizable backing:NSBackingStoreBuffered defer:NO];
    if(!(self=[super initWithWindow:w]))return nil;
    recovery=rec;source=s;w.releasedWhenClosed=NO;w.title=MQText(@"MacQueue  ·  Resource analysis",@"MacQueue  ·  资源分析");
    [w center];NSView *v=w.contentView;
#ifdef MQ_QA
    v.wantsLayer=YES;v.layer.backgroundColor=[NSColor windowBackgroundColor].CGColor;
#endif
    for(int i=0;i<3;i++){
        checks20[i]=[self label:NSMakeRect(22+i*268,426,266,23) size:11 bold:YES];
        checks20[i].lineBreakMode=NSLineBreakByTruncatingTail;
    }
    status=[self label:NSMakeRect(22,526,795,26) size:18 bold:YES];
    context=[self label:NSMakeRect(22,499,795,21) size:12 bold:NO];
    mode=[NSSegmentedControl segmentedControlWithLabels:@[MQText(@"Groups",@"进程组"),MQText(@"Processes",@"全部进程"),MQText(@"Leftovers",@"残留检查"),MQText(@"Inside apps",@"应用内部"),MQText(@"Tasks",@"任务")] trackingMode:NSSegmentSwitchTrackingSelectOne target:self action:@selector(change:)];
    mode.selectedSegment=4;mode.frame=NSMakeRect(18,459,418,32);[v addSubview:mode];
    apps=[[NSPopUpButton alloc]initWithFrame:NSMakeRect(440,459,127,32) pullsDown:NO];
    auditButton31=[NSButton buttonWithTitle:MQText(@"Accuracy",@"预测统计") target:self action:@selector(showAudit31:)];
    auditButton31.frame=NSMakeRect(440,459,126,30);auditButton31.hidden=YES;[v addSubview:auditButton31];
    baseLabel31=[self label:NSMakeRect(22,72,795,21) size:12 bold:YES];
    baseLabel31.lineBreakMode=NSLineBreakByTruncatingTail;baseLabel31.hidden=YES;
    [apps addItemsWithTitles:@[app18(0),app18(1),app18(2)]];apps.target=self;apps.action=@selector(change:);
    [apps setAccessibilityLabel:MQText(@"Choose app",@"选择应用")];[v addSubview:apps];firstView=YES;
    order=[NSSegmentedControl segmentedControlWithLabels:@[MQText(@"Memory ↓",@"内存 ↓"),@"CPU ↓",MQText(@"10m ↑",@"10 分增幅")] trackingMode:NSSegmentSwitchTrackingSelectOne target:self action:@selector(change:)];
    order.selectedSegment=0;order.frame=NSMakeRect(568,459,252,32);[v addSubview:order];
    NSScrollView *scroll=[[NSScrollView alloc]initWithFrame:NSMakeRect(20,172,798,249)];
    scroll.hasVerticalScroller=YES;scroll.borderType=NSBezelBorder;
    table=[[NSTableView alloc]initWithFrame:scroll.bounds];table.rowHeight=25;table.usesAlternatingRowBackgroundColors=YES;
    table.allowsMultipleSelection=NO;table.columnAutoresizingStyle=NSTableViewLastColumnOnlyAutoresizingStyle;
    for(NSString *key in @[@"name",@"mem",@"resident",@"cpu",@"change",@"detail"]){
        NSTableColumn *col=[[NSTableColumn alloc]initWithIdentifier:key];
        col.width=[@{@"name":@195,@"mem":@94,@"resident":@80,@"cpu":@62,@"change":@89,@"detail":@206}[key] doubleValue];
        col.resizingMask=NSTableColumnNoResizing;[table addTableColumn:col];
    }
    table.delegate=self;table.dataSource=self;table.allowsColumnReordering=NO;
    scroll.documentView=table;[v addSubview:scroll];
    empty=[self label:NSMakeRect(36,267,766,24) size:14 bold:NO];empty.alignment=NSTextAlignmentCenter;
    hint=[self label:NSMakeRect(22,99,795,64) size:12 bold:NO];hint.lineBreakMode=NSLineBreakByWordWrapping;hint.maximumNumberOfLines=3;
    lifecycle19=[self label:NSMakeRect(22,140,790,22) size:13 bold:YES];
    changes19=[self label:NSMakeRect(22,112,790,23) size:12 bold:NO];
    changes19.lineBreakMode=NSLineBreakByTruncatingMiddle;
    restart19=[NSButton buttonWithTitle:MQText(@"Review restart…",@"确认重启…") target:self action:@selector(askRestart19:)];
    restart19.frame=NSMakeRect(416,8,206,32);[v addSubview:restart19];
    outcome=[self label:NSMakeRect(22,45,795,22) size:12 bold:YES];
    NSButton *activity=[NSButton buttonWithTitle:MQText(@"Activity Monitor",@"活动监视器") target:self action:@selector(monitor:)];
    activity.frame=NSMakeRect(15,8,158,32);[v addSubview:activity];
    openApp=[NSButton buttonWithTitle:MQText(@"Show app",@"切回应用") target:self action:@selector(focusSource:)];
    openApp.frame=NSMakeRect(628,8,198,32);[v addSubview:openApp];
    end=[NSButton buttonWithTitle:MQText(@"Review & quit…",@"确认并退出…") target:self action:@selector(ask:)];
    end.frame=NSMakeRect(650,8,175,32);[v addSubview:end];
    return self;
}
-(NSRunningApplication *)runningSource{
    NSInteger idx=apps.indexOfSelectedItem;if(idx<0||idx>2)return nil;
    NSString *bundle=@[@"com.google.antigravity",@"com.openai.codex",@"com.anthropic.claudefordesktop"][idx];
    return [NSRunningApplication runningApplicationsWithBundleIdentifier:bundle].firstObject;
}
-(void)focusSource:(id)sender{
    [[self runningSource] activateWithOptions:NSApplicationActivateIgnoringOtherApps];
}
-(void)monitor:(id)sender{
    NSURL *u=[NSWorkspace.sharedWorkspace URLForApplicationWithBundleIdentifier:@"com.apple.ActivityMonitor"];
    if(u)[NSWorkspace.sharedWorkspace openURL:u];
}
-(void)change:(id)sender{
    firstView=NO;
    if(mode.selectedSegment!=3&&order.selectedSegment==2)order.selectedSegment=0;
    [table deselectAll:nil];shown=nil;outcome.stringValue=@"";[self refresh];
    [table scrollPoint:NSZeroPoint];
}
-(NSDictionary*)selected{
    NSInteger i=table.selectedRow;
    return i>=0&&i<rows.count?rows[i]:nil;
}
-(void)tableViewSelectionDidChange:(NSNotification*)n{[self updateExit];}
-(void)updateExit{
    if(mode.selectedSegment==4){end.enabled=NO;[self taskDetails20];return;}
    if(mode.selectedSegment==3&&!pending){
        NSDictionary *x=[self selected];
        if(x)outcome.stringValue=FORMAT(MQText(@"%@  ·  PID %@  ·  Parent %@  ·  %@ observed  ·  %@",@"%@  ·  PID %@  ·  父进程 %@  ·  已观察 %@  ·  %@"),x[@"name"],x[@"pid"],x[@"parent"],duration(val(x,@"seen18")),x[@"why"]?:MQText(@"Protected · Review in the app",@"受保护 · 请在原应用中检查"));
        if(x[@"task20"])outcome.stringValue=FORMAT(MQText(@"PID %@  ·  Inferred A%@ / T%@  ·  %@  ·  See Tasks for evidence",@"PID %@  ·  推断归属 A%@ / T%@  ·  %@  ·  在任务页查看依据"),x[@"pid"],x[@"agent20"],x[@"task20"],x[@"label20"]);
        else if(!x)outcome.stringValue=MQText(@"Select a row to see the local process name, PID and parent.",@"点选一行查看本机进程名称、PID 与父进程。");
    }
    end.enabled=!pending&&mode.selectedSegment==2&&[[self selected][@"eligible"] boolValue];
}
-(void)focusTasks21{
    firstView=NO;mode.selectedSegment=4;order.selectedSegment=0;shown=nil;
}
-(void)focusWarning{
    if(val(source.report,@"large19")){firstView=YES;mode.selectedSegment=3;order.selectedSegment=0;shown=nil;}
    if(val(source.report,@"growing18")){
        firstView=YES;mode.selectedSegment=3;order.selectedSegment=2;shown=nil;
    }
}
-(void)recoveryUI19{
    BOOL visible=mode.selectedSegment==3&&apps.indexOfSelectedItem==0;
    lifecycle19.hidden=changes19.hidden=restart19.hidden=!visible;hint.hidden=visible;
    if(!visible)return;
    NSDictionary *a=recovery.activity;
    lifecycle19.stringValue=FORMAT(MQText(@"%@   ·   %lld of %lld observed idle   ·   High footprint ≥ %@ for 5 min",@"%@   ·   已观察会话 %lld / %lld 空闲   ·   单进程达到 %@ 持续 5 分钟提醒"),
        activityName19(val(a,@"state")),val(a,@"idle"),val(a,@"seen"),memText(highThreshold19()));
    if(!val(a,@"seen")){
        lifecycle19.stringValue=FORMAT(MQText(@"%@   ·   No confirmed sessions   ·   Alert at %@ for 5 min",@"%@   ·   尚无会话确认   ·   单进程达到 %@ 持续 5 分钟提醒"),activityName19(val(a,@"state")),memText(highThreshold19()));
    }
    lifecycle19.textColor=recovery.ready?actionColor():Ink;
    changes19.stringValue=[recovery description19];changes19.toolTip=changes19.stringValue;
    restart19.enabled=recovery.ready&&!pending;
    restart19.toolTip=MQText(@"Requires recent fullyIdle confirmations for every observed session, 30 quiet seconds and an empty Antigravity queue. Check for work outside MacQueue.",@"所有已观察会话均需近期明确空闲，静置 30 秒，且无受管 Antigravity 任务。请另行检查未跟踪的工作。");
}
-(void)askRestart19:(id)sender{
    if(pending||mode.selectedSegment!=3||apps.indexOfSelectedItem!=0||!recovery.ready)return;
    NSString *scope=recovery.scope;long long seq=val(recovery.activity,@"seq");
    NSAlert *a=[NSAlert new];a.alertStyle=NSAlertStyleWarning;
    a.messageText=MQText(@"Restart Antigravity on this Mac?",@"重启本机的 Antigravity？");
    a.informativeText=MQText(@"Only observed sessions have reported idle. Other windows, jobs or terminals may still be active. Save your work and check all sessions. MacQueue requests a normal quit, waits up to 30 seconds, then reopens the same app only if it exits. No force quit.",@"仅已观察会话报告空闲。请确认所有窗口、任务和终端均已完成并保存。MacQueue 只请求正常退出，最多等 30 秒，确认退出后才重新打开同一应用。不会强制退出。");
    [a addButtonWithTitle:MQText(@"Cancel",@"取消")];
    [a addButtonWithTitle:MQText(@"Saved work · Restart",@"已保存，确认重启")].hasDestructiveAction=YES;
    pending=YES;[self recoveryUI19];
    [a beginSheetModalForWindow:self.window completionHandler:^(NSModalResponse r){
        self->pending=NO;
        if(r==NSAlertSecondButtonReturn&&![self->recovery request:scope seq:seq])
            self->recovery.message=MQText(@"Activity or app changed. Restart cancelled.",@"状态发生变化或退出被拒绝，已取消重启。");
        [self recoveryUI19];
    }];
}
-(void)refresh{
    [self recoveryUI19];
    NSDictionary *r=source.report?:@{};
    if(shown==r)return;
    NSDictionary *old=[self selected];
    shown=r;
    NSInteger m=mode.selectedSegment;
    BOOL internal=m==3;
    if(firstView&&r.count&&internal){
        firstView=NO;int selected=0;
        if(val(r,@"growing18"))selected=(int)val(r[@"worst18"],@"role18")/MQRoleCount18;
        else if(val(r,@"large19"))selected=(int)val(r[@"biggest19"],@"role18")/MQRoleCount18;
        else if(![r[@"agents18"] count]){m=0;internal=NO;mode.selectedSegment=0;}
        else{
            int present=3;
            for(NSDictionary *a in r[@"agents18"])present=MIN(present,(int)val(a,@"role18")/MQRoleCount18);
            selected=MIN(2,present);
        }
        [apps selectItemAtIndex:selected];
    }
    [self recoveryUI19];apps.hidden=!internal;openApp.hidden=!internal;[order setEnabled:internal forSegment:2];
    for(int i=0;i<3;i++)checks20[i].hidden=m!=4;
    table.enclosingScrollView.frame=NSMakeRect(20,172,798,m==4?249:276);
    baseLabel31.hidden=YES;auditButton31.hidden=m!=4;
    if(m==4){[self showTasks20:r old:old];return;}
    if(!monitor21(r[@"evidence20"])){
        rows=@[];[table deselectAll:nil];[table reloadData];
        status.stringValue=MQText(@"Resource monitor off",@"资源监测已关");
        context.stringValue=MQText(@"Enable Resources on the MQ panel for full process views.",@"在 MQ 首页开启资源监测，查看全机进程。");
        hint.hidden=NO;hint.stringValue=@"";
        empty.hidden=NO;empty.stringValue=track21(r[@"evidence20"])?MQText(@"Open Tasks to see tracked calls and memory.",@"在任务页查看已追踪的调用和内存。"):status.stringValue;
        restart19.hidden=end.hidden=lifecycle19.hidden=changes19.hidden=openApp.hidden=apps.hidden=YES;
        outcome.stringValue=@"";return;
    }
    if(internal){
        openApp.enabled=[self runningSource]!=nil;
        openApp.title=FORMAT(MQText(@"Show %@",@"切回 %@"),app18((int)apps.indexOfSelectedItem));
    }
    NSString *sort=order.selectedSegment==2?@"delta18":order.selectedSegment?@"cpu":@"mem";
    NSArray *pool=r[@[@"groups",@"items",@"suspects",@"agents18"][m]]?:@[];
    long long footprint=0,rss=0,low=0,alarm=0,fallback=0;
    if(internal){
        NSMutableArray *filtered=[NSMutableArray new];
        for(NSDictionary *v in pool)if(val(v,@"role18")/MQRoleCount18==apps.indexOfSelectedItem){
            [filtered addObject:v];footprint+=val(v,@"mem");rss+=val(v,@"resident18");low+=val(v,@"idle18");alarm+=val(v,@"growth18");fallback+=val(v,@"rss");
        }
        pool=filtered;
    }
    rows=[pool sortedArrayUsingDescriptors:@[[NSSortDescriptor sortDescriptorWithKey:sort ascending:NO],[NSSortDescriptor sortDescriptorWithKey:@"name" ascending:YES],[NSSortDescriptor sortDescriptorWithKey:@"pid" ascending:YES]]];
    status.stringValue=r.count?FORMAT(MQText(@"%lld processes  ·  %@ compressed  ·  %@ wired",@"%lld 个进程  ·  压缩 %@  ·  有线内存 %@"),val(r,@"count"),memText(val(r,@"compressed")),memText(val(r,@"wired"))):MQText(@"Waiting for a process sample…",@"正在读取进程信息…");
    int pressure=signalLevel();NSString *p=pressure==1?MQText(@"Normal",@"正常"):pressure==2?MQText(@"High",@"偏高"):pressure==4?MQText(@"Critical",@"危急"):@"—";
    context.stringValue=FORMAT(MQText(@"Memory pressure %@   ·   Swap %.1f GB   ·   %lu flagged   ·   %lld unreadable",@"内存压力 %@   ·   交换空间 %.1f GB   ·   %lu 项待检查   ·   %lld 项无法读取"),p,MAX(0.,swapUsed()),(unsigned long)[r[@"suspects"] count],val(r,@"skipped"));
    table.tableColumns[2].hidden=!internal;table.tableColumns[4].hidden=!internal;
    NSArray *titles=@[internal?MQText(@"Role · PID",@"角色 · PID"):m==0?MQText(@"Group",@"进程组"):MQText(@"Process · PID",@"进程 · PID"),MQText(@"Footprint",@"内存足迹"),MQText(@"RSS",@"驻留"),@"CPU",MQText(@"Δ 10 min",@"10 分变化"),internal?MQText(@"Activity / trend",@"活动与趋势"):m==0?MQText(@"Processes",@"进程数"):m==1?MQText(@"Group",@"进程组"):MQText(@"Source · Safety check",@"来源 · 安全检查")];
    for(int i=0;i<6;i++)table.tableColumns[i].title=titles[i];
    empty.hidden=rows.count!=0;empty.stringValue=m==2?MQText(@"No tracked tools have lost their parent for 30 seconds.",@"未发现失去父进程 30 秒以上的受管工具。"):MQText(@"No current reading",@"暂无读数");
    hint.stringValue=m==2?MQText(@"Only previously tracked agent tools can qualify after 60 quiet seconds. A detached process may still be needed. Check its PID before requesting a graceful exit.",@"仅列出曾在助手下运行的工具，静置至少 60 秒后才可申请退出。独立运行的服务可能仍有用，请先核对 PID。"):MQText(@"Memory uses physical footprint. * includes RSS estimates that may count shared pages twice. CPU is a share of this Mac. ↑ indicates sustained high use. Updates every 4 seconds.",@"优先显示内存占用量，* 含 RSS 估算，可能重复计算共享内存。CPU 为整机占比，↑ 表示持续高占用。约每 4 秒刷新。");
    if(internal){
        status.stringValue=FORMAT(MQText(@"%@   ·   %@%@ footprint   ·   %@ resident",@"%@   ·   足迹 %@%@   ·   驻留 %@"),app18((int)apps.indexOfSelectedItem),memText(footprint),fallback?@" *":@"",memText(rss));
        context.stringValue=FORMAT(MQText(@"%lu processes    ·    %lld low activity    ·    %lld growth warnings    ·    Memory pressure %@",@"%lu 个进程    ·    %lld 个长期低活动    ·    %lld 个增长预警    ·    内存压力 %@"),(unsigned long)rows.count,low,alarm,p);
        NSDictionary *baseline=r[@"baseline31"][clients31()[apps.indexOfSelectedItem]];
        if(baseline.count){
            baseLabel31.hidden=NO;
            baseLabel31.stringValue=baseLine31(baseline);
            baseLabel31.textColor=val(baseline,@"high")?Orange:actionColor();
            baseLabel31.toolTip=FORMAT(MQText(@"Minimum core footprint in 5 minutes · High at %@. Shared components can stay in memory when workers are small. Review idle workspaces. This does not establish a leak.",@"连续 5 分钟常驻组件的合计足迹最低值 · 达到 %@ 提醒。工作进程占用较低时可检查闲置工作区。不能据此认定泄漏。"),unit31(val(baseline,@"limit")));
            if(val(baseline,@"high"))context.stringValue=val(baseline,@"quiet")?
              MQText(@"High baseline · Workers below 384 MiB · Review unused workspaces before restarting.",@"常驻偏高 · 工作进程不足 384 MiB · 先检查闲置工作区，再考虑重启。"):
              MQText(@"High baseline and worker usage · Check active calls in Tasks.",@"常驻偏高且工作进程占用较大 · 可在任务页查看正在执行的调用。");
        }
        empty.stringValue=MQText(@"No visible processes for this app.",@"当前未观察到该应用的进程。");
        hint.stringValue=MQText(@"Footprint includes compressed memory. RSS can include shared pages. Low activity after 5 min with little CPU, no observed disk I/O and stable memory. A 10 min growth warning needs investigation. Close unused work in the app. Only detached tools may qualify under Leftovers.",@"内存足迹包含压缩内存，驻留内存可能包含共享页。连续 5 分钟 CPU 很低、未观察到磁盘读写且足迹平稳，会标记为低活动。10 分钟持续增长仅为预警。请在原应用中关闭不用的任务，只有脱离的工具才可进入残留检查。");
    }
    if(internal&&apps.indexOfSelectedItem==0){
        hint.hidden=YES;
        context.toolTip=MQText(@"The memory footprint includes compressed pages. Growth warnings require 10 minutes. Low activity is not permission to quit.",@"足迹包括压缩内存，持续增长需观察 10 分钟。低活动不代表可以退出。");
    }else context.toolTip=nil;
    end.hidden=m!=2;[table deselectAll:nil];[table reloadData];
    if(old)for(NSUInteger i=0;i<rows.count;i++)if(m?same17(old,rows[i]):[old[@"name"] isEqual:rows[i][@"name"]]){
        [table selectRowIndexes:[NSIndexSet indexSetWithIndex:i] byExtendingSelection:NO];break;
    }
    [self updateExit];
}
-(NSInteger)numberOfRowsInTableView:(NSTableView*)t{return rows.count;}
-(NSView*)tableView:(NSTableView*)t viewForTableColumn:(NSTableColumn*)col row:(NSInteger)i{
    if(i<0||i>=rows.count)return nil;
    NSString *key=col.identifier;NSDictionary *v=rows[i];
    NSTextField *f=[t makeViewWithIdentifier:key owner:self];
    if(!f){f=[NSTextField labelWithString:@""];f.identifier=key;f.font=[NSFont monospacedDigitSystemFontOfSize:12 weight:NSFontWeightRegular];f.lineBreakMode=NSLineBreakByTruncatingMiddle;}
    if(mode.selectedSegment==4){[self cell20:f field:key value:v];return f;}
    if(mode.selectedSegment==3&&[key isEqual:@"name"])f.stringValue=FORMAT(@"%@ · %@",role18((int)val(v,@"role18")%MQRoleCount18),v[@"pid"]);
    else if([key isEqual:@"resident"])f.stringValue=memText(val(v,@"resident18"));
    else if([key isEqual:@"change"]){
        long long d=[v[@"delta18"] longLongValue];
        f.stringValue=!v[@"delta18"]?@"—":d==0?@"0 MB":FORMAT(@"%@%@",d>0?@"+":@"−",memText(llabs(d)));
    }
    else if([key isEqual:@"name"])f.stringValue=v[@"pid"]?FORMAT(@"%@ · %@",v[@"name"],v[@"pid"]):(v[@"name"]?:@"—");
    else if([key isEqual:@"mem"])f.stringValue=FORMAT(@"%@%@",val(v,@"mem")?memText(val(v,@"mem")):@"<1 MB",val(v,@"f")||val(v,@"rss")?@" *":@"");
    else if([key isEqual:@"cpu"])f.stringValue=FORMAT(@"%.1f%%",number(v[@"cpu"]));
    else if(mode.selectedSegment==3){
        if(val(v,@"growth18"))f.stringValue=MQText(@"▲ Sustained growth",@"▲ 持续增长预警");
        else if(val(v,@"large19"))f.stringValue=FORMAT(MQText(@"High footprint · %@",@"持续高占用 · %@"),duration(val(v,@"largeAge19")));
        else if(v[@"lost"])f.stringValue=v[@"why"]?:MQText(@"Checking detachment",@"观察脱离状态");
        else if(!v[@"seen18"])f.stringValue=MQText(@"Limited readings",@"读数受限");
        else if(val(v,@"idle18"))f.stringValue=FORMAT(MQText(@"Low activity · %@",@"低活动 · %@"),duration(val(v,@"quietAge18")));
        else if(v[@"heavy"])f.stringValue=FORMAT(MQText(@"High use · %@",@"高占用 · %@"),v[@"heavy"]);
        else f.stringValue=v[@"delta18"]?MQText(@"Monitoring",@"监测中"):FORMAT(MQText(@"Sampling · %@ / 10m",@"采样中 · %@ / 10 分"),duration(val(v,@"seen18")));
    }
    else if(mode.selectedSegment==0)f.stringValue=val(v,@"busy")?FORMAT(MQText(@"%@  ·  %@ high use",@"%@  ·  %@ 个高占用"),v[@"n"],v[@"busy"]):([v[@"n"] stringValue]?:@"—");
    else if(mode.selectedSegment==1)f.stringValue=v[@"heavy"]?FORMAT(@"%@  ·  ↑ %@",v[@"group"],v[@"heavy"]):v[@"group"];
    else f.stringValue=FORMAT(@"%@ · %@",v[@"app"],v[@"why"]);
    f.textColor=([key isEqual:@"detail"]&&(v[@"heavy"]||val(v,@"busy")))?Orange:Ink;
    if(mode.selectedSegment==3&&[key isEqual:@"detail"]&&v[@"task20"])f.stringValue=FORMAT(@"A%@ / T%@ · %@",v[@"agent20"],v[@"task20"],f.stringValue);
    if(mode.selectedSegment==3&&[key isEqual:@"detail"])f.textColor=val(v,@"growth18")?Red:val(v,@"large19")?Orange:val(v,@"idle18")?Muted:v[@"heavy"]?Orange:Ink;
    f.toolTip=f.stringValue;return f;
}
-(void)ask:(id)sender{
    NSDictionary *v=[self selected];if(pending||mode.selectedSegment!=2||![v[@"eligible"] boolValue])return;
    NSAlert *a=[NSAlert new];a.alertStyle=NSAlertStyleWarning;
    a.messageText=FORMAT(MQText(@"Ask %@ (PID %@) to quit?",@"请求 %@（PID %@）退出？"),v[@"name"],v[@"pid"]);
    a.informativeText=FORMAT(MQText(@"Previously under %@. Detached for %@, quiet for %@. Footprint %@. This may interrupt work or lose unsaved data. MacQueue will check again and send SIGTERM once.",@"来自 %@，已脱离 %@，静置 %@，内存占用 %@。退出可能中断任务或丢失未保存的工作。MacQueue 将再次核对，最多发送一次 SIGTERM。"),v[@"app"],duration(val(v,@"age")),duration(val(v,@"idle")),memText(val(v,@"mem")));
    [a addButtonWithTitle:MQText(@"Cancel",@"取消")];[a addButtonWithTitle:MQText(@"Request quit",@"请求退出")].hasDestructiveAction=YES;
    pending=YES;end.enabled=NO;
    [a beginSheetModalForWindow:self.window completionHandler:^(NSModalResponse code){
        self->pending=NO;[self updateExit];
        if(code!=NSAlertSecondButtonReturn)return;
        long long before=headroom14();
        if(![self->source requestExit:v]){self->outcome.stringValue=MQText(@"Check failed or activity changed. No signal sent.",@"复核未通过或状态已改变，未发送退出请求。");return;}
        self->pending=YES;self->end.enabled=NO;self->outcome.stringValue=MQText(@"Checking for exit…",@"正在核对退出结果…");
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,2*NSEC_PER_SEC),dispatch_get_main_queue(),^{
            int pid=[v[@"pid"] intValue];
            BOOL gone=kill(pid,0)!=0&&errno==ESRCH;
            self->outcome.stringValue=gone?FORMAT(MQText(@"PID %d exited · Footprint %@ · Estimated available memory change %+.0f MB",@"PID %d 已退出 · 原占用 %@ · 可用内存估算变化 %+.0f MB"),pid,memText(val(v,@"mem")),(double)(headroom14()-before)):MQText(@"Exit unconfirmed. No force quit.",@"尚未确认退出，不会强制结束。");
            self->pending=NO;[self->source scan];[self updateExit];
        });
    }];
}
@end
