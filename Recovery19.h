// Lifecycle evidence never comes from synced reports. Unknown is not idle.
static BOOL jobsBusy19(NSDictionary *jobs){
    if(!jobs)return YES;
    for(NSString *k in @[@"wait",@"run"]){
        if(jobs[k]&&![jobs[k] isKindOfClass:NSDictionary.class])return YES;
        for(id x in [Dict(jobs[k]) allValues]){
            if(![x isKindOfClass:NSDictionary.class]||!x[@"app"]||[x[@"app"] isEqual:@"google"])return YES;
        }
    }
    return NO;
}
static NSDictionary *activity19(NSString *scope,NSDictionary *d,NSDictionary *q,double now){
    int state=MQUnknown19;NSUInteger idle=0;
    NSDictionary *entries=[d[@"scope"] isEqual:scope]?Dict(d[@"entries"]):@{};
    BOOL unknown=!entries.count||entries.count>256||val(d,@"overflow")||!val(d,@"seq");
    double at=number(d[@"at"]),uncertain=number(d[@"uncertain"]);
    if(at<=0||at>now||uncertain>=now-900)unknown=YES;
    BOOL busy=NO;
    for(NSString *k in entries){
        NSDictionary *v=Dict(entries[k]);double seen=number(v[@"at"]);
        if(!matches(k,@"^[a-f0-9]{64}$")||seen<=0||seen>at||!val(v,@"seen"))unknown=YES;
        if(val(v,@"state")==2)idle++;
        else if(val(v,@"state")==1)busy=YES;
        else unknown=YES;
    }
    if(!scope.length)state=MQOff19;
    else if(!q)state=MQUnknown19;
    else if(jobsBusy19(q))state=MQQueue19;
    else if(busy)state=MQActive19;
    else if(!unknown)state=now-at>900?MQExpired19:now-at<30?MQSettling19:MQIdle19;
    return @{@"state":@(state),@"seen":@(entries.count),@"idle":@(idle),@"seq":@(val(d,@"seq"))};
}
static NSDictionary *reading19(NSDictionary *r,pid_t pid,double now){
    if(pid<=1||now-number(r[@"wall"])>7||now<number(r[@"wall"]))return nil;
    BOOL present=NO;long long m=0,ls=0;
    for(NSDictionary *v in r[@"agents18"]){
        int k=(int)val(v,@"role18");
        if(k>=MQRoleCount18||k==MQDetached18)continue;
        if(k==MQMain18&&val(v,@"pid")==pid&&val(v,@"own"))present=YES;
        if(val(v,@"rss"))continue;
        m+=val(v,@"mem");
        if(k==MQLanguage18)ls+=val(v,@"mem");
    }
    if(!present||!m)return nil;
    return @{@"at":r[@"wall"],@"m":@(m),@"ls":@(ls),@"swap":@(llround(MAX(0.,swapUsed())*1024)),@"free":@(headroom14())};
}
static NSDictionary *pair19(NSDictionary *a,NSDictionary *b,BOOL assisted){
    if(!val(a,@"m")||!val(b,@"m")||number(b[@"at"])<=number(a[@"at"]))return nil;
    return @{@"at":b[@"at"],@"before":a[@"m"],@"after":b[@"m"],@"ls0":a[@"ls"],@"ls1":b[@"ls"],
        @"swap0":a[@"swap"],@"swap1":b[@"swap"],@"free0":a[@"free"],@"free1":b[@"free"],@"assisted":@(assisted)};
}
// A gap or a launch identity change invalidates authorization. Manual relaunches
// are measured, but observations never by themselves trigger any app action.
#ifdef MQ_FIXTURE19
#define MQ_BUNDLE19 @"local.macqueue.test.restart19b"
#else
#define MQ_BUNDLE19 @"com.google.antigravity"
#endif
static NSRunningApplication *desktopApp19(void){
    NSArray *matches19=[NSRunningApplication runningApplicationsWithBundleIdentifier:MQ_BUNDLE19];
    return matches19.count==1?matches19.firstObject:nil;
}
static BOOL sameApp19(NSRunningApplication *a,NSRunningApplication *b){
    return a&&b&&a.processIdentifier==b.processIdentifier&&[a.launchDate isEqual:b.launchDate]&&[a.bundleURL isEqual:b.bundleURL];
}
static BOOL installedApp19(NSRunningApplication *a){
    NSURL *u=a.bundleURL;
    // NSURL can rewrite /private/tmp to /tmp. Verify the real filesystem path directly.
    char resolved[PATH_MAX];
    if(!u.isFileURL||!realpath(u.fileSystemRepresentation,resolved)||![u.path isEqual:S(resolved)]||a.processIdentifier<=1||!a.launchDate)return NO;
#ifndef MQ_FIXTURE19
    if(![u.lastPathComponent isEqual:@"Antigravity.app"]||
       ![@[@"/Applications",join(NSHomeDirectory(),@"Applications")] containsObject:u.URLByDeletingLastPathComponent.path])return NO;
#endif
    NSDictionary *info=[NSDictionary dictionaryWithContentsOfURL:[u URLByAppendingPathComponent:@"Contents/Info.plist"]];
    return [info[@"CFBundleIdentifier"] isEqual:MQ_BUNDLE19]&&[a.bundleIdentifier isEqual:MQ_BUNDLE19];
}
@interface MQRecovery19 : NSObject
@property(nonatomic,strong) NSRunningApplication *app,*closing;
@property(nonatomic,copy) NSString *scope,*message;
@property(nonatomic,copy) NSDictionary *activity,*last,*before,*result,*health;
@property(nonatomic) double deadline,opened,tickTime;
@property(nonatomic) BOOL assisted,reopening,reviewBlocked21;
-(void)tick:(NSDictionary*)report enabled:(BOOL)on;
-(BOOL)ready;
-(BOOL)request:(NSString*)expected seq:(long long)seq;
-(NSString*)description19;
@end
@implementation MQRecovery19
-(BOOL)ready{
    return !_reviewBlocked21&&!_closing&&!_reopening&&_scope.length&&val(_activity,@"state")==MQIdle19&&_last&&
        NSDate.date.timeIntervalSince1970-number(_last[@"at"])<8&&_app.finishedLaunching&&!_app.terminated&&installedApp19(_app);
}
-(NSString*)description19{
    if(_message.length)return _message;
    if(_before)return _app?MQText(@"Measuring the new app for 30 seconds…",@"重启后观察 30 秒…"):MQText(@"Waiting up to 5 min for a new launch…",@"等待重新打开应用，最多 5 分钟…");
    if(_result)return FORMAT(@"%@  ·  %@",whenText(val(_result,@"at")),recoveryNote19(_result));
    return MQText(@"Review and save all work before restarting. A manual relaunch within 5 min also records the change.",@"先检查所有任务并保存。手动退出后 5 分钟内重开，也会记录重启前后的变化。");
}
-(void)tick:(NSDictionary*)report enabled:(BOOL)on{
    double now=NSDate.date.timeIntervalSince1970;
    BOOL gap=_tickTime&&(now-_tickTime>10||now<_tickTime);_tickTime=now;
    NSRunningApplication *current=desktopApp19();
    if(gap){
        _scope=nil;_last=nil;_before=nil;
        if(_closing){_closing=nil;_message=MQText(@"Observation interrupted. Reopen manually.",@"观察中断，请手动重新打开。");}
    }
    if(_closing){
        NSRunningApplication *old=_closing;
        if(now>_deadline){
            _closing=nil;_message=MQText(@"Quit timed out. No force quit. Check Antigravity.",@"退出未确认，不会强制退出。请检查 Antigravity。");
            _assisted=NO;
        }else if(old.terminated){
            _closing=nil;
            if(!current&&installedApp19(old)&&![NSRunningApplication runningApplicationsWithBundleIdentifier:MQ_BUNDLE19].count){
                _reopening=YES;_message=MQText(@"Reopening Antigravity…",@"正在重新打开 Antigravity…");
                NSWorkspaceOpenConfiguration *cfg=NSWorkspaceOpenConfiguration.configuration;
                cfg.activates=NO;cfg.createsNewApplicationInstance=NO;
                [NSWorkspace.sharedWorkspace openApplicationAtURL:old.bundleURL configuration:cfg completionHandler:^(NSRunningApplication *started,NSError *error){
                    dispatch_async(dispatch_get_main_queue(),^{
                        self.reopening=NO;
                        self.message=(!started||error)?MQText(@"Reopen failed. Open the app manually.",@"重新打开失败，请手动打开应用。"):nil;
                    });
                }];
            }else _message=current?nil:MQText(@"App changed. Reopen it manually.",@"应用已改变，请手动重开。");
        }
    }
    if((_app||current)&&!sameApp19(_app,current)){
        if(_last&&now-number(_last[@"at"])<10&&!_before)_before=_last;
        _last=nil;_scope=nil;_app=current;_opened=now;
    }
    if(!on||!current||_closing||_reopening)_scope=nil;
    else if(!_scope)_scope=NSUUID.UUID.UUIDString;
    if(_before&&((!current&&now-number(_before[@"at"])>300)||now-number(_before[@"at"])>345)){_before=nil;_assisted=NO;}
    if(current&&!_closing&&number(report[@"wall"])>=_opened){
        NSDictionary *sample=reading19(report,current.processIdentifier,now);
        if(sample){
            _last=sample;
            if(_before&&number(sample[@"at"])-_opened>=30){
                _result=pair19(_before,sample,_assisted);_before=nil;_assisted=NO;_message=nil;
            }
        }
    }
    _activity=activity19(_scope,loadJSON(file(@"activity19.json")),loadJSON(file(@"jobs.json")),now);
    BOOL recent=_last&&now-number(_last[@"at"])<8;
    _health=@{@"at":@((long long)now),@"state":_activity[@"state"],@"idle":_activity[@"idle"],@"seen":_activity[@"seen"],
        @"ag":recent?_last[@"m"]:@0,@"ls":recent?_last[@"ls"]:@0,@"large":report[@"large19"]?:@0,@"threshold":@(highThreshold19())};
}
-(BOOL)request:(NSString*)expected seq:(long long)seq{
    if(![self ready]||![_scope isEqual:expected]||seq<=0||!sameApp19(_app,desktopApp19()))return NO;
    double now=NSDate.date.timeIntervalSince1970;
    int fd=open(file(@"activity19.lock").fileSystemRepresentation,O_RDWR|O_CLOEXEC|O_NOFOLLOW);
    if(fd<0)return NO;
    if(flock(fd,LOCK_EX|LOCK_NB)!=0){close(fd);return NO;}
    NSDictionary *d=activity19(_scope,loadJSON(file(@"activity19.json")),loadJSON(file(@"jobs.json")),now);
    NSDictionary *ctl=loadJSON(file(@"control.json"));
    BOOL ok=val(d,@"state")==MQIdle19&&val(d,@"seq")==seq&&[ctl[@"scope19"] isEqual:_scope]&&
        val(ctl,@"on")&&monitor21(ctl)&&(!ctl[@"track21"]||track21(ctl))&&val(Dict(ctl[@"links"]),@"google")==1&&val(ctl,@"desktop19")==_app.processIdentifier&&
        now>=_tickTime&&now-_tickTime<=3&&now>=number(_last[@"at"])&&installedApp19(_app)&&
        val(readProcess17(_app.processIdentifier),@"own")&&sameApp19(_app,desktopApp19());
    // Never send signals to internal processes. A normal app quit can be cancelled.
    if(ok)ok=[_app terminate];
    close(fd);
    if(!ok)return NO;
    _closing=_app;_before=_last;_assisted=YES;_deadline=now+30;_scope=nil;
    _message=MQText(@"Waiting for a normal quit. Check the app for save prompts.",@"等待正常退出，请留意应用的保存提示。");return YES;
}
@end
