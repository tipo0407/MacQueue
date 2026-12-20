// Included within App. Links are local files or constant GitHub destinations.
- (void)makePublic32 {
    about32=[[NSView alloc]initWithFrame:v.bounds];[v addSubview:about32];about32.hidden=YES;
    button(about32,MQText(@"‹  Back",@"‹  返回"),9,8,68,self,@selector(back32:)).contentTintColor=actionColor();
    NSTextField *name=textAt(about32,@"MacQueue 4.0   ·   Public Beta",83,13,255,13,.33,Ink);
    name.alignment=NSTextAlignmentRight;
    divider(about32,40);
    textAt(about32,MQText(@"Check daily for updates",@"每天自动检查更新"),20,55,272,13,.26,Ink);
    checkDaily32=toggle(about32,49,self,@selector(updateSwitch32:),0);
    textAt(about32,MQText(@"Reads a public file on GitHub. No automatic installs.",@"仅读取 GitHub 公开文件。不会自动下载安装。"),20,78,322,11,0,Muted);
    checkState32=textAt(about32,@"",20,104,320,12.5,.25,Ink);
    checkTime32=textAt(about32,@"",20,125,320,11,0,Muted);
    checkButton32=button(about32,MQText(@"Check now",@"立即检查"),14,149,144,self,@selector(manual32:));
    checkButton32.contentTintColor=actionColor();
    release32=button(about32,MQText(@"Releases ↗",@"下载与版本说明 ↗"),168,149,168,self,@selector(releases32:));
    release32.contentTintColor=actionColor();
    divider(about32,186);
    textAt(about32,MQText(@"Feedback",@"反馈与建议"),20,199,300,13,.3,Ink);
    textAt(about32,MQText(@"GitHub issues are public. You review and submit.",@"GitHub 议题公开可见，由你检查后自行提交。"),20,222,324,11.4,0,Muted);
    textAt(about32,MQText(@"No device details, logs or tasks are attached.",@"不会附加设备信息、日志或任务记录。"),20,240,324,11.4,0,Muted);
    button(about32,MQText(@"Report a bug ↗",@"报告问题 ↗"),13,264,148,self,@selector(feedback32:)).contentTintColor=actionColor();
    NSButton *idea=button(about32,MQText(@"Suggest a feature ↗",@"提出建议 ↗"),167,264,172,self,@selector(feedback32:));
    idea.tag=1;idea.contentTintColor=actionColor();
    divider(about32,304);
    textAt(about32,MQText(@"Privacy and terms",@"隐私与条款"),20,318,310,13,.3,Ink);
    NSArray *docLabels32=@[MQText(@"Privacy",@"隐私政策"),MQText(@"MIT license",@"MIT 许可"),MQText(@"Disclaimer",@"免责声明")];
    for(int j=0;j<3;j++){
        NSButton *doc=button(about32,docLabels32[j],9+114*j,344,111,self,@selector(document32:));
        doc.tag=j;doc.contentTintColor=actionColor();
    }
    divider(about32,381);
    textAt(about32,MQText(@"Open source  ·  MIT",@"开源软件  ·  MIT"),20,397,173,11.5,.1,Muted);
    button(about32,MQText(@"View source ↗",@"查看源码 ↗"),189,391,152,self,@selector(source32:)).contentTintColor=actionColor();
    [self updateUI32];
}
- (void)updateUI32 {
    if(!about32)return;
    checkDaily32.state=updates32.automatic;
    checkButton32.enabled=!updates32.task;checkState32.stringValue=updates32.message;
    checkState32.textColor=updates32.available?actionColor():Ink;
    release32.title=updates32.available?MQText(@"View update ↗",@"查看更新 ↗"):MQText(@"Releases ↗",@"下载与版本说明 ↗");
    NSTimeInterval t=[updates32.prefs doubleForKey:@"Attempt32"];
    checkTime32.stringValue=t?FORMAT(MQText(@"Last attempt  ·  %@",@"上次检查  ·  %@"),whenText((long long)t)):
        MQText(@"GitHub can see your IP when you check.",@"检查时 GitHub 可以看到你的 IP 地址。");
    aboutButton32.title=updates32.available?MQText(@"Update ↑",@"有更新 ↑"):MQText(@"About",@"关于");
}
- (void)about32:(id)sender {
    front.hidden=settings.hidden=YES;about32.hidden=NO;[self updateUI32];
}
- (void)back32:(id)sender {
    about32.hidden=YES;settings.hidden=NO;front.hidden=YES;[self redraw];
}
- (void)manual32:(id)sender{[updates32 check];}
- (void)updateSwitch32:(NSSwitch*)sender{[updates32 setAutomaticCheck:sender.state==NSControlStateValueOn];}
- (void)open32:(NSURL*)url {
    [pop performClose:nil];
    if(!url||![NSWorkspace.sharedWorkspace openURL:url])
        alert(MQText(@"Could not open link",@"无法打开链接"),MQText(@"Please check your default browser.",@"请检查默认浏览器。"),MQText(@"OK",@"好"),NO);
}
- (void)source32:(id)sender {[self open32:[NSURL URLWithString:MQRepo32]];}
- (void)releases32:(id)sender {[self open32:[NSURL URLWithString:[MQRepo32 stringByAppendingString:@"/releases"]]];}
- (void)document32:(NSButton*)b {
    if(b.tag<0||b.tag>2)return;
    [self open32:[NSBundle.mainBundle URLForResource:@[@"Privacy",@"License",@"Disclaimer"][b.tag] withExtension:@"html"]];
}
- (void)feedback32:(NSButton*)b {
    [pop performClose:nil];
    BOOL idea=b.tag==1;
    if(alert(MQText(@"Open a public GitHub draft?",@"打开 GitHub 公开议题草稿？"),
       MQText(@"GitHub will open in your browser. MacQueue attaches nothing. Exclude personal details, code, logs, paths, keys and screenshots with private content. Only submit information you want to make public.",
              @"即将在浏览器中打开 GitHub，不会自动提交或附加数据。请勿填写个人信息、代码、日志、路径、密钥或含隐私的截图。请只提交愿意公开的信息。"),
       MQText(@"Open draft",@"打开草稿"),YES))[self open32:issue32(idea)];
}
