// App methods. One view is used both for a new profile and for later checks.
-(void)buildSetup41:(NSView*)a {
    label40(a,MQText(@"1   Choose your apps",@"1   选择要接入的应用"),61,26,17,YES);
    for(int i=0;i<3;i++){
        int y=96+29*i;
        choices41[i]=[NSButton checkboxWithTitle:nameOf(i) target:self action:@selector(refresh41:)];
        choices41[i].frame=box40(26,y-2,161,25);
        choices41[i].state=!!val(found,key(i))&&integer(installed[key(i)])==0;
        [a addSubview:choices41[i]];
        status41[i]=label40(a,@"",y,23,12,NO);status41[i].frame=box40(194,y+1,430,23);
    }
    action41=action40(a,MQText(@"Connect selected",@"接入所选应用"),20,179,182,self,@selector(attach41:));
    label41=label40(a,@"",183,46,12,NO);label41.frame=box40(211,181,413,46);
    rule40(a,225);
    label40(a,MQText(@"2   Set your resource budget",@"2   选择资源策略"),237,25,17,YES);
    recommended41=label40(a,@"",268,42,13,NO);recommended41.frame=box40(26,267,418,42);
    apply41=action40(a,MQText(@"Apply suggestion",@"应用建议"),447,262,181,self,@selector(suggest41:));
    rule40(a,310);
    label40(a,MQText(@"3   Verify a real call",@"3   验证真实调用"),321,25,17,YES);
    scheduling41=[NSButton checkboxWithTitle:MQText(@"Schedule heavy work",@"自动调度重任务") target:self action:@selector(switch41:)];
    scheduling41.frame=box40(411,320,211,26);[a addSubview:scheduling41];
    next41=label40(a,@"",352,49,13,NO);
    rule40(a,399);
    health41=label40(a,@"",410,23,13,YES);
    more41=label40(a,@"",434,20,12,NO);
    test41=action40(a,MQText(@"Check now",@"立即检查"),19,461,133,self,@selector(checkNow41:));
    action40(a,MQText(@"Backups",@"配置备份"),159,461,130,self,@selector(backups:));
    action40(a,MQText(@"Settings",@"设置"),298,461,130,self,@selector(settings41:));
    action40(a,MQText(@"Done",@"完成"),487,461,142,self,@selector(close41:));
}
-(void)close41:(id)sender {[hub40 close];}
-(void)settings41:(id)sender {
    [hub40 close];if(!pop.shown)[self show:nil];front.hidden=YES;settings.hidden=NO;about32.hidden=YES;[self redraw];
}
-(void)setup41:(id)sender {
    if(!hub40)[self build40];
    tabs40.selectedSegment=4;[self open40:sender];
    [self checkNow41:nil];
}
-(void)attach41:(id)sender {
    if(busy)return;
    busy=YES;
    BOOL had=linked41(installed)||policy40.adapters.count;
    int failed=0;
    for(int i=0;i<3;i++){
        if(!choices41[i].enabled||!choices41[i].state||integer(installed[key(i)])!=0)continue;
        if(!config("attach",i))failed|=1<<i;
    }
    installed=readJSON(@"links.json");legacy16=readJSON(@"legacy16.json");expected41|=linked41(installed);
    if(!had&&linked41(installed)){
        // A fresh connection on this page starts in observation mode.
        enabled=NO;[NSUserDefaults.standardUserDefaults setInteger:1 forKey:@"MonitorOnly"];
    }
    failed41=failed;busy=NO;[self invalidate21];[self checkNow41:nil];[self refresh41:nil];
}
-(void)switch41:(NSButton*)sender {
    if(!linked41(installed)&&!policy40.adapters.count)return;
    master.state=sender.state;[self changeMode:master];[self refresh41:nil];
}
-(void)suggest41:(id)sender {
    if(mode14)return;
    policy40.style=recommendation41(ram14());
    [NSUserDefaults.standardUserDefaults setInteger:policy40.style+1 forKey:@"Style40"];
    [self updatePolicy];[self refresh41:nil];[self redraw];
}
-(void)checkNow41:(id)sender {
    if(sender){unread41=NO;gap41=0;failed41=0;if(!disk41)disk41=lifecycle41(MQStarted41,time(NULL));}
    [self scanApps];
    [self audit41];
    if(monitoring||tracking)[processes scan];
    [self refresh41:nil];[self redraw];
}
-(void)audit41 {
    // Discard results if an explicit attach/detach or another scan raced us.
    NSUInteger token=++auditToken41;
    int mask=linked41(installed)|expected41;
    NSString *home=S(getenv("HOME"));
    NSString *script=join(NSBundle.mainBundle.resourcePath,@"Agent.pl");
    checking41=YES;
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_UTILITY,0),^{
        int bad=checkHooks41(mask,home,script);
        dispatch_async(dispatch_get_main_queue(),^{
            if(token!=self->auditToken41)return;
            self->checking41=NO;self->checked41=time(NULL);
            self->broken41=bad|(mask&~linked41(self->installed));
            [self refresh41:nil];[self redraw];
        });
    });
}
-(NSString*)warning41 {
    return healthState41(healthy&&disk41&&!review40.failed,monitorLost41(monitoring,scanSince41,processes.report,time(NULL)),
      broken41|failed41,unread41,NO);
}
-(void)refresh41:(id)sender {
    if(!hub40||tabs40.selectedSegment!=4)return;
    long long now=time(NULL);int wanted=0,paired=0;
    for(int i=0;i<3;i++){
        BOOL linked=integer(installed[key(i)])==1;
        BOOL foundHere=!!val(found,key(i));
        NSButton *b=choices41[i];
        b.enabled=!busy&&!linked&&foundHere&&integer(installed[key(i)])==0;
        if(linked)b.state=NSControlStateValueOn;
        if(!b.enabled&&!linked)b.state=NSControlStateValueOff;
        if(b.enabled&&b.state)wanted++;
        BOOL problem=((broken41|failed41)&(1<<i))||integer(installed[key(i)])<0;
        BOOL confirmed=linked&&tracking&&!problem&&recentPair41(processes.report,key(i),now);
        if(confirmed)paired++;
        NSString *state=problem?MQText(@"Check hooks in Settings · missing, changed or unreadable",@"请在设置检查钩子，配置缺失、已修改或不可读"):
          !linked?(foundHere?MQText(@"Detected · available to connect",@"已检测到 · 可接入"):MQText(@"No desktop app found · see Settings for CLI",@"未检测到桌面应用 · 命令行客户端请在设置中接入")):
          !tracking?MQText(@"Configured · tracking off",@"已配置 · 追踪关闭"):confirmed?evidence20(processes.report,key(i)):
          val(processes.report[@"evidence20"],key(i))==7?MQText(@"Configured · last callback over 15 min ago",@"已配置 · 上次回调超过 15 分钟"):
          MQText(@"Configured · awaiting paired callbacks",@"已配置 · 等待前后回调配对");
        if(linked&&i==1&&val(legacy16,@"codex")&&!problem)state=[state stringByAppendingString:MQText(@" · 8 min limit",@" · 8 分钟上限")];
        status41[i].stringValue=state;status41[i].textColor=problem?Orange:confirmed?actionColor():Muted;
    }
    action41.enabled=wanted>0;
    label41.stringValue=wanted?(enabled?MQText(@"Backs up settings and adds local hooks. Scheduling is already on.",@"将备份配置并添加本机钩子。当前已开启调度。"):
        MQText(@"Backs up settings and adds local hooks. Observe first, then enable scheduling in step 3.",@"将备份配置并添加本机钩子。先观察，在第 3 步按需启用调度。")):
        MQText(@"Use Settings to manage individual hooks. No automatic report uploads on a fresh install.",@"在设置管理各客户端的钩子。新安装不会自动上传报告。");
    int recommended=recommendation41(ram14());
    recommended41.stringValue=FORMAT(MQText(@"%lld GB  ·  Suggested %@  ·  Current %@\n%@",@"%lld GB  ·  建议%@  ·  当前%@\n%@"),ram14()/1024,profiles40()[recommended],mode14?MQText(@"Manual",@"手动"):profiles40()[policy40.style],
        mode14?MQText(@"Select Auto in Settings to use profiles.",@"在设置中选择智能并发后可使用策略。"):
        recommended==0?MQText(@"Keep more headroom for foreground work.",@"多留一些内存给前台应用。"):MQText(@"Allow learned pairs when capacity is available.",@"有余量时允许已掌握成本的任务并行。"));
    apply41.enabled=!mode14&&policy40.style!=recommended;
    scheduling41.enabled=linked41(installed)||policy40.adapters.count;scheduling41.state=enabled;
    next41.stringValue=!tracking?MQText(@"Enable Task tracking to verify call pairs. Scheduling is independent.",@"开启任务追踪可验证配对，自动调度独立生效。"):
      FORMAT(MQText(@"Run a local command in a new session. Review Codex Hooks if prompted. A pair confirms a recent round trip. %@",@"请在新会话运行一次本机命令，按提示在 Codex 审核钩子。配对表示最近收到了前后回调。%@"),
        enabled?MQText(@"Eligible heavy calls can wait.",@"符合条件的重任务可排队。"):[self using30]?MQText(@"Shadow Mode only previews.",@"影子模式只预演。"):MQText(@"Scheduling is off.",@"自动调度已关闭。"));
    test41.enabled=!checking41;
    NSString *issue=[self warning41];
    NSString *state=issue?:checking41?MQText(@"Checking…",@"检查中…"):!monitoring?MQText(@"Monitor paused",@"资源监测已暂停"):
        !freshScan41(processes.report,now)?MQText(@"Waiting for a sample",@"等待采样"):MQText(@"Monitor active",@"资源监测正常");
    health41.stringValue=FORMAT(MQText(@"%@   ·   %d/3 paired   ·   %@",@"%@   ·   %d/3 已配对   ·   %@"),state,paired,previousText41(previous41));
    health41.textColor=issue?Orange:Ink;
    more41.stringValue=FORMAT(@"%@    ·    %@",checked41?FORMAT(MQText(@"Hook check %@",@"钩子检查 %@"),whenText(checked41)):MQText(@"Checking hooks",@"正在检查钩子"),
        gap41?FORMAT(MQText(@"Sampling resumed %@",@"采样已恢复 %@"),whenText(gap41)):wake41?FORMAT(MQText(@"Last wake %@",@"上次唤醒 %@"),whenText(wake41)):MQText(@"Checks stay on this Mac",@"检查结果仅保存在本机"));
}
-(void)sleep41:(NSNotification*)note {
    sleeping41=YES;lastTick41=time(NULL);[review40 pause];
    processes.generation21++;processes.report=nil;history.resources17=nil;
}
-(void)wake41:(NSNotification*)note {
    sleeping41=NO;wake41=scanSince41=time(NULL);gap41=0;
    lastTick41=wake41;cap=(MQCapacity){0};hold=wake41+15;
    recovery.last=nil;recovery.before=nil;[self invalidate21];[self audit41];
}
