#import "Frameworks.h"
#import "Language.h"
#include <sys/types.h>
#include <sys/sysctl.h>
#include <sys/stat.h>
#include <sys/file.h>
#include <sys/wait.h>
#include <unistd.h>
#include <spawn.h>
#include <stdio.h>
#include <time.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <crt_externs.h>
#define W 360
#define H 427
#define F(x,y,w,h) NSMakeRect((x),H-(y)-(h),(w),(h))
#define S(x) [NSString stringWithUTF8String:(x)]
#define FORMAT(s,...) [NSString stringWithFormat:(s),__VA_ARGS__]
#define Ink [NSColor labelColor]
#define Muted [NSColor secondaryLabelColor]
#define Green [NSColor systemGreenColor]
#define Orange [NSColor systemOrangeColor]
#define Red [NSColor systemRedColor]
#define Blue [NSColor systemBlueColor]
#define Dict(x) ([(x) isKindOfClass:[NSDictionary class]]?(NSDictionary*)(x):[NSDictionary new])
static NSString *base;
static int instance;
static NSString *scope20;
static int signalLevel(void) {
    unsigned p=0; size_t len=sizeof p;
    if (sysctlbyname("kern.memorystatus_vm_pressure_level",&p,&len,NULL,0)) return 0;
    return (p==1||p==2||p==4)?(int)p:0;
}
static double swapUsed(void) {
    struct xsw_usage usage={0}; size_t n=sizeof usage;
    if (sysctlbyname("vm.swapusage",&usage,&n,NULL,0)) return -1;
    return (double)usage.xsu_used/1073741824.;
}
static NSString *file(NSString *name) {return [base stringByAppendingPathComponent:name];}
static NSDictionary *readJSON(NSString *name) {
    NSData *d=[NSData dataWithContentsOfFile:file(name)];
    if (!d) return [NSDictionary new];
    id value=[NSJSONSerialization JSONObjectWithData:d options:0 error:NULL];
    return Dict(value);
}
static int integer(id x) { return [x isKindOfClass:[NSNumber class]]?(int)[x integerValue]:0; }
static double number(id x) {return [x isKindOfClass:[NSNumber class]]?[x doubleValue]:0;}
static NSString *key(int i) {return (@[@"claude",@"codex",@"google"])[i];}
static NSString *nameOf(int i) {return (@[@"Claude Code",@"Codex",@"Antigravity"])[i];}
static NSString *configPath(int i) {return (@[@"~/.claude/settings.json",@"~/.codex/hooks.json",@"~/.gemini/config/hooks.json"])[i];}
static BOOL config(const char *action,int i) {
    NSString *script=[[[NSBundle mainBundle] resourcePath] stringByAppendingPathComponent:@"Agent.pl"];
    const char *args[]={"/usr/bin/perl","-f",[script fileSystemRepresentation],action,[key(i) UTF8String],NULL};
    pid_t child=0;
    if(posix_spawn(&child,args[0],NULL,NULL,(char *const *)args,*_NSGetEnviron())!=0) return NO;
    int status=-1;
    while(waitpid(child,&status,0)<0){if(errno!=EINTR)return NO;}
    return WIFEXITED(status)&&WEXITSTATUS(status)==0;
}
static NSColor *tint(int p) {return p==1?Green:p==2?Orange:p==4?Red:Muted;}
static NSColor *actionColor(void) {
    return [NSColor colorWithName:nil dynamicProvider:^NSColor *(NSAppearance *a){
        BOOL dark=[[a bestMatchFromAppearancesWithNames:@[NSAppearanceNameAqua,NSAppearanceNameDarkAqua]] isEqual:NSAppearanceNameDarkAqua];
        return dark?[NSColor colorWithSRGBRed:.37 green:.90 blue:.81 alpha:1]:
                    [NSColor colorWithSRGBRed:.01 green:.39 blue:.38 alpha:1];
    }];
}
static void roundRect(NSRect r,double radius,NSColor *c) {
    [c setFill]; [[NSBezierPath bezierPathWithRoundedRect:r xRadius:radius yRadius:radius] fill];
}
@interface Panel : NSView @end
@implementation Panel
- (void)drawRect:(NSRect)dirty {roundRect([self bounds],0,[NSColor windowBackgroundColor]);}
@end
@interface Chart : NSView {
@public int history[60]; int p;
@public double used,compressed;
}
@end
static NSColor *sea15(void){return [NSColor colorWithSRGBRed:.045 green:.62 blue:.55 alpha:1];}
static NSColor *gold15(void){return [NSColor colorWithSRGBRed:.97 green:.62 blue:.16 alpha:1];}
static NSColor *rest15(void){return [NSColor colorWithWhite:.63 alpha:.52];}
@implementation Chart
- (void)drawRect:(NSRect)dirty {
    NSRect b=self.bounds;double w=b.size.width;
    [[NSBezierPath bezierPathWithRoundedRect:b xRadius:5 yRadius:5] addClip];
    double x=round(w*used),y=round(w*compressed);
    if(x>0){[sea15() setFill];NSRectFill(NSMakeRect(0,0,x,b.size.height));}
    if(y>0){[gold15() setFill];NSRectFill(NSMakeRect(x+1,0,MAX(0,y-1),b.size.height));}
    if(w>x+y+1){[rest15() setFill];NSRectFill(NSMakeRect(x+y+1,0,w-x-y-1,b.size.height));}
}
@end

@interface Badge : NSView { @public NSColor *color; } @end
@implementation Badge
- (void)drawRect:(NSRect)dirty {roundRect([self bounds],MIN(10,self.bounds.size.width/2),self.bounds.size.width<10?color:[color colorWithAlphaComponent:.092]);}
@end
static NSTextField *textAt(NSView *v,NSString *s,double x,double y,double width,double size,double weight,NSColor *color){
    NSTextField *t=[NSTextField labelWithString:s];[t setFont:[NSFont systemFontOfSize:size weight:weight]];
    [t setTextColor:color]; [t setFrame:F(x,y,width,ceil(size*1.45)+1)]; [v addSubview:t]; return t;
}
static NSButton *button(NSView *v,NSString *title,double x,double y,double w,id target,SEL sel){
    NSButton *b=[NSButton buttonWithTitle:title target:target action:sel];
    [b setBordered:NO]; [b setFrame:F(x,y,w,26)]; [b setFont:[NSFont systemFontOfSize:12 weight:.15]];
    [b setContentTintColor:Muted]; [v addSubview:b]; return b;
}
static NSSwitch *toggle(NSView *v,double y,id target,SEL sel,int i) {
    NSSwitch *s=[[NSSwitch alloc] initWithFrame:F(297,y,43,26)];
    [s setTarget:target]; [s setAction:sel]; [s setTag:i]; [v addSubview:s]; return s;
}
static void divider(NSView*v,double y) {
    NSBox *sep=[[NSBox alloc]initWithFrame:F(20,y,320,1)]; [sep setBoxType:2]; [v addSubview:sep];
}
static void badge(NSView *v,double x,double y,NSString *symbol,NSColor *color){
    Badge *b=[[Badge alloc]initWithFrame:F(x,y,34,34)]; b->color=color;[v addSubview:b];
    NSImageView *iv=[[NSImageView alloc] initWithFrame:NSMakeRect(6,6,22,22)];
    [iv setImageScaling:3];[iv setImage:[NSImage imageWithSystemSymbolName:symbol accessibilityDescription:nil]];
    [iv setContentTintColor:color];[b addSubview:iv];
}
static BOOL alert(NSString *title,NSString *info,NSString *ok,BOOL cancel){
    [[NSApplication sharedApplication] activateIgnoringOtherApps:YES];
    NSAlert *a=[NSAlert new];[a setMessageText:title];[a setInformativeText:info];
    [a addButtonWithTitle:ok]; if(cancel)[a addButtonWithTitle:MQText(@"Cancel",@"取消")];
    return [a runModal]==1000;
}

#import "History.h"
#import "Learning.h"
#import "Capacity.h"
#import "Processes.h"
#import "Recovery19.h"
#import "Inspector17.h"
#import "Updates32.h"
#import "Policy40.h"
#import "Review40.h"
#import "Timeline40.h"
#import "Health41.h"

// An explicitly sized monochrome template is tinted by the menu bar itself.
// Keep a text fallback. No pressure-dependent foreground overrides.
static NSImage *statusGlyph(void){
    NSImage *img=[NSImage imageWithSize:NSMakeSize(18,18) flipped:NO drawingHandler:^BOOL(NSRect dst){
        [[NSColor blackColor] setFill];
        for(int i=0;i<3;i++){
            CGFloat y=13.25-5.5*i;
            [[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(.5,y,2.9,2.9)] fill];
            [[NSBezierPath bezierPathWithRoundedRect:NSMakeRect(5,y+.15,12.5-i*2.8,2.6) xRadius:1.25 yRadius:1.25] fill];
        }
        return YES;
    }];
    img.template=YES;
    [img setAccessibilityDescription:@"MacQueue"];
    return img;
}

@interface App : NSObject <NSApplicationDelegate> {
    NSStatusItem *item;
    MQUpdate32 *updates32;
    NSView *about32;
    NSButton *aboutButton32,*checkButton32,*release32;
    NSTextField *checkState32,*checkTime32;
    NSSwitch *checkDaily32;
    BOOL existingSync32;
    MQHistory *history;
    MQReview40 *review40;
    MQPolicy40 *policy40;
    NSWindow *hub40;
    NSView *pages40[5];
    NSButton *choices41[3],*action41,*apply41,*scheduling41,*test41,*entry41;
    NSTextField *status41[3],*health41,*more41,*next41,*recommended41,*label41;
    long long checked41,scanSince41,lastTick41,gap41,wake41;
    NSUInteger auditToken41;
    int broken41,expected41,previous41,failed41;
    BOOL checking41,menuQuit41,disk41,unread41,sleeping41;
    NSSegmentedControl *tabs40,*style40;
    NSPopUpButton *events40,*list40;
    NSButton *flag40,*timer40,*protect40,*remove40;
    NSSlider *slider40;
    MQTimeline40 *timeline40;
    NSTextField *legend40,*instant40,*sample40,*hint40,*footer40,*notes40[3],*metrics40[3];
    NSTextField *reserve40,*model40,*focusState40,*slug40,*adapterState40;
    long long chosen40;
    NSDictionary *published40;
    MQCapacity cap;
    MQProcesses *processes;
    Inspector17 *inspector;
    MQRecovery19 *recovery;
    NSView *front,*settings;
    NSButton *apps15[3];NSImageView *pulse;Badge *glow,*noteBox;
    NSTextField *cpuLine,*loadLine,*noteTitle,*noteInfo;
    NSSwitch *forecastSwitch,*recordSwitch,*monitorSwitch,*taskSwitch;
    BOOL monitoring,tracking,wants30,ready30;
    NSTextField *state30;
    NSTextField *modeLabels[3];
    NSTextField *reportState,*learningLine,*disclosure,*footer;
    NSButton *markButton,*activate,*extend16;
    NSDictionary *legacy16;
    MQLearning *model;
    NSDictionary *found;
    int mode14;
    time_t markAt;
    NSPopover *pop;
    NSView *v;
    Chart *chart;
    NSTextField *pressure,*subtitle,*swap,*labels[3],*details[3],*pairCount21,*statsLabel,*counts;
    NSSwitch *links[3],*master,*login;
    NSSegmentedControl *limit;
    NSDictionary *installed;
    int p,slots,beat,lastWait;
    BOOL enabled,healthy,busy;
    time_t hold,lastSample;
}
@end
@implementation App
#import "Public32.h"
#import "Workspace40.h"
#import "Setup41.h"
- (void)makePanel {
    v=[[Panel alloc] initWithFrame:NSMakeRect(0,0,W,H)];
    front=[[NSView alloc]initWithFrame:v.bounds];settings=[[NSView alloc]initWithFrame:v.bounds];
    [v addSubview:front];[v addSubview:settings];settings.hidden=YES;
    glow=[[Badge alloc]initWithFrame:F(17,15,38,38)];glow->color=sea15();[front addSubview:glow];
    pulse=[[NSImageView alloc]initWithFrame:NSMakeRect(7,7,24,24)];pulse.imageScaling=3;[glow addSubview:pulse];
    pressure=textAt(front,@"",66,12,228,15.5,.34,Ink);
    subtitle=textAt(front,@"",66,35,227,11.25,.02,Muted);
    pairCount21=textAt(front,@"",273,22,69,11.25,.18,Muted);pairCount21.alignment=2;
    entry41=button(front,@"",266,17,84,self,@selector(setup41:));
    [entry41 setAccessibilityLabel:MQText(@"Open Setup & health",@"打开接入与检查")];
    monitorSwitch=toggle(front,267,self,@selector(privacyMode21:),0);
    taskSwitch=toggle(front,267,self,@selector(privacyMode21:),1);
    master=toggle(front,267,self,@selector(changeMode:),2);
    NSArray *titles=@[MQText(@"Resources",@"资源监测"),MQText(@"Task tracking",@"任务追踪"),MQText(@"Scheduling",@"自动调度")];
    NSArray *controls=@[monitorSwitch,taskSwitch,master];
    for(int i=0;i<3;i++){
        int center=69+i*111;
        NSSwitch *sw=controls[i];sw.frame=F(center-27,268,54,26);[sw setAccessibilityLabel:titles[i]];
        modeLabels[i]=textAt(front,titles[i],center-53,248,106,11.4,.16,Ink);modeLabels[i].alignment=1;
    }
    monitorSwitch.toolTip=MQText(@"Scan all processes and show CPU and memory trends. Scheduling uses pressure signals separately.",@"监测全机进程、CPU 和内存趋势。调度单独读取所需的压力信号。");
    taskSwitch.toolTip=MQText(@"Match local tool calls with processes, even with scheduling off. Uses a local session cache.",@"按本机回调和进程推断任务占用，使用会话缓存。暂停调度仍可追踪。");
    master.toolTip=MQText(@"Pause scheduling. Pending calls return to their clients.",@"暂停调度。等待中的请求将交回客户端。");
    chart=[[Chart alloc]initWithFrame:F(18,69,324,9)];[front addSubview:chart];
    chart.toolTip=MQText(@"Estimated RAM. Available includes half the inactive pages.",@"内存估算，可用量包含一半非活跃页。");
    int xs[3]={18,116,256};
    for(int i=0;i<3;i++){
        Badge *dot=[[Badge alloc]initWithFrame:F(xs[i],90,7,7)];dot->color=(@[sea15(),gold15(),rest15()])[i];[front addSubview:dot];
        labels[i]=textAt(front,@"",xs[i]+11,84,i==1?126:85,11.2,.09,Ink);
    }
    cpuLine=textAt(front,@"",18,111,95,12,.13,Muted);
    loadLine=textAt(front,@"",101,111,150,12,.05,Muted);loadLine.alignment=1;
    swap=textAt(front,@"",235,111,107,12,.05,Muted);swap.alignment=2;
    noteBox=[[Badge alloc]initWithFrame:F(16,141,328,62)];noteBox->color=sea15();[front addSubview:noteBox];
    noteTitle=textAt(front,@"",29,149,290,12.8,.26,Ink);
    noteInfo=textAt(front,@"",29,173,293,11.5,.04,Muted);
    textAt(front,@"›",320,155,14,18,.1,Muted);
    NSButton *open=button(front,@"",16,141,328,self,@selector(review:));open.frame=F(16,141,328,62);
    [open setAccessibilityLabel:MQText(@"Resource diagnostics",@"资源诊断")];
    for(int i=0;i<3;i++){
        int x=(int[]){12,135,225}[i];
        apps15[i]=button(front,@"",x,211,((int[]){120,87,121})[i],self,@selector(options:));
        apps15[i].font=[NSFont systemFontOfSize:11.5 weight:.14];
    }
    divider(front,242);
    activate=button(front,MQText(@"Enable scheduling",@"一键开启调度"),17,302,326,self,@selector(activateAll:));
    activate.font=[NSFont systemFontOfSize:13 weight:.25];activate.bezelStyle=NSBezelStyleRounded;
    activate.bezelColor=[NSColor colorWithSRGBRed:.02 green:.40 blue:.40 alpha:1];
    counts=textAt(front,@"",17,332,326,11,.02,Muted);counts.alignment=1;
    divider(front,358);
    NSButton *cfg=button(front,MQText(@"Settings",@"设置"),12,366,95,self,@selector(options:));cfg.contentTintColor=actionColor();
    cfg.image=[NSImage imageWithSystemSymbolName:@"gearshape" accessibilityDescription:nil];cfg.imagePosition=NSImageLeading;
    button(front,MQText(@"Review & policy",@"回放与策略"),110,366,123,self,@selector(open40:)).contentTintColor=actionColor();
    button(front,MQText(@"Quit MacQueue",@"退出 MacQueue"),235,366,112,self,@selector(quit:));
    footer=textAt(front,@"",20,401,255,10.8,.06,Muted);
    button(front,MQText(@"中文",@"English"),282,395,66,self,@selector(changeLanguage:)).contentTintColor=actionColor();

    button(settings,MQText(@"‹  Back",@"‹  返回"),9,8,67,self,@selector(options:)).contentTintColor=actionColor();
    statsLabel=textAt(settings,@"",85,14,254,12,.14,Muted);statsLabel.alignment=2;
    divider(settings,40);
    for(int i=0;i<3;i++){
        double y=47+i*39;
        textAt(settings,nameOf(i),21,y,232,12.5,.27,Ink);
        details[i]=textAt(settings,@"",21,y+17,264,10.7,0,Muted);
        links[i]=toggle(settings,y+3,self,@selector(changeLink:),i);links[i].toolTip=configPath(i);
    }
    divider(settings,167);
    textAt(settings,MQText(@"Heavy task limit",@"重任务并发"),20,181,143,13,.16,Ink);
    limit=[NSSegmentedControl segmentedControlWithLabels:@[MQText(@"Auto",@"智能"),@"1",@"2"] trackingMode:0 target:self action:@selector(changeSlots:)];
    limit.frame=F(171,174,172,29);[settings addSubview:limit];
    learningLine=textAt(settings,@"",20,211,247,11.25,.01,Muted);
    button(settings,MQText(@"Details",@"学习详情"),272,204,73,self,@selector(learnDetails:)).contentTintColor=actionColor();
    divider(settings,236);
    textAt(settings,MQText(@"Local stats",@"运行记录"),20,248,82,12.5,.12,Ink);
    recordSwitch=toggle(settings,242,self,@selector(historyMode:),0);recordSwitch.frame=F(98,242,43,26);
    recordSwitch.toolTip=MQText(@"Pauses reports, learning and sync. Turn off Task tracking separately to stop live task caching.",@"关闭后暂停报告、学习和同步。停止实时任务缓存请另关任务追踪。");
    textAt(settings,MQText(@"Open at login",@"登录时启动"),202,248,93,12.5,.12,Ink);
    login=toggle(settings,242,self,@selector(changeLogin:),0);
    reportState=textAt(settings,@"",20,279,248,11.5,.04,Muted);
    NSButton *data32=button(settings,existingSync32?MQText(@"Sync",@"同步设置"):MQText(@"Privacy",@"隐私政策"),267,273,79,self,existingSync32?@selector(syncOptions:):@selector(document32:));
    data32.tag=0;data32.contentTintColor=actionColor();
    divider(settings,308);
    markButton=button(settings,MQText(@"Flag lag",@"标记卡顿"),10,314,75,self,@selector(mark:));
    button(settings,MQText(@"Health",@"接入检查"),95,314,71,self,@selector(setup41:)).contentTintColor=actionColor();
    button(settings,MQText(@"Help",@"使用说明"),178,314,78,self,@selector(help:));
    aboutButton32=button(settings,MQText(@"About",@"关于"),267,314,82,self,@selector(about32:));aboutButton32.contentTintColor=actionColor();
    disclosure=textAt(settings,@"",12,349,336,10.9,.01,Muted);disclosure.alignment=1;
    extend16=button(settings,MQText(@"Extend Codex",@"延长 Codex 等待"),187,342,164,self,@selector(extendCodex:));
    extend16.contentTintColor=actionColor();
    divider(settings,369);
    textAt(settings,MQText(@"Task predictions",@"任务预测"),20,377,242,12.5,.14,Ink);
    state30=textAt(settings,@"",20,397,270,10.8,.02,Muted);
    forecastSwitch=toggle(settings,380,self,@selector(forecastMode30:),0);
    forecastSwitch.toolTip=MQText(@"Turn scheduling off to preview decisions in Shadow Mode. Requires Resources, Task tracking and Local stats.",@"关闭自动调度即可预演排队。影子模式需要资源监测、任务追踪和运行记录。");
    NSButton *more=button(front,@"",14,393,260,self,@selector(about32:));
    more.toolTip=MQText(@"About, updates, feedback and privacy",@"关于、更新、反馈与隐私");
    [more setAccessibilityLabel:more.toolTip];[self makePublic32];
    NSViewController *vc=[NSViewController new];vc.view=v;
    pop=[NSPopover new];pop.contentViewController=vc;pop.behavior=NSPopoverBehaviorTransient;
}
- (void)options:(id)sender{
    about32.hidden=YES;settings.hidden=!settings.hidden;front.hidden=!settings.hidden;[self redraw];
}

- (BOOL)using30 {return wants30&&ready30&&tracking&&history.recording&&(enabled||monitoring);}
- (void)forecastMode30:(NSSwitch*)sender {
    wants30=sender.state!=0;
    [NSUserDefaults.standardUserDefaults setBool:!wants30 forKey:@"DisablePredict30"];
    if(wants30)ready30=prepare30(NO);
    [self invalidate21];
}
- (void)publish {
    BOOL adaptive=enabled&&mode14==0;
    if(!scope20)scope20=NSUUID.UUID.UUIDString;
    NSDictionary *content=@{@"predict30":@([self using30]),@"shadow30":@([self using30]&&!enabled),@"auto30":@(mode14==0),@"scope20":scope20,@"monitor21":@(monitoring),@"track21":@(tracking),@"collect":@(history.recording),@"on":@(enabled),@"pressure":@(p),@"hold":@((long long)hold),@"slots":@(slots),@"links":installed,@"scope19":recovery.scope?:@"",@"desktop19":@(recovery.app.processIdentifier),
        @"wait16":@YES,@"joint15":@YES,@"cpuHold":@(cap.blocked),@"cpuPct":@(cap.cpu),@"cpuSingle":@(cap.single),@"load15":@(cap.load),@"lightRoom":@(cap.room),
        @"guardHold40":@(policy40.hold),@"guard40":@(policy40.guardKind),@"reserve40":@(policy40.reserve),
        @"adapters40":policy40.adapters?:@[],@"adaptive":@(adaptive),@"measured":@(model.measured),@"headroom":@(model.headroom),@"swapMiB":@(model.swap),
        @"budget":@(model.budget),@"costs":(adaptive||([self using30]&&!mode14))?model.costs:@{}};
    NSData *data=[NSJSONSerialization dataWithJSONObject:content options:0 error:NULL];
    published40=content;
    healthy=[data writeToFile:file(@"control.json") atomically:YES];
}

- (void)redraw {
    NSDictionary *q=readJSON(@"jobs.json");
    long long need30=0;
    int n[3]={0},runners[3]={0},age[3]={0},count=0,run=0,active=0;
    time_t now=time(NULL);
    for(int group=0;group<2;group++) {
        NSArray *jobs=[Dict(q[group?@"run":@"wait"]) allValues];
        for(NSUInteger j=0;j<[jobs count];j++) {
            NSDictionary *r=Dict(jobs[j]);
            if(group) { if(number(r[@"until"])>now){run++;for(int i=0;i<3;i++) if([key(i) isEqualToString:r[@"app"]]) runners[i]++;} continue; }
            if (now-number(r[@"seen"])>=16) continue;
            count++;if(val(r,@"forecast30"))need30=MAX(need30,val(r,@"need30"));
            for(int i=0;i<3;i++) if([key(i) isEqualToString:r[@"app"]]) {n[i]++;int ageNow=(int)(now-number(r[@"at"]));if(ageNow>age[i])age[i]=ageNow;}
        }
    }
    NSDictionary *report=processes.report;
    BOOL large19=monitoring&&val(report,@"large19")>0&&NSProcessInfo.processInfo.systemUptime-number(report[@"time"])<=10;
    BOOL growth18=monitoring&&val(report,@"growing18")>0&&NSProcessInfo.processInfo.systemUptime-number(report[@"time"])<=10;
    NSString *bar18=count?FORMAT(@" MQ %d",count):@" MQ";
    if(growth18||large19||[self warning41])bar18=[bar18 stringByAppendingString:@" !"];
    if(lastWait!=count || !item.button.image || ![item.button.title isEqual:bar18]){
        if (!item.button.image){item.button.image=statusGlyph();item.button.imagePosition=NSImageLeading;}
        [[item button] setTitle:bar18];lastWait=count;
        item.button.toolTip=large19&&!growth18?MQText(@"High memory for 5+ minutes · Open Inside apps",@"持续高占用超过 5 分钟 · 查看应用内部"):growth18?MQText(@"Sustained memory growth · Open Inside apps",@"内存持续增长 · 请查看应用内部"):MQText(@"MacQueue · Memory pressure and task scheduling",@"MacQueue · 内存压力和任务调度");
    }
    [self showReportState];
    [counts setStringValue:FORMAT(MQText(@"Light %d   ·   Resumed %d   ·   Timed out %d",@"轻任务直通 %d    ·    排队后放行 %d    ·    超时 %d"),integer(q[@"light"]),integer(q[@"resumed"]),integer(q[@"expired"]))];
    [counts setToolTip:FORMAT(MQText(@"Released after recovery %d · Missing returns %d. Counts refer to tool calls.",@"压力恢复后放行 %d 项，未收到结束回调 %d 项。按工具调用计数。"),integer(q[@"recovered"]),integer(q[@"unconfirmed"]))];
    NSDictionary *seen=Dict(q[@"seen"]);
    for(int i=0;i<3;i++){
        int link=integer(installed[key(i)]);if(link==1)active++;
        if(!busy) [links[i] setState:link==1];
        NSString *s=integer(found[key(i)])?MQText(@"Detected · Ready to connect",@"已识别 · 等待接入"):MQText(@"Desktop app not found",@"未找到桌面应用");
        double ts=number(seen[key(i)]);
        if(link<0)s=MQText(@"Check settings file and permissions",@"配置不可读，请查看说明");
        if(link==1) {
            s=tracking?evidence20(report,key(i)):link20(9);
            if(val(report[@"evidence20"],key(i))==2 && i==1)s=MQText(@"Awaiting call · Review Codex Hooks",@"待调用 · 检查 Codex Hooks 授权");
            if(runners[i])s=FORMAT(MQText(@"Heavy tasks running · %d",@"%d 项重任务执行中"),runners[i]);
            if(n[i])s=FORMAT(MQText(@"Waiting %d · Longest wait %d s",@"%d 项等待 · 最长 %d 秒"),n[i],age[i]);
        }
        [details[i] setStringValue:s]; [details[i] setTextColor:n[i]?Orange:link<0?Red:Muted];
    }
    int pairedCount=0;
    if(tracking)for(NSString *k in families()){
        if(val(installed,k)==1&&recentPair41(report,k,now))pairedCount++;
    }
    pairCount21.stringValue=tracking?FORMAT(MQText(@"%d/3 paired",@"%d/3 已配对"),pairedCount):MQText(@"Trace off",@"追踪已关");
    pairCount21.textColor=pairedCount?actionColor():Muted;
    pairCount21.toolTip=MQText(@"Clients with paired callbacks in the last 15 minutes.",@"最近 15 分钟出现配对回调的客户端。");
    entry41.toolTip=pairCount21.toolTip;
    int pending=0;for(int i=0;i<3;i++)if(integer(found[key(i)])&&integer(installed[key(i)])!=1)pending++;
    statsLabel.stringValue=FORMAT(MQText(@"Detected %ld  ·  Connected %d",@"已识别 %ld  ·  已配置 %d"),(long)found.count,active);
    activate.enabled=!busy;
    NSString *caption=pending&&!active?MQText(@"Enable scheduling",@"一键开启调度"):MQText(@"Tasks & resources",@"任务与资源");
    activate.bordered=pending&&!active&&activate.enabled;
    activate.contentTintColor=activate.bordered?NSColor.whiteColor:Ink;
    activate.attributedTitle=[[NSAttributedString alloc] initWithString:caption attributes:@{
        NSForegroundColorAttributeName:activate.contentTintColor,NSFontAttributeName:activate.font}];
    disclosure.stringValue=pending?MQText(@"Backs up settings and adds hooks to detected apps.",@"会备份现有配置，并为已识别的应用添加钩子"):(integer(installed[@"codex"])&&!integer(seen[@"codex"])?MQText(@"Trust Hooks in Codex settings, then start a new chat.",@"请在 Codex 设置中信任 Hooks，再用新会话验证"):MQText(@"Local tool calls only. Disconnect any app at any time.",@"仅调度本机回调，可随时单独断开应用"));
    BOOL oldCodex=integer(legacy16[@"codex"])==1;
    extend16.hidden=!oldCodex;extend16.enabled=!busy&&!count&&!run;
    disclosure.frame=F(12,349,oldCodex?179:336,17);
    if(oldCodex)disclosure.stringValue=MQText(@"Codex · 8 min limit",@"Codex · 旧版限时 8 分钟");
    if(integer(legacy16[@"google"])) details[2].stringValue=MQText(@"8 min limit · Check connection",@"仍限 8 分钟 · 请检查接入");
    if(integer(legacy16[@"claude"])) details[0].stringValue=MQText(@"8 min limit · Check connection",@"仍限 8 分钟 · 请检查接入");
    master.enabled=active>0||policy40.adapters.count>0;
    NSString *why=mode14?MQText(@"Manual limit · Learning paused",@"手动上限 · 学习暂停"):model.reason;
    learningLine.stringValue=FORMAT(MQText(@"Limit %d · Samples %d · %@",@"上限 %d 项 · %d 个样本 · %@"),slots,model.total,mode14||!enabled?MQText(@"Paused",@"暂停学习"):(slots==2?MQText(@"Adaptive",@"按需并行"):(p>=2?MQText(@"High pressure",@"高压保护"):MQText(@"Single task",@"保守运行"))));
    learningLine.toolTip=why;

    forecastSwitch.state=wants30;
    state30.stringValue=!wants30?MQText(@"Predictions and Shadow Mode off",@"已关闭任务预测与影子模式"):
      !ready30?MQText(@"Local storage unavailable",@"本机学习文件不可用"):
      !tracking||!history.recording?MQText(@"Needs Task tracking and Local stats",@"请开启任务追踪和运行记录"):
      enabled?MQText(@"Scheduling on · Turn it off for Shadow Mode",@"调度中 · 关闭自动调度可进入影子模式"):
      monitoring?MQText(@"Shadow Mode · Preview only",@"影子模式 · 只预演，不拦截"):MQText(@"Enable Resources for Shadow Mode",@"开启资源监测即可进入影子模式");
    master.state=enabled;monitorSwitch.state=monitoring;taskSwitch.state=tracking;
    for(int i=0;i<3;i++)modeLabels[i].textColor=(i==0?monitoring:i==1?tracking:enabled)?Ink:Muted;
    [limit setSelectedSegment:mode14];
    if ([pop isShown] || beat<=1) [login setState:[[SMAppService mainAppService]status]==1];
    BOOL warn=p>=2||now<hold||cap.blocked||policy40.hold,manual=mode14!=0;
    BOOL setup=pending&&!active;
    NSArray *suspects=report[@"suspects"];
    NSDictionary *top=report[@"cpu"],*mem=report[@"mem"];
    NSString *headline=active?(tracking?MQText(@"Tracking tasks",@"正在追踪任务"):monitoring?MQText(@"Monitoring only",@"仅监测"):MQText(@"All paused",@"均已暂停")):MQText(@"MacQueue 4.1",@"MacQueue 4.1");
    int oldest=0;
    for(int i=1;i<3;i++)if(age[i]>age[oldest])oldest=i;
    if(enabled && count)headline=FORMAT(MQText(@"%d queued  ·  %@",@"%d 项排队  ·  %@"),count,nameOf(oldest));
    else if(enabled && run)headline=FORMAT(MQText(@"%d heavy task%@ running",@"%d 项重任务执行中%@"),run,(!chineseUI&&run!=1)?@"s":@"");
    else if(enabled)headline=MQText(@"Queue clear",@"队列已清空");
    BOOL shadow30=active&&!enabled&&[self using30];
    NSDictionary *snapshot=report[@"evidence20"];
    if(shadow30)headline=MQText(@"Shadow Mode",@"影子模式");
    pressure.stringValue=headline;
    pressure.toolTip=MQText(@"Planning estimate using a quarter CPU core and 384 MiB per light agent. Heavy tasks have separate limits.",@"每个轻量 Agent 暂按四分之一核心和 384 MiB 估算。重任务另有限制。");
    int available=!enabled||warn||count?0:MAX(0,slots-run);
    subtitle.stringValue=(active?MQText(@"Scheduling off · No queue",@"调度已关 · 任务直接运行"):MQText(@"Local scheduling for coding agents",@"编程 Agent 本地调度"));
    subtitle.toolTip=MQText(@"Heavy task slots only. Auto checks each pair’s cost before admission.",@"重任务名额上限，智能模式还会核对组合成本。");
    if(enabled&&count)subtitle.stringValue=FORMAT(MQText(@"Longest %@  ·  %d running",@"最长等待 %@  ·  执行 %d 项"),duration(age[oldest]),run);
    else if(enabled)subtitle.stringValue=FORMAT(MQText(@"%d free slot%@  ·  ~%d light agents",@"空闲名额 %d%@  ·  约可再开 %d 个轻量 Agent"),available,(!chineseUI&&available!=1)?@"s":@"",cap.room);
    if(shadow30)subtitle.stringValue=MQText(@"Preview only · All tasks pass through",@"仅预演排队 · 所有任务直接运行");
    NSColor *tone=!enabled?Muted:p==4?Red:warn||!cap.room?Orange:actionColor();
    glow->color=tone;noteBox->color=tone;[glow setNeedsDisplay:YES];[noteBox setNeedsDisplay:YES];
    pulse.image=[NSImage imageWithSystemSymbolName:!enabled?@"waveform.path.ecg":warn?@"pause.circle":@"checkmark.circle" accessibilityDescription:headline];pulse.contentTintColor=tone;
    long long ram=ram14(),free=MIN(ram,model.headroom),compressed=MIN(ram-free,cap.compressed),used=ram-free-compressed;
    chart->used=(double)used/ram;chart->compressed=(double)compressed/ram;[chart setNeedsDisplay:YES];
    labels[0].stringValue=FORMAT(MQText(@"Used %.1f GB",@"已用 %.1f GB"),used/1024.);
    labels[1].stringValue=FORMAT(MQText(@"Compressed %.1f GB",@"压缩 %.1f GB"),compressed/1024.);
    labels[2].stringValue=FORMAT(MQText(@"Free ~%.1f GB",@"可用 %.1f GB"),free/1024.);
    cpuLine.stringValue=cap.cpu<0?@"CPU —":FORMAT(@"CPU %d%%",cap.cpu);
    loadLine.stringValue=cap.load<0?@"—":FORMAT(MQText(@"Load %.1f / %d cores",@"负载 %.1f / %d 核"),cap.load,cap.cores);
    swap.stringValue=model.swap<0?@"Swap —":FORMAT(MQText(@"Swap %.1f GB",@"交换 %.1f GB"),model.swap/1024.);
    NSString *reason=MQText(@"CPU and memory look good",@"CPU 和内存状态良好");
    if(!cap.room)reason=MQText(@"Limited room for another agent",@"新增 Agent 的余量有限");
    if(cap.single&&enabled)reason=MQText(@"CPU guard · One heavy task at a time",@"CPU 保护 · 重任务暂时串行");
    if(count&&run<slots)reason=MQText(@"Releasing work in order",@"正在按顺序放行");
    if(count&&run>=slots)reason=MQText(@"Waiting for a heavy task to finish",@"等待运行中的重任务结束");
    if(count&&need30)reason=MQText(@"Waiting for memory headroom",@"等待可用内存达到预测预算");
    if(now<hold)reason=FORMAT(MQText(@"Memory settling · %ld s to go",@"内存恢复观察 · 还需 %ld 秒"),(long)(hold-now));
    if(cap.blocked)reason=cap.seconds?FORMAT(MQText(@"CPU settling · %d s to go",@"CPU 恢复观察 · 还需 %d 秒"),cap.seconds):MQText(@"CPU busy · Heavy tasks wait",@"CPU 繁忙 · 重任务等待");
    if(p>=2)reason=cap.blocked?MQText(@"CPU and memory are busy",@"CPU 和内存均紧张"):MQText(@"Memory pressure · Heavy tasks wait",@"内存紧张 · 重任务等待");
    if(!p||cap.cpu<0)reason=MQText(@"Waiting for a fresh reading",@"正在获取系统读数");
    if(!enabled&&p==1&&cap.cpu>=75)reason=MQText(@"CPU usage is elevated",@"CPU 使用率偏高");
    if(!enabled&&(p>=2||cap.blocked))reason=MQText(@"High resource use · Monitoring only",@"资源占用高 · 仅监测");
    if(enabled&&!run&&(p>=2||cap.blocked))reason=MQText(@"High load · No tracked build",@"资源紧张 · 当前无受管构建");
    if(!healthy)reason=MQText(@"Check local file permissions",@"请检查本地文件权限");
    noteTitle.stringValue=reason;
    BOOL showCPU=cap.blocked||(p<2&&cap.single);
    noteInfo.stringValue=report?(showCPU&&number(top[@"value"])>=.1?
        FORMAT(MQText(@"Top CPU · %@  %.1f%% of Mac",@"CPU 最高 · %@  占整机 %.1f%%"),shortName15(top[@"name"]),number(top[@"value"])):
        FORMAT(MQText(@"Top memory · %@  %@",@"内存最高 · %@  %@"),shortName15(mem[@"name"]),memText(val(mem,@"value")))):
        MQText(@"Reading local process groups…",@"正在读取本机进程组…");
    for(int i=0;i<3;i++){
        BOOL linked=integer(installed[key(i)])==1;
        long long stage=val(report[@"evidence20"],key(i));BOOL paired=tracking&&linked&&(stage==5||stage==6);
        NSColor *color=n[i]?Orange:paired?actionColor():Muted;
        NSString *label=[(paired?@"●  ":linked?@"◐  ":@"○  ") stringByAppendingString:nameOf(i)];
        apps15[i].attributedTitle=[[NSAttributedString alloc]initWithString:label attributes:@{NSFontAttributeName:apps15[i].font,NSForegroundColorAttributeName:color}];
        apps15[i].toolTip=details[i].stringValue;
    }
    if(!setup){
        activate.title=FORMAT(MQText(@"Tasks & resources  ·  %lu flagged",@"任务与资源  ·  %lu 项待检查"),(unsigned long)suspects.count);
        if(growth18)activate.title=FORMAT(MQText(@"Memory growth  ·  %lld to review",@"内存持续增长  ·  %lld 项待查看"),val(report,@"growing18"));
        else if(large19)activate.title=FORMAT(MQText(@"High memory  ·  %lld to review",@"持续高占用  ·  %lld 项待查看"),val(report,@"large19"));
        else if(!suspects.count&&val(report,@"idle18"))activate.title=FORMAT(MQText(@"Resources  ·  %lld low activity",@"资源分析  ·  %lld 项低活动"),val(report,@"idle18"));
        activate.contentTintColor=(growth18||large19)?Orange:actionColor();activate.image=[NSImage imageWithSystemSymbolName:@"magnifyingglass" accessibilityDescription:nil];activate.imagePosition=NSImageLeading;
        activate.toolTip=MQText(@"View groups and review detached tools. Each exit needs confirmation.",@"查看资源分组，逐项确认残留工具退出。");
    }else{activate.image=nil;activate.toolTip=disclosure.stringValue;}
    if(growth18){
        NSDictionary *w=report[@"worst18"];
        noteInfo.stringValue=FORMAT(@"%@  +%@ / 10 min",roleTitle18((int)val(w,@"role18")),memText(val(w,@"delta18")));
        noteInfo.toolTip=noteInfo.stringValue;
    }else if(large19){
        NSDictionary *w=report[@"biggest19"];
        noteInfo.stringValue=FORMAT(@"%@  ·  %@  ·  %@",roleTitle18((int)val(w,@"role18")),memText(val(w,@"mem")),duration(val(w,@"largeAge19")));
        noteInfo.toolTip=noteInfo.stringValue;
    }else noteInfo.toolTip=nil;
    if(!monitoring){
        chart->used=chart->compressed=0;[chart setNeedsDisplay:YES];
        for(int i=0;i<3;i++)labels[i].stringValue=@"";
        labels[0].stringValue=MQText(@"RAM —",@"内存 —");labels[1].stringValue=MQText(@"Compressed —",@"压缩 —");labels[2].stringValue=MQText(@"Free —",@"可用 —");
        cpuLine.stringValue=@"CPU —";loadLine.stringValue=MQText(@"Load —",@"负载 —");swap.stringValue=@"Swap —";
        noteTitle.stringValue=MQText(@"Resource monitor off",@"资源监测已关");
        noteInfo.stringValue=tracking?MQText(@"See task memory under Tasks",@"任务页仍显示任务内存"):enabled?MQText(@"Pressure checks for scheduling only",@"调度仍会检查系统压力"):MQText(@"No process sampling",@"已停止进程采样");
    }
    if(!active)counts.stringValue=found.count?disclosure.stringValue:MQText(@"Use Settings to connect a command-line client.",@"可在设置中接入命令行客户端。");
    else if(integer(installed[@"codex"])&&!integer(seen[@"codex"]))counts.stringValue=disclosure.stringValue;
    if(enabled&&count){
        counts.stringValue=age[oldest]>=480?MQText(@"Long wait · Auto-resume is on",@"已等超过 8 分钟 · 将自动恢复"):MQText(@"Waiting in order · Auto-resume is on",@"按顺序等待 · 将自动恢复");
        counts.toolTip=MQText(@"Keep your client and MacQueue open. Cancelling a call removes it from the queue.",@"请保持客户端和 MacQueue 运行。取消的调用不会重新执行。");
    }else if(!pending&&active&&integer(q[@"longResumed"])>0){
        counts.stringValue=FORMAT(MQText(@"%d resumed after 8 min or more",@"已有 %d 项等待至少 8 分钟后自动放行"),integer(q[@"longResumed"]));
    }else if(oldCodex&&!pending)counts.stringValue=MQText(@"Codex · 8 min limit · Extend in Settings",@"Codex 仍限 8 分钟 · 可在设置中延长");
    if(integer(legacy16[@"google"])||integer(legacy16[@"claude"]))counts.stringValue=MQText(@"Check old hook limits in Settings",@"旧版钩子未能升级 · 请查看设置");
    if(!setup&&!growth18&&!large19&&(!monitoring||(!suspects.count&&!val(report,@"idle18")))){
        activate.title=MQText(@"Tasks & resources",@"任务与资源");
    }
    if(!enabled&&active){
        counts.stringValue=tracking?MQText(@"Run a local tool in a new chat to check pairing",@"在新会话运行本机工具即可验证配对"):MQText(@"Scheduling and task tracking are off",@"自动调度和任务追踪已关");
        counts.toolTip=taskSwitch.toolTip;
    }
    if(!setup&&tracking&&!enabled){
        if(pairedCount)counts.stringValue=MQText(@"Open Tasks to see each agent’s memory use",@"打开任务页查看各助手的内存占用");
        NSDictionary *largest=nil;
        for(NSDictionary *a in report[@"tasks20"])if(a[@"agent"]&&val(a,@"n")&&(!largest||val(a,@"mem")>val(largest,@"mem")))largest=a;
        if(largest){
            counts.stringValue=FORMAT(@"%@ · A%@ / T%@ · %@ · %@",app18((int)val(largest,@"app")),largest[@"agent"],largest[@"id"],kind20(val(largest,@"kind")),memText(val(largest,@"mem")));
            counts.toolTip=MQText(@"Largest inferred task right now. Open Tasks to inspect.",@"当前推断占用最高的任务。打开任务页查看。");
        }
    }
    if(cap.single&&enabled)learningLine.stringValue=FORMAT(MQText(@"Limit %d · Samples %d · CPU guard",@"上限 %d 项 · %d 个样本 · CPU 保护"),slots,model.total);
    if(active&&[self using30]){
        if(shadow30){
            counts.stringValue=val(snapshot,@"sim30")?FORMAT(MQText(@"Recent calls %lld   ·   Would wait %lld   ·   Predicted %lld",@"近期调用 %lld   ·   建议等待 %lld   ·   预测 %lld"),val(snapshot,@"sim30"),val(snapshot,@"would30"),val(snapshot,@"known30")):MQText(@"Run a command twice to start learning its peak",@"在原应用中重复运行任务，学习内存峰值");
            counts.toolTip=MQText(@"Open Tasks to compare predicted and observed peaks. Each preview uses the real load at arrival.",@"打开任务页核对预测与实测。预演依据每次请求到达时的实际负载。");
            learningLine.stringValue=MQText(@"Shadow Mode · Learning task peaks",@"影子模式 · 正在学习任务峰值");
        }else if(count&&need30&&p==1&&!cap.blocked){
            counts.stringValue=FORMAT(MQText(@"Reserve %lld MiB · Budget %lld MiB",@"预留 %lld MiB · 可用预算 %lld MiB"),need30,model.budget);
        }else if(!count&&!pending&&!oldCodex&&val(snapshot,@"known30")){
            counts.stringValue=FORMAT(MQText(@"Predicted %lld   ·   Measured %lld   ·   See Tasks",@"已预测 %lld   ·   已实测 %lld   ·   查看任务页"),val(snapshot,@"known30"),val(snapshot,@"observed30"));
        }
    }
    if(active&&[self using30]&&!count){
        NSDictionary *z=total31(history.today31[shadow30?@"shadow":@"live"]);
        if(valid31(z)){
            counts.stringValue=FORMAT(MQText(@"Today · Predicted %lld/%lld   ·   Heavy caught %lld/%lld",@"今日预测 %lld/%lld   ·   重任务命中 %lld/%lld"),tested31(z),valid31(z),val(z,@"tp"),heavy31(z));
            if(!heavy31(z))counts.stringValue=FORMAT(MQText(@"Today · Predicted %lld/%lld   ·   No heavy samples",@"今日预测 %lld/%lld   ·   暂无重任务样本"),tested31(z),valid31(z));
            counts.toolTip=line31(z);
        }
    }
    if(monitoring&&!count&&!growth18&&!large19){
        NSDictionary *best=nil;int which=0;
        for(int i=0;i<3;i++){
            NSDictionary *reading31=report[@"baseline31"][clients31()[i]];
            if(val(reading31,@"high")&&val(reading31,@"floor")>val(best,@"floor")){which=i;best=reading31;}
        }
        if(best&&(p>=2||!cap.blocked)){
            noteTitle.stringValue=FORMAT(MQText(@"%@ · High baseline %@",@"%@ · 常驻偏高 %@"),app18(which),unit31(val(best,@"floor")));
            noteInfo.stringValue=FORMAT(@"%@  ·  Python %@",roleLow31(best),unit31(val(best,@"py")));
            noteInfo.toolTip=baseLine31(best);
        }
    }
    if(policy40.adapters.count&&!active){
        pressure.stringValue=enabled?MQText(@"Community queue",@"社区队列"):MQText(@"Adapters ready",@"社区适配器就绪");
        subtitle.stringValue=FORMAT(MQText(@"%lu allowed  ·  %d waiting  ·  %d running",@"允许 %lu 个  ·  等待 %d 项  ·  执行 %d 项"),(unsigned long)policy40.adapters.count,count,run);
    }
    if(enabled&&count&&!n[0]&&!n[1]&&!n[2]){
        pressure.stringValue=FORMAT(MQText(@"%d queued  ·  Community",@"%d 项排队  ·  社区"),count);
        subtitle.stringValue=MQText(@"Waiting for a shared slot",@"等待共享名额");
    }
    if(enabled&&policy40.guardKind){
        if(policy40.hold&&!growth18&&!large19&&p==1&&!cap.blocked){
            noteTitle.stringValue=MQText(@"Protecting foreground work",@"前台工作保护中");
            noteInfo.stringValue=MQText(@"New heavy calls wait. Light work continues.",@"新重任务暂缓，轻任务继续。");
            noteInfo.toolTip=noteInfo.stringValue;
        }
        counts.stringValue=FORMAT(@"%@  ·  %@",guardName40(policy40.guardKind),policy40.hold?MQText(@"Holding new heavy work",@"暂缓新重任务"):MQText(@"Protected · One heavy slot",@"保护中 · 单项重任务"));
    }
    NSString *issue41=[self warning41];
    if(issue41||gap41){
        pairCount21.stringValue=MQText(@"Check ›",@"检查 ›");pairCount21.textColor=Orange;
        entry41.toolTip=issue41?:MQText(@"A sampling gap ended. Check health.",@"检测到采样间断，已恢复。点击查看。");
        if(!count&&!growth18&&!large19&&!policy40.guardKind)
            counts.stringValue=FORMAT(MQText(@"%@  ·  Open Check ↗",@"%@  ·  点击右上角检查 ↗"),issue41?:MQText(@"Sampling resumed",@"采样已恢复"));
    }
    footer.textColor=updates32.available?actionColor():Muted;
    footer.stringValue=updates32.available?FORMAT(MQText(@"↑ Version %@ available  ·  View update",@"↑ 新版本 %@  ·  查看更新"),updates32.latest):FORMAT(@"MQ 4.1 ›  ·  %lld GB  ·  %@  ·  %@",ram/1024,!enabled?MQText(@"Queue off",@"调度关"):manual?MQText(@"Manual",@"手动"):MQText(@"Auto",@"智能"),history.allowCloud||history.allowGit?MQText(@"Sync on",@"同步开启"):MQText(@"Local only",@"仅本机"));
}
- (void)review:(id)sender{
    [pop performClose:nil];
    if(!inspector)inspector=[[Inspector17 alloc]initWithSource:processes recovery:recovery];
    if(!inspector.window.visible){
        if(!monitoring||(tracking&&!enabled&&!val(processes.report,@"growing18")&&!val(processes.report,@"large19")))[inspector focusTasks21];
        else [inspector focusWarning];
    }
    [inspector refresh];[NSApp activateIgnoringOtherApps:YES];[inspector showWindow:self];
    [inspector.window makeKeyAndOrderFront:self];
}
- (void)scanApps {
    NSWorkspace *ws=NSWorkspace.sharedWorkspace;
    NSArray *identifiers=@[@"com.anthropic.claudefordesktop",@"com.openai.codex",@"com.google.antigravity"];
    NSArray *paths=@[@[@"Claude",@"Claude Code"],@[@"Codex",@"ChatGPT"],@[@"Antigravity",@"Antigravity IDE"]];
    NSMutableDictionary *results=[NSMutableDictionary new];
    for(int i=0;i<3;i++){
        NSString *bid=identifiers[i];
        NSMutableArray *urls=[NSMutableArray new];
        for(NSRunningApplication *app in [NSRunningApplication runningApplicationsWithBundleIdentifier:bid])if(app.bundleURL)[urls addObject:app.bundleURL];
        NSURL *registered=[ws URLForApplicationWithBundleIdentifier:bid];if(registered)[urls addObject:registered];
        for(NSString *prefix in @[@"/Applications",join(NSHomeDirectory(),@"Applications")])for(NSString *name in paths[i]){
            [urls addObject:[NSURL fileURLWithPath:join(prefix,[name stringByAppendingString:@".app"])]];
        }
        for(NSURL *url in urls){
            if(!url.isFileURL||[url.path hasPrefix:@"/Volumes/"]||[url.path containsString:@"/.Trash/"])continue;
            NSDictionary *info=[NSDictionary dictionaryWithContentsOfURL:[url URLByAppendingPathComponent:@"Contents/Info.plist"]];
            if(![info[@"CFBundleIdentifier"] isEqual:bid])continue;
            results[key(i)]=@1;break;
        }
    }
    found=[results copy];
}
- (void)activateAll:(id)sender {
    if(busy)return;
    busy=YES;[self scanApps];
    BOOL needs=NO;for(int i=0;i<3;i++)if(integer(found[key(i)])&&integer(installed[key(i)])!=1)needs=YES;
    BOOL linked=NO;for(NSString *k in families())if(val(installed,k)==1)linked=YES;
    if(linked||!needs){busy=NO;[self review:nil];return;}
    NSMutableArray *failed=[NSMutableArray new];
    BOOL needsCodex=NO;
    for(int i=0;i<3;i++){
        if(!integer(found[key(i)])||integer(installed[key(i)])==1)continue;
        if(!config("attach",i))[failed addObject:nameOf(i)];else if(i==1)needsCodex=YES;
    }
    installed=readJSON(@"links.json"); legacy16=readJSON(@"legacy16.json");
    enabled=NO;for(NSString *f in families())if(integer(installed[f])==1)enabled=YES;
    expected41=linked41(installed);[self audit41];
    [NSUserDefaults.standardUserDefaults setInteger:enabled?0:1 forKey:@"MonitorOnly"];
    busy=NO;[self updatePolicy];[self redraw];
    if(failed.count){
        [pop performClose:nil];
        alert(MQText(@"Some apps could not connect",@"部分应用未接入"),FORMAT(MQText(@"Could not safely update %@. Other connections are still available. Check the JSON format, permissions and symbolic links.",@"%@ 的配置无法安全合并。已成功接入的应用可继续使用。请检查文件格式、符号链接和权限。"),[failed componentsJoinedByString:MQText(@", ",@"、")]),MQText(@"OK",@"知道了"),NO);
    }else if(needsCodex){
        disclosure.stringValue=MQText(@"Trust Hooks in Codex settings, then start a new chat.",@"请在 Codex 设置中信任 Hooks，再用新会话验证");
    }
}
- (void)learnDetails:(id)sender {
    [pop performClose:nil];NSAlert *a=[NSAlert new];a.messageText=MQText(@"Learning on this Mac",@"本机学习");a.informativeText=[model.details stringByAppendingString:MQText(@"\n\nTask predictions use the highest of the last 8 eligible peaks in 14 days, after two matching runs. A 15% margin protects headroom. With scheduling off, Shadow Mode previews a decision without holding calls. Reset clears both models.",@"\n\n任务预测取近 14 天最多 8 次有效采样峰值的最大值。两次匹配后启用预测，另留 15% 余量。关闭自动调度即可用影子模式预演，不会拦截任务。重置将清除两种学习记录。")];
    [a addButtonWithTitle:MQText(@"Done",@"完成")];[a addButtonWithTitle:MQText(@"Reset learning",@"重置学习")];
    if([a runModal]==1001 && alert(MQText(@"Clear local estimates?",@"清除本机的学习结果？"),MQText(@"Learning will start again with one heavy task. Reports and app settings will stay in place.",@"将从一项重任务重新学习。历史报告和客户端配置保留。"),MQText(@"Reset",@"重置"),YES)){
        [model reset];ready30=prepare30(YES);[self invalidate21];
    }
}
- (void)updatePolicy {
    if(!monitoring&&!enabled){policy40.hold=NO;policy40.guardKind=0;policy40.reserve=policy40.extra=model.budget=0;slots=1;p=0;hold=0;lastSample=0;cap=(MQCapacity){0};[self publish];return;}
    int next=signalLevel();time_t now=time(NULL);
    if(lastSample && (now-lastSample>5||now<lastSample)){memset(chart->history,0,sizeof(chart->history));hold=now+15;}
    lastSample=now;if(next==1&&p>=2)hold=now+15;
    if(next==1 && !p && beat>0)hold=now+15;
    if(next>=2)hold=0;p=next;
    double sw=swapUsed();
    sample15(&cap,now);model.cpuLimited=cap.single;
    NSDictionary *liveJobs=readJSON(@"jobs.json");
    model.preview40=!enabled&&!mode14&&[self using30];
    [model observe:liveJobs time:now pressure:p free:headroom14() swap:sw<0?-1:llround(sw*1024) ram:ram14() learn:enabled&&mode14==0&&history.recording];
    NSString *bundle=policy40.automatic?NSWorkspace.sharedWorkspace.frontmostApplication.bundleIdentifier:nil;
    [policy40 step:now bundle:bundle ram:ram14() free:model.headroom cpu:cap.cpu learned:model.ceiling==2 autoMode:!mode14];
    if(!mode14&&history.recording)policy40.reserve+=model.buffer40;
    model.budget=MAX(0LL,model.headroom-policy40.reserve);
    slots=mode14?:model.ceiling;
    long long cheapest=LLONG_MAX;
    for(NSNumber *cost in model.costs.allValues)cheapest=MIN(cheapest,cost.longLongValue);
    if(policy40.restrictPair||(!mode14&&cheapest>model.budget/2))slots=1;
    if(cap.single||p!=1||now<hold||number(liveJobs[@"drain16"])>now)slots=1;
    cap.room=policy40.hold?0:room15(cap,model.budget,p,now<hold);
    [self publish];
}
- (void)tick:(id)unused {
    long long now41=time(NULL);
    if(sleeping41){
        // A missed wake must never disable the controller indefinitely.
        if(now41>=lastTick41&&now41-lastTick41<8)return;
        [self wake41:nil];
    }
    BOOL gap=lastTick41&&(now41-lastTick41>10||now41<lastTick41);
    if(gap){
        if(monitoring)gap41=now41;
        scanSince41=now41;[review40 pause];processes.generation21++;processes.report=nil;
        history.resources17=nil;[processes scan];
    }
    lastTick41=now41;
    if(gap||beat%60==0)[self audit41];
    recovery.reviewBlocked21=!enabled||!monitoring||!tracking;
    [recovery tick:monitoring?processes.report:nil enabled:tracking&&val(installed,@"google")==1];
    [self updatePolicy];
    if(inspector.window.visible)[inspector refresh];
    struct stat changes20={};
    BOOL fresh20=tracking&&!stat(file(@"tasks20.json").fileSystemRepresentation,&changes20)&&llabs(time(NULL)-changes20.st_mtime)<15;
    if(beat%4==0||beat==2||fresh20)[processes scan];
    if(beat%2==0){
        memmove(chart->history,chart->history+1,sizeof(int)*59);
        chart->history[59]=p;chart->p=p;[chart setNeedsDisplay:YES];
        NSMutableDictionary *sample=[processes.report mutableCopy];
        if(monitoring&&recovery.health)sample[@"health19"]=recovery.health;
        if(monitoring&&recovery.result)sample[@"restart19"]=recovery.result;
        history.resources17=sample;
        [review40 record:time(NULL) control:published40 jobs:readJSON(@"jobs.json") report:processes.report];
        if(hub40.visible)[self refresh40:nil];
        [history sample:monitoring?p:0 swap:monitoring?swapUsed():-1 slots:slots force:NO mark:NO];
    }
    if(beat%120==119)[self scanApps];
#if !defined(MQ_QA) && !defined(MQ_TEST)
    if(beat%600==0)[updates32 checkIfDue];
#endif
    beat++;[self redraw];
}
- (void)show:(id)sender {
    if([pop isShown]){[pop performClose:nil];return;}
    if(sender){front.hidden=NO;settings.hidden=YES;about32.hidden=YES;}
    [self scanApps];
    [NSApp activateIgnoringOtherApps:YES];
    [login setState:SMAppService.mainAppService.status==1];
    [self redraw];NSStatusBarButton *b=item.button;
    [pop showRelativeToRect:b.bounds ofView:b preferredEdge:NSRectEdgeMinY];
}
- (void)showReportState {
    recordSwitch.state=history.recording;
    markButton.enabled=history.recording;
    markButton.title=time(NULL)-markAt<4?MQText(@"Saved ✓",@"已标记 ✓"):MQText(@"Flag lag",@"标记卡顿");
    NSString *s=history.status;
    if(history.allowGit && (!history.allowCloud||![s hasPrefix:@"已上传"]))s=FORMAT(@"GitHub · %@",statusText(history.gitStatus));
    if(history.localError)s=history.localError;
    s=statusText(s); reportState.stringValue=FORMAT(MQText((history.devices==1 ? @"%@  ·  %ld Mac" : @"%@  ·  %ld Macs"),@"%@  ·  %ld 台设备"),s,(long)history.devices);
    reportState.textColor=history.localError?Red:Muted;
    footer.stringValue=FORMAT(@"%lld GB · %@ · %@",ram14()/1024,mode14?MQText(@"Manual",@"手动上限"):MQText(@"Auto",@"智能并发"),history.allowCloud||history.allowGit?MQText(@"Sync on",@"同步已开启"):MQText(@"Local only",@"仅本机"));
}
- (void)syncOptions:(id)sender {
    if(!existingSync32)return;
    [pop performClose:nil];[NSApp activateIgnoringOtherApps:YES];
    if(!history.recording){alert(MQText(@"Local stats are off",@"运行记录已关闭"),MQText(@"Turn on local stats to use optional report sync.",@"开启运行记录后，可按需启用同步。"),MQText(@"OK",@"知道了"),NO);return;}
    NSAlert *a=[NSAlert new];a.messageText=MQText(@"Report sync",@"报告同步");
    NSString *g=history.allowGit?statusText(history.gitStatus):(syncProfile()?MQText(@"Disconnected",@"未连接"):MQText(@"No profile",@"未导入配置"));
    a.informativeText=FORMAT(MQText(@"iCloud    %@\nGitHub    %@\n\nReports include the Mac family, random ID, resource categories, control states, sampled usage, prediction statistics and baseline alerts. New uploads exclude task rows, learning profiles and app settings. Enabling sync includes pending reports.\n\nIf you turn off iCloud while GitHub is on, reports go directly to GitHub.",@"iCloud    %@\nGitHub    %@\n\n同步机型、随机编号、资源类别、开关状态、采样、预测统计和常驻诊断。新上传的报告排除逐条任务、学习档案和应用配置。开启后会补传以往未确认的日报。\n\n只要启用了 GitHub，关闭 iCloud 会让 GitHub 接管。"),history.allowCloud?statusText(history.status):MQText(@"Off",@"未开启"),g);
    [a addButtonWithTitle:MQText(@"Done",@"完成")];
    [a addButtonWithTitle:history.allowCloud?MQText(@"Disable iCloud",@"关闭 iCloud"):MQText(@"Enable iCloud",@"开启 iCloud")];
    BOOL paired32=hasPair()&&(syncProfile()||legacyRepo());
    if(paired32)[a addButtonWithTitle:MQText(@"GitHub settings",@"GitHub 设置")];
    if(history.allowCloud||history.allowGit)[a addButtonWithTitle:MQText(@"Sync now",@"立即同步")];
    NSInteger choice=[a runModal];
    if(choice==1001){
        [NSUserDefaults.standardUserDefaults setBool:!history.allowCloud forKey:@"Cloud14"];
        [self applyHistory];[self syncOnce:nil];
    }
    if(choice==(paired32?1003:1002))[self syncOnce:nil];
    if(choice==1002&&paired32)[self githubSetup:nil];
}
- (void)applyHistory {
    NSUserDefaults *prefs=NSUserDefaults.standardUserDefaults;
    [history preferences:![prefs boolForKey:@"DisableStats12"] sync:existingSync32&&[prefs boolForKey:@"Cloud14"]];
}

- (void)githubSetup:(id)sender {
    [pop performClose:nil];[NSApp activateIgnoringOtherApps:YES];
    NSString *repo13=syncProfile()[@"repository"]?:legacyRepo();if(!repo13)return;
    if(!syncProfile()){
        NSAlert *a=[NSAlert new];a.messageText=MQText(@"Restoring GitHub backup",@"正在恢复 GitHub 备用同步");
        a.informativeText=MQText(@"Your existing device key is in place. MacQueue will retry automatically when the original repository is reachable.",@"已找到本机密钥，原仓库可用时会自动重试。");
        [a addButtonWithTitle:MQText(@"Done",@"完成")];[a addButtonWithTitle:MQText(@"Disable backup",@"关闭备用同步")];
        if([a runModal]==1001 && setGithub(NO))[self applyHistory];return;
    }
    BOOL was=githubOn();
    NSAlert *a=[NSAlert new];
    a.messageText=was?MQText(@"Manage GitHub backup",@"管理 GitHub 备用同步"):MQText(@"Connect a dedicated private repository",@"连接专用私有仓库");
    a.informativeText=[repo13 stringByAppendingString:MQText(@"\n\nWhen iCloud is unavailable or an upload is pending for over two minutes, MacQueue backs up pending daily reports from the last week. If iCloud is off, it uses GitHub directly. Other devices’ backups can be retrieved even when iCloud is working. Git keeps past versions.\n\nCopy the public key and open GitHub. Give it a device name, paste it, select Allow write access and click Add key. Return here and click Sync now.",@"\n\niCloud 不可用或等待确认超过 2 分钟时，上传近 7 天未确认的统计日报。关闭 iCloud 时直接使用 GitHub。正常时也会拉取其他设备的备用报告。提交记录会保存在 Git 历史中。\n\n连接时会复制本机公钥并打开 GitHub。请填写设备名，粘贴公钥，勾选 Allow write access，然后点 Add key。回到 MQ 点「立即同步」。")];
    [a addButtonWithTitle:was?MQText(@"Copy public key again",@"重新复制公钥"):MQText(@"Copy public key and connect",@"复制公钥并连接")];
    if(was)[a addButtonWithTitle:MQText(@"Disable backup",@"关闭备用同步")];
    [a addButtonWithTitle:MQText(@"Cancel",@"取消")];
    NSInteger selection=[a runModal];
    if(was&&selection==1001){
        if(!setGithub(NO)){alert(MQText(@"Could not disable backup",@"无法关闭"),MQText(@"Check local file permissions.",@"请检查本机文件权限。"),MQText(@"OK",@"确定"),NO);return;}
    }else if(selection==1000){
        if(!gitAvailable()){
            if(alert(MQText(@"Apple Command Line Tools required",@"需要 Apple 命令行工具"),MQText(@"Return here to connect after installation. Your queue and iCloud settings will stay the same.",@"安装后再回到这里连接。此步骤不会改动调度和 iCloud。"),MQText(@"Open installer",@"打开安装程序"),YES)){
                NSTask *task=[NSTask new];task.executableURL=[NSURL fileURLWithPath:@"/usr/bin/xcode-select"];
                task.arguments=@[@"--install"];[task launchAndReturnError:NULL];
            }return;
        }
        NSString *pub=[[MQGit new] prepare];
        if(!pub||!setGithub(YES)){alert(MQText(@"Could not connect",@"无法连接"),MQText(@"Check permissions for the local key folder. Existing keys were kept.",@"请检查本机密钥目录权限。已有密钥未被替换。"),MQText(@"OK",@"确定"),NO);return;}
        [NSPasteboard.generalPasteboard clearContents];
        [NSPasteboard.generalPasteboard setString:pub forType:NSPasteboardTypeString];
        [NSWorkspace.sharedWorkspace openURL:[NSURL URLWithString:FORMAT(@"https://github.com/%@/settings/keys/new",repo13)]];
    }else return;
    [self applyHistory];
    [self syncOnce:nil];
}

- (void)historyMode:(NSSwitch*)sender {
    NSUserDefaults *prefs=NSUserDefaults.standardUserDefaults;
    [prefs setBool:!sender.state forKey:@"DisableStats12"];
    [self applyHistory];[review40 pause];
    [self updatePolicy];[self syncOnce:nil];
}
- (void)syncOnce:(id)sender {
    [history sample:monitoring?p:0 swap:monitoring?swapUsed():-1 slots:slots force:YES mark:NO];[self redraw];
}
- (void)mark:(id)sender {
    if(!history.recording||time(NULL)-markAt<4)return;
    markAt=time(NULL);if(monitoring){[review40 flag];[review40 record:markAt control:published40 jobs:readJSON(@"jobs.json") report:processes.report];}if(enabled&&!mode14){[model caution:markAt];[self updatePolicy];}[history sample:monitoring?p:0 swap:monitoring?swapUsed():-1 slots:slots force:NO mark:YES];[self redraw];
}
- (void)week:(id)sender { [pop performClose:nil];[history present]; }

- (void)invalidate21 {
    scanSince41=time(NULL);[review40 pause];
    processes.generation21++;
    processes.report=nil;history.resources17=nil;
    [self updatePolicy];[processes scan];
    if(inspector.window.visible)[inspector refresh];
    [self redraw];
}
- (void)privacyMode21:(NSSwitch*)sender {
    NSUserDefaults *prefs=NSUserDefaults.standardUserDefaults;
    if(sender==monitorSwitch){
        monitoring=sender.state!=0;[prefs setBool:monitoring forKey:@"Monitor21"];
        recovery.last=nil;recovery.before=nil;
    }else{
        tracking=sender.state!=0;[prefs setBool:tracking forKey:@"Track21"];
        scope20=NSUUID.UUID.UUIDString;recovery.scope=nil;
    }
    recovery.reviewBlocked21=!enabled||!monitoring||!tracking;
    [self invalidate21];
}
- (void)changeMode:(NSSwitch*)sender {
    enabled=[sender state]!=0;[[NSUserDefaults standardUserDefaults]setInteger:enabled?0:1 forKey:@"MonitorOnly"];
    recovery.reviewBlocked21=!enabled||!monitoring||!tracking;
    [self updatePolicy];[self redraw];
}
- (void)changeSlots:(NSSegmentedControl*)sender {
    mode14=(int)[sender selectedSegment];[NSUserDefaults.standardUserDefaults setInteger:mode14 forKey:@"Mode14"];
    [self updatePolicy];[self redraw];
}
- (void)extendCodex:(id)sender {
    if(busy||!integer(legacy16[@"codex"]))return;
    [pop performClose:nil];
    if(!alert(MQText(@"Extend Codex waits to 4 hours?",@"将 Codex 等待上限延长至 4 小时？"),MQText(@"MacQueue will back up hooks.json and change only its own pre-tool timeout. Review the change in Codex Settings → Hooks before starting a new chat. Until reviewed, Codex may skip this hook.",@"备份 hooks.json，仅修改 MacQueue 自己的执行前等待时间。请到 Codex 设置 → Hooks 审核变更后再开新会话。审核前 Codex 可能会跳过这个钩子。"),MQText(@"Extend",@"延长"),YES))return;
    if(config("extend",1)){
        legacy16=readJSON(@"legacy16.json");
        alert(MQText(@"Review the hook in Codex",@"请在 Codex 审核钩子"),MQText(@"Go to Codex Settings → Hooks, review MacQueue and start a new session.",@"在 Codex 设置 → Hooks 审核 MacQueue，再开一个新会话。"),MQText(@"Done",@"知道了"),NO);
    }else alert(MQText(@"Couldn’t extend the wait",@"未能延长等待"),MQText(@"Check your custom hook settings. MacQueue keeps existing custom limits.",@"请检查钩子的自定义配置。MacQueue 会保留已有自定义限制。"),MQText(@"OK",@"确定"),NO);
    [self redraw];
}
- (void)changeLink:(NSSwitch*)sender {
    int i=(int)[sender tag];BOOL enable=[sender state]!=0; busy=YES;
    [pop performClose:nil];
    NSString *title=FORMAT(@"%@%@%@",enable?MQText(@"Connect ",@"接入 "):MQText(@"Disconnect ",@"断开 "),nameOf(i),MQText(@"?",@"？"));
    NSString *body=enable?FORMAT(MQText(@"MacQueue will back up existing settings and add local tool hooks in %@. It classifies commands on this Mac without saving commands, chats or project paths.\n\n%@Start a new session for changes to take effect.",@"将在 %@ 合并本地工具钩子。如果原文件存在，会先备份。MacQueue 只在本机判断工具类型，不保存命令、对话或项目路径。\n\n%@新会话会读取配置。"),configPath(i),i==1?MQText(@"Review MacQueue in Codex Settings → Hooks. ",@"请在 Codex 的设置 → Hooks 中审核 MacQueue。"):@""):FORMAT(MQText(@"Remove only the MacQueue hooks from %@. Other settings and running commands will stay in place.",@"仅从 %@ 移除 MacQueue 的钩子，保留其他配置。已运行的命令不会被中断。"),configPath(i));
    if (alert(title,body,enable?MQText(@"Connect",@"接入"):MQText(@"Disconnect",@"断开"),YES)) {
        if(i==2)recovery.scope=nil;
        BOOL ok=config(enable?"attach":"detach",i);
        if(!ok)alert(MQText(@"Could not update app settings",@"未能更新接入配置"),FORMAT(MQText(@"Check that %@ contains valid JSON and is readable and writable. MacQueue skips symbolic links and files it cannot parse.",@"请检查 %@ 是否为可读写的标准 JSON 文件。为保护已有配置，遇到符号链接或无法解析的文件会停止。"),configPath(i)),MQText(@"OK",@"知道了"),NO);
        installed=readJSON(@"links.json"); legacy16=readJSON(@"legacy16.json"); if(ok){
            BOOL linked=NO;for(NSString *k in families())if(val(installed,k)==1)linked=YES;
            failed41&=~(1<<i);expected41=(expected41&~(1<<i))|linked41(installed);[self audit41];
            enabled=(linked||policy40.adapters.count)&&[NSUserDefaults.standardUserDefaults integerForKey:@"MonitorOnly"]!=1;
            [self invalidate21];
        }
    }
    busy=NO;[self redraw];if(![pop isShown])[self show:nil];
}
- (void)changeLogin:(NSSwitch*)sender {
    SMAppService *service=[SMAppService mainAppService];
    NSError *e=nil;
    BOOL ok=[sender state]?[service registerAndReturnError:&e]:[service unregisterAndReturnError:&e];
    if([service status]==2) [SMAppService openSystemSettingsLoginItems];
    else if(!ok)alert(MQText(@"Could not change login item",@"无法更改登录项"),[e localizedDescription]?:MQText(@"Move MacQueue to your Applications folder and try again.",@"请把 MacQueue 放在应用程序文件夹后再试。"),MQText(@"OK",@"确定"),NO);
    [self redraw];
}
- (void)changeLanguage:(id)sender {
    if(inspector&&!inspector.window.attachedSheet){[inspector close];inspector=nil;}
    [hub40 close];hub40=nil;chosen40=0;
    chineseUI=!chineseUI;
    [NSUserDefaults.standardUserDefaults setBool:chineseUI forKey:@"ChineseUI"];
    int saved[60];memcpy(saved,chart->history,sizeof(saved));
    BOOL detailsOpen=!settings.hidden;[pop close];[self makePanel];front.hidden=detailsOpen;settings.hidden=!detailsOpen;memcpy(chart->history,saved,sizeof(saved));chart->p=p;
    item.button.toolTip=MQText(@"MacQueue · Memory pressure and task scheduling",@"MacQueue · 内存压力和任务调度");
    [self updatePolicy];[self show:nil];
}
- (void)help:(id)sender {
    NSString *path=[[[NSBundle mainBundle]resourcePath]stringByAppendingPathComponent:MQText(@"help.html",@"help-zh.html")];
    [[NSWorkspace sharedWorkspace]openURL:[NSURL fileURLWithPath:path]];
}
- (void)backups:(id)sender {
    NSString *path=file(@"Backups");
    if(access([path fileSystemRepresentation],F_OK))path=base;
    [[NSWorkspace sharedWorkspace]openURL:[NSURL fileURLWithPath:path]];
}
- (void)quit:(id)sender {menuQuit41=YES;[[NSApplication sharedApplication]terminate:nil];}
- (void)applicationWillTerminate:(id)note {if(instance>=0){enabled=NO;tracking=NO;monitoring=NO;recovery.scope=nil;[self publish];[review40 flush];[history flush];
    lifecycle41(menuQuit41?MQMenuQuit41:MQClosed41,time(NULL));}}
- (void)applicationDidFinishLaunching:(id)note {
    NSUserDefaults *prefs=[NSUserDefaults standardUserDefaults];
    previous41=priorRun41(loadJSON(file(@"lifecycle-v41.json")));unread41=previous41==MQStarted41;
    scanSince41=time(NULL);disk41=lifecycle41(MQStarted41,scanSince41);
    expected41=linked41(readJSON(@"links.json"));
    policy40=[MQPolicy40 new];review40=[MQReview40 new];
    NSInteger style=[prefs integerForKey:@"Style40"];
    policy40.style=style>=1&&style<=3?(int)style-1:1;
    policy40.automatic=[prefs boolForKey:@"Protect40"];
    policy40.adapters=adapters40([prefs arrayForKey:@"Adapters40"]);
    existingSync32=existingReports32(prefs);
    updates32=[MQUpdate32 new];
    __weak App *weakSelf=self;
    updates32.changed=^{[weakSelf updateUI32];};
    chineseUI=[prefs boolForKey:@"ChineseUI"];
#ifdef MQ_QA
    chineseUI=getenv("MQ_ZH")!=NULL;
    if(getenv("MQ_LIGHT"))NSApp.appearance=[NSAppearance appearanceNamed:NSAppearanceNameAqua];
#endif
    recovery=[MQRecovery19 new];processes=[MQProcesses new];model=[MQLearning new];history=[MQHistory new];processes.history31=history;[self applyHistory];
    monitoring=![prefs objectForKey:@"Monitor21"]||[prefs boolForKey:@"Monitor21"];
    tracking=[prefs objectForKey:@"Track21"]?[prefs boolForKey:@"Track21"]:history.recording;
    [prefs setBool:tracking forKey:@"Track21"];
    mode14=(int)[prefs integerForKey:@"Mode14"];if(mode14<0||mode14>2)mode14=0;
    wants30=![prefs boolForKey:@"DisablePredict30"];ready30=!wants30||prepare30(NO);
    slots=1;lastWait=-1;

    item=[[NSStatusBar systemStatusBar]statusItemWithLength:NSVariableStatusItemLength];
    NSStatusBarButton *b=[item button];
    b.image=statusGlyph();b.imagePosition=NSImageLeading;b.title=@" MQ";b.font=[NSFont systemFontOfSize:12 weight:NSFontWeightSemibold];[b setAccessibilityLabel:@"MacQueue"];[b setTarget:self];[b setAction:@selector(show:)];
    [b setToolTip:MQText(@"MacQueue · Memory pressure and task scheduling",@"MacQueue · 内存压力和任务调度")];
    [self makePanel];
    if(!config("inspect",0)) {alert(MQText(@"Could not start MacQueue",@"无法初始化 MacQueue"),MQText(@"Check the app resources and permissions for your user directory.",@"请检查应用资源和当前用户目录权限。"),MQText(@"Quit",@"退出"),NO);exit(1);}
    installed=readJSON(@"links.json"); legacy16=readJSON(@"legacy16.json");[self scanApps];
    BOOL linked=NO;for(NSString *k in families())if(integer(installed[k])==1)linked=YES;
    enabled=(linked||policy40.adapters.count)&&[prefs integerForKey:@"MonitorOnly"]!=1;
#ifdef MQ_QA
    if(getenv("MQ_PAIRED"))enabled=NO;
#endif
    expected41|=linked41(installed);
    NSNotificationCenter *workspace=NSWorkspace.sharedWorkspace.notificationCenter;
    [workspace addObserver:self selector:@selector(sleep41:) name:NSWorkspaceWillSleepNotification object:nil];
    [workspace addObserver:self selector:@selector(wake41:) name:NSWorkspaceDidWakeNotification object:nil];
    [self tick:nil];
    NSTimer *timer=[NSTimer scheduledTimerWithTimeInterval:1 target:self selector:@selector(tick:) userInfo:nil repeats:YES];
    [[NSRunLoop currentRunLoop] addTimer:timer forMode:NSRunLoopCommonModes];
#ifdef MQ_QA
    [self show:nil];
    [NSTimer scheduledTimerWithTimeInterval:3 target:self selector:@selector(snapshot:) userInfo:nil repeats:NO];
#else
    if([prefs integerForKey:@"Shown"]==0&&!linked&&!policy40.adapters.count){
        [prefs setInteger:1 forKey:@"Shown"];[self setup41:nil];
    }else if([prefs integerForKey:@"Shown"]==0 || (!linked&&!policy40.adapters.count)) {
        [prefs setInteger:1 forKey:@"Shown"];
        [self show:nil];
    }
#endif
}
#ifdef MQ_QA
- (void)captureIcon {
    NSImage *out=[[NSImage alloc]initWithSize:NSMakeSize(190,32)];
    [out lockFocus];
    for(int d=0;d<2;d++){
        NSAppearance *ap=[NSAppearance appearanceNamed:d?NSAppearanceNameDarkAqua:NSAppearanceNameAqua];
        [ap performAsCurrentDrawingAppearance:^{
            [(d?NSColor.blackColor:NSColor.whiteColor) setFill];NSRectFill(NSMakeRect(d*95,0,95,32));
            NSButton *copy=[NSButton buttonWithTitle:self->item.button.title image:self->item.button.image target:nil action:nil];
            copy.appearance=ap;copy.bordered=NO;copy.imagePosition=NSImageLeading;copy.font=self->item.button.font;
            [copy.cell drawWithFrame:NSMakeRect(95*d,0,95,32) inView:copy];
        }];
    }
    [out unlockFocus];
    NSBitmapImageRep *bits=[NSBitmapImageRep imageRepWithData:out.TIFFRepresentation];
    [[bits representationUsingType:NSBitmapImageFileTypePNG properties:@{}]writeToFile:[S(getenv("MQ_OUT")) stringByAppendingString:@".icon.png"] atomically:YES];
}

- (void)snapshot:(id)sender {
    @try{ [self runQA19:sender]; }@catch(NSException *e){NSLog(@"QA error %@ %@",e.reason,e.callStackSymbols);exit(77);}
}
- (void)runQA19:(id)sender {
    [self redraw];
    NSBitmapImageRep *rep=[v bitmapImageRepForCachingDisplayInRect:[v bounds]];
    [v cacheDisplayInRect:[v bounds] toBitmapImageRep:rep];
    NSData *img=[rep representationUsingType:4 properties:[NSDictionary new]];
    [img writeToFile:S(getenv("MQ_OUT")) atomically:YES];
    [self captureIcon];
    NSLog(@"Language %@, status %@",chineseUI?@"ZH":@"EN",reportState.stringValue);
    if(getenv("MQ_WELCOME41")){
        [self setup41:nil];
        if(!hub40.visible||tabs40.selectedSegment!=4||history.allowCloud||history.allowGit||enabled||found.count!=3)exit(120);
        for(int j=0;j<2;j++){
            [NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:.65]];
            [self refresh41:nil];NSView *c=hub40.contentView;[c layoutSubtreeIfNeeded];[c display];
            NSBitmapImageRep *bits=[c bitmapImageRepForCachingDisplayInRect:c.bounds];
            [c cacheDisplayInRect:c.bounds toBitmapImageRep:bits];
            [[bits representationUsingType:4 properties:@{}]writeToFile:FORMAT(@"%@.setup%d.png",S(getenv("MQ_OUT")),j) atomically:YES];
            if(!j){
                choices41[2].state=0;[self refresh41:nil];
                [action41 performClick:nil];
                if(enabled||linked41(installed)!=3||!val(published40,@"shadow30"))exit(121);
                choices41[2].state=1;[self refresh41:nil];[action41 performClick:nil];
                if(enabled||linked41(installed)!=7)exit(122);
                [self suggest41:nil];
            }
        }
        if(broken41||checking41||!scheduling41.enabled||policy40.style!=recommendation41(ram14()))exit(123);
        [scheduling41 performClick:nil];if(!enabled||!val(published40,@"on"))exit(124);
        [self sleep41:nil];if(!sleeping41||processes.report)exit(125);
        [self wake41:nil];
        if(sleeping41||!wake41||hold<time(NULL)||!checking41)exit(126);
        [NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:1.4]];
        if(broken41||checking41||!freshScan41(processes.report,time(NULL)))exit(127);
        NSLog(@"PASS setup selection, preview first, opt-in scheduling, recommendation, sleep, wake, hook and monitor refresh");
        [NSUserDefaults.standardUserDefaults removeObjectForKey:@"MonitorOnly"];
        [NSUserDefaults.standardUserDefaults removeObjectForKey:@"Style40"];
        [self quit:nil];return;
    }
    if(getenv("MQ_PAIRED")==NULL){
        BOOL originalLang=chineseUI;
        [self changeLanguage:nil];
        if(chineseUI==originalLang||![activate.title isEqual:MQText(@"Enable scheduling",@"一键开启调度")])exit(53);
        [self changeLanguage:nil];
        if(chineseUI!=originalLang||![activate.title isEqual:MQText(@"Enable scheduling",@"一键开启调度")])exit(54);
        NSLog(@"In-app EN / Chinese switch verified");
        if(history.allowCloud||history.allowGit||enabled||found.count!=3)exit(51);
        [activate performClick:nil];[self redraw];
        if(!enabled||!integer(installed[@"codex"])||!integer(installed[@"claude"])||!integer(installed[@"google"]))exit(52);
        NSLog(@"QA detected=%@ links=%@ auto=%d cloud=%d git=%d",found,installed,mode14==0,history.allowCloud,history.allowGit);
        NSBitmapImageRep *after=[v bitmapImageRepForCachingDisplayInRect:v.bounds];
        [v cacheDisplayInRect:v.bounds toBitmapImageRep:after];
        [[after representationUsingType:NSBitmapImageFileTypePNG properties:@{}]writeToFile:[S(getenv("MQ_OUT")) stringByAppendingString:@".after.png"] atomically:YES];
    }

    [self options:nil];
    NSBitmapImageRep *options=[v bitmapImageRepForCachingDisplayInRect:v.bounds];[v cacheDisplayInRect:v.bounds toBitmapImageRep:options];
    [[options representationUsingType:4 properties:@{}]writeToFile:[S(getenv("MQ_OUT")) stringByAppendingString:@".settings.png"] atomically:YES];
    [aboutButton32 performClick:nil];
    if(about32.hidden||!settings.hidden||updates32.task||updates32.automatic)exit(96);
    for(NSString *name in @[@"Privacy",@"License",@"Disclaimer"])if(![NSBundle.mainBundle URLForResource:name withExtension:@"html"])exit(97);
    NSBitmapImageRep *info32=[v bitmapImageRepForCachingDisplayInRect:v.bounds];[v cacheDisplayInRect:v.bounds toBitmapImageRep:info32];
    [[info32 representationUsingType:4 properties:@{}]writeToFile:[S(getenv("MQ_OUT")) stringByAppendingString:@".about.png"] atomically:YES];
    if(existingSync32||history.allowCloud||history.allowGit)exit(98);
    [self back32:nil];NSLog(@"PASS About, offline docs, no update traffic and no sync for a new profile");
    BOOL wasEnabled=enabled;
    if(!tracking||!monitoring)exit(92);
    if(getenv("MQ_PAIRED")&&(enabled||activate.bordered))exit(93);
    for(int k=0;k<8;k++){
        monitorSwitch.state=!!(k&1);[self privacyMode21:monitorSwitch];
        taskSwitch.state=!!(k&2);[self privacyMode21:taskSwitch];
        master.state=!!(k&4);[self changeMode:master];
        NSDictionary *ctl=readJSON(@"control.json");
        if(!!val(ctl,@"shadow30")!=(k==3)||!!val(ctl,@"predict30")!=(k==3||k==6||k==7))exit(95);
        if(monitor21(ctl)!=!!(k&1)||track21(ctl)!=!!(k&2)||val(ctl,@"on")!=!!(k&4))exit(94);
    }
    forecastSwitch.state=0;[self forecastMode30:forecastSwitch];
    if(val(readJSON(@"control.json"),@"predict30"))exit(96);
    forecastSwitch.state=1;[self forecastMode30:forecastSwitch];
    master.state=wasEnabled;[self changeMode:master];
    [NSUserDefaults.standardUserDefaults removeObjectForKey:@"MonitorOnly"];
    // Test harness only. Wait for a fresh post-toggle scan even under build load.
    for(int retry=0;retry<80&&![processes.report[@"items"] count];retry++){
        [processes scan];[NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:.1]];
    }
    if(![processes.report[@"items"] count])exit(97);
    NSLog(@"4.1 all eight control paths OK");
    NSDictionary *real18=processes.report;
    NSMutableDictionary *fake18=[real18 mutableCopy];fake18[@"growing18"]=@1;
    fake18[@"worst18"]=@{@"role18":@1,@"delta18":@832};fake18[@"time"]=@(NSProcessInfo.processInfo.systemUptime);
    processes.report=fake18;[self redraw];
    if(![item.button.title containsString:@"!"]||![noteInfo.stringValue containsString:@"832"])exit(65);
    processes.report=real18;[self redraw];
    if([item.button.title containsString:@"!"])exit(66);
    fake18=[real18 mutableCopy];fake18[@"large19"]=@1;
    fake18[@"biggest19"]=@{@"role18":@3,@"mem":@17500,@"largeAge19":@350};fake18[@"time"]=@(NSProcessInfo.processInfo.systemUptime);
    processes.report=fake18;[self redraw];
    if(![item.button.title containsString:@"!"]||![noteInfo.stringValue containsString:role18(3)])exit(67);
    processes.report=real18;[self redraw];
    if([item.button.title containsString:@"!"])exit(68);
    NSLog(@"Growth, high usage and recovery verified");
    [self review:nil];
    [self open40:nil];
    if(!hub40.visible||!flag40.enabled||(!review40.episodes.count&&!timeline40.hidden))exit(110);
    [flag40 performClick:nil];
    [NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:2.2]];
    [self refresh40:nil];
    if(!review40.episodes.count||timeline40.hidden||!timeline40.rows.count)exit(111);
    if(timeline40.rows.count>=2){
        slider40.doubleValue=1;[self scrub40:slider40];if(timeline40.index!=1)exit(117);
        slider40.doubleValue=0;[self scrub40:slider40];if(timeline40.index!=0)exit(118);
    }
    tabs40.selectedSegment=2;[self refresh40:tabs40];
    [timer40 performClick:nil];if(!val(published40,@"guard40"))exit(112);
    [timer40 performClick:nil];if(val(published40,@"guard40"))exit(113);
    style40.selectedSegment=0;[self apply40:style40];if(policy40.style!=0)exit(114);
    style40.selectedSegment=1;[self apply40:style40];
    tabs40.selectedSegment=3;[self refresh40:tabs40];slug40.stringValue=@"demo-agent";
    [self add40:nil];if(![published40[@"adapters40"] containsObject:@"demo-agent"])exit(115);
    [self remove40:nil];if([published40[@"adapters40"] count])exit(116);
    NSLog(@"PASS review, focus on/off, policy change and adapter allow/remove");
    [hub40 close];
    NSLog(@"Opened resources");[inspector verifyViews];NSLog(@"Checked all views");
    [[NSRunLoop currentRunLoop]runUntilDate:[NSDate dateWithTimeIntervalSinceNow:.7]];
    NSView *iv=inspector.window.contentView;[iv layoutSubtreeIfNeeded];[iv display];
    NSBitmapImageRep *ir=[iv bitmapImageRepForCachingDisplayInRect:iv.bounds];[iv cacheDisplayInRect:iv.bounds toBitmapImageRep:ir];
    [[ir representationUsingType:4 properties:@{}]writeToFile:[S(getenv("MQ_OUT")) stringByAppendingString:@".resources.png"] atomically:YES];
    if([processes.report[@"items"] count]<10)exit(55);
    for (int i=0;i<3;i++) if(!config("detach",i))exit(24);
    [self quit:nil];
}
#endif
@end
int main(void) {
    @autoreleasepool {
        umask(0077);
#ifdef MQ_QA
        if(!getenv("MQ_TEST_HOME")||!getenv("MQ_OUT"))return 2;
        NSString *qaHome=[S(getenv("MQ_TEST_HOME")) stringByResolvingSymlinksInPath];
        if(![qaHome hasPrefix:@"/private/tmp/"]&&![qaHome hasPrefix:@"/tmp/"])return 2;
        setenv("HOME",getenv("MQ_TEST_HOME"),1);
        NSString *home=S(getenv("MQ_TEST_HOME"));
#else
        NSString *home=NSHomeDirectory();
        setenv("HOME",[home fileSystemRepresentation],1);
#endif
        base=[home stringByAppendingPathComponent:@"Library/Application Support/MacQueue"];
        if(![[NSFileManager defaultManager] createDirectoryAtPath:base withIntermediateDirectories:YES attributes:nil error:NULL])return 1;
        struct stat st;
        if(lstat([base fileSystemRepresentation],&st)||!S_ISDIR(st.st_mode)||st.st_uid!=getuid())return 1;
        instance=open([file(@"running.lock")fileSystemRepresentation],O_CREAT|O_RDWR|O_NOFOLLOW|O_CLOEXEC,0600);
        if(instance<0||flock(instance,LOCK_EX|LOCK_NB)!=0)return 0;
        NSApplication *a=[NSApplication sharedApplication];[a setActivationPolicy:1];
        static App *app;app=[App new];[a setDelegate:app];[a run];
    }
    return 0;
}
