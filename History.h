// MacQueue 4.1. Local logging and iCloud transfers have separate serial queues.
// Neither is allowed to hold the scheduler's lock or perform I/O on the UI thread.
#import <libproc.h>
// Bound even a full 288-bin day containing all numeric categories and internal roles.
#define MQ_REPORT_MAX17 (5*1024*1024)
#import <sys/proc_info.h>
#include <fcntl.h>


static NSArray *families(void) {return @[@"claude",@"codex",@"google"];}
static NSArray *counters(void){return @[@"services",@"light",@"heavy",@"subagent",@"queued",@"pressureQueued",@"cpuQueued",@"cpuResumed",@"resumed",@"recovered",@"expired",@"longQueued",@"longResumed",@"expiredMemory",@"expiredCPU",@"expiredSlot",@"expiredSensor",@"lostWaiter",@"missingReturn",@"failureSignal",@"returned",@"waitMs",@"waitMaxMs",@"waitOver60",@"runMs",@"bypassed"];}
static NSArray *metrics(void){return @[@"quietHotSec",@"compressedPeakMiB",@"wiredPeakMiB",@"suspectPeak",@"unreadablePeak",@"cpuPeakPct",@"cpuHoldSec",@"seconds",@"normalSec",@"warnSec",@"criticalSec",@"unknownSec",@"samples",@"swapAtStartMiB",@"swapLatestMiB",@"swapPeakMiB",@"queuePeak",@"runningPeak",@"timerLateMaxMs",@"lateTicks",@"marks",@"resumes",@"lightCalls",@"starts",@"timeouts",@"claudeRSSMiB",@"codexRSSMiB",@"googleRSSMiB",@"claudeBusyRSSMiB",@"codexBusyRSSMiB",@"googleBusyRSSMiB"];}
static NSArray *models(void){return @[@"Mac",@"Mac mini",@"MacBook Pro",@"MacBook Air",@"MacBook",@"Mac Studio",@"iMac",@"Mac Pro"];}
static NSString *deviceFamily(void){
    char hw[128]={};size_t n=sizeof hw;
    sysctlbyname("hw.model",hw,&n,NULL,0);
    NSString *m=S(hw);
    if([m hasPrefix:@"MacBookPro"])return @"MacBook Pro";
    if([m hasPrefix:@"MacBookAir"])return @"MacBook Air";
    if([m hasPrefix:@"Macmini"])return @"Mac mini";
    if([m hasPrefix:@"iMac"])return @"iMac";
    if([m hasPrefix:@"MacPro"])return @"Mac Pro";
    if([@[@"Mac14,3",@"Mac14,12",@"Mac16,10",@"Mac16,11"] containsObject:m])return @"Mac mini";
    // Classify a standard device name locally. Never retain it or a serial.
    NSString *hint=[NSProcessInfo processInfo].hostName.lowercaseString;
    for(NSString *family in @[@"Mac mini",@"MacBook Pro",@"MacBook Air",@"Mac Studio",@"iMac",@"Mac Pro"]) {
        NSString *a=[[hint stringByReplacingOccurrencesOfString:@"-" withString:@""] stringByReplacingOccurrencesOfString:@" " withString:@""];
        if([a containsString:[family.lowercaseString stringByReplacingOccurrencesOfString:@" " withString:@""]])return family;
    }
    return @"Mac";
}
static NSString *join(NSString *dir,NSString *tail){return [dir stringByAppendingPathComponent:tail];}
static BOOL safeDir(NSString *dir,BOOL create){
    struct stat st;
    if(lstat(dir.fileSystemRepresentation,&st)!=0){
        if(!create || errno!=ENOENT)return NO;
        if(mkdir(dir.fileSystemRepresentation,0700)!=0 && errno!=EEXIST)return NO;
        if(lstat(dir.fileSystemRepresentation,&st)!=0)return NO;
    }
    return S_ISDIR(st.st_mode)&&st.st_uid==getuid();
}
static BOOL goodFile(NSString *p){
    struct stat st;return lstat(p.fileSystemRepresentation,&st)==0 && S_ISREG(st.st_mode) && st.st_uid==getuid() && st.st_size<MQ_REPORT_MAX17;
}
static NSDictionary *loadJSON(NSString *p){
    if(!goodFile(p))return nil;
    int fd=open(p.fileSystemRepresentation,O_RDONLY|O_CLOEXEC|O_NOFOLLOW);
    if(fd<0)return nil;
    NSFileHandle *h=[[NSFileHandle alloc]initWithFileDescriptor:fd closeOnDealloc:YES];
    NSData *data=[h readDataUpToLength:MQ_REPORT_MAX17 error:NULL];[h closeFile];
    if(!data.length)return nil;
    id d=[NSJSONSerialization JSONObjectWithData:data options:0 error:NULL];
    return [d isKindOfClass:NSDictionary.class]?d:nil;
}
static BOOL saveJSON(NSDictionary *o,NSString *path){
    NSData *d=[NSJSONSerialization dataWithJSONObject:o options:NSJSONWritingSortedKeys error:NULL];
    return d && [d writeToFile:path options:NSDataWritingAtomic error:NULL];
}
static BOOL matches(NSString *s,NSString *pat){
    if(![s isKindOfClass:NSString.class]||s.length>64)return NO;
    NSRange r=[s rangeOfString:pat options:NSRegularExpressionSearch];
    return r.location==0 && r.length==s.length;
}
static BOOL validID(NSString *s){return matches(s,@"^MQ-[A-F0-9]{16}$");}
static BOOL validDate(NSString *s){return matches(s,@"^20[0-9]{2}-[01][0-9]-[0-3][0-9]$");}
static NSString *localDay(NSDate *date) {
    NSDateComponents *v=[[NSCalendar calendarWithIdentifier:NSCalendarIdentifierGregorian] components:NSCalendarUnitYear|NSCalendarUnitMonth|NSCalendarUnitDay fromDate:date];
    return FORMAT(@"%04ld-%02ld-%02ld",(long)v.year,(long)v.month,(long)v.day);
}
static NSArray *recentDays(void){
    NSMutableArray *a=[NSMutableArray array];NSDate *now=[NSDate date];
    for(int i=0;i<7;i++)[a addObject:localDay([[NSCalendar currentCalendar] dateByAddingUnit:NSCalendarUnitDay value:-i toDate:now options:0])];
    return a;
}
static long long val(NSDictionary *o,NSString *k){
    id v=o[k]; if(![v isKindOfClass:NSNumber.class])return 0;
    long long n=[v longLongValue];return n<0||n>1000000000000LL?0:n;
}
static NSMutableDictionary *selectNumbers(NSDictionary *d,NSArray *fields){
    NSMutableDictionary *out=[NSMutableDictionary dictionary];
    for(NSString *k in fields)if(d[k])out[k]=@(val(d,k));
    return out;
}
static void plus(NSMutableDictionary *o,NSString *k,long long d){o[k]=@(val(o,k)+d);}
static void peak(NSMutableDictionary *o,NSString *k,long long d){o[k]=@(MAX(val(o,k),d));}
static NSDictionary *safeApps(NSDictionary *d){
    NSMutableDictionary *apps=[NSMutableDictionary new];
    for(NSString *f in families())apps[f]=selectNumbers(Dict(d[f]),counters());
    return apps;
}
static NSString *duration(long long s);
static NSString *memText(long long m);
#import "Groups17.h"
#import "Roles18.h"
static NSString *whenText(long long t);
#import "Health19.h"
#import "Summary20.h"
#import "Audit31.h"
#import "Baseline31.h"
#import "RoleReport18.h"
static NSDictionary *normalize(NSDictionary *d,NSString *dev,NSString *day){
    // Strict output allowlist, including local snapshots loaded after restarts.
    if(![d isKindOfClass:NSDictionary.class]||val(d,@"schema")!=1||![dev isEqual:d[@"device"]]||![day isEqual:d[@"day"]]||!validID(dev)||!validDate(day))return nil;
    NSString *family=[models() containsObject:d[@"family"]]?d[@"family"]:@"Mac";
    NSMutableDictionary *b=[NSMutableDictionary new];
    NSDictionary *raw=Dict(d[@"bins5m"]);
    if(raw.count>300)return nil;
    for(NSString *k in raw)if(matches(k,@"^[0-2][0-9]:[0-5][0-9]$")){
        NSDictionary *v=Dict(raw[k]),*groups=allowedGroups17(v[@"groups17"]);
        NSMutableDictionary *clean=selectNumbers(v,metrics());
        if(groups.count)clean[@"groups17"]=groups;
        NSDictionary *roles=allow18(v[@"roles18"]),*reading=last18(v[@"last18"]);
        if(roles.count)clean[@"roles18"]=roles;
        if(reading.count)clean[@"last18"]=reading;
        NSDictionary *health=safeHealth19(v[@"health19"]),*restart=safeRestart19(v[@"restart19"]);
        if(health.count)clean[@"health19"]=health;
        if(restart.count)clean[@"restart19"]=restart;
        NSDictionary *u=safe20(v[@"tasks20"]);if(u.count)clean[@"tasks20"]=u;
        NSDictionary *bs=safeBase31(v[@"baseline31"]);if(bs.count)clean[@"baseline31"]=bs;
        b[k]=clean;
    }
    return @{@"schema":@1,@"version":([@[@"1.2",@"1.3",@"1.4",@"1.5",@"1.6",@"1.7",@"1.8",@"1.9",@"2.0",@"2.1",@"3.0",@"3.1",@"3.2",@"4.0",@"4.1"] containsObject:d[@"version"]?:@""]?d[@"version"]:@"unknown"),@"device":dev,@"family":family,@"day":day,
       @"updated":@(val(d,@"updated")),@"ramMiB":@(val(d,@"ramMiB")),@"heavySlots":@(val(d,@"heavySlots")),
       @"audit31":safeAudit31(d[@"audit31"]),@"apps":safeApps(Dict(d[@"apps"])),@"bins5m":b};
}
// Both outbound channels use the same whitelist. Local task aliases stay
// available to the user on the originating Mac, including after an upgrade.
static NSDictionary *outbound31(NSDictionary *input,NSString *dev,NSString *day){
    NSDictionary *clean=normalize(input,dev,day);if(!clean)return nil;
    for(NSMutableDictionary *bucket in [clean[@"bins5m"] allValues]){
        if(!bucket[@"tasks20"])continue;
        NSMutableDictionary *stats=[bucket[@"tasks20"] mutableCopy];
        [stats removeObjectForKey:@"top"];bucket[@"tasks20"]=stats;
    }
    return clean;
}
// Examine only resident sizes and the process hierarchy of this user.
// No argv, window titles, URLs, or project files are queried.
typedef struct {int pid,ppid,kind;uint64_t bytes;} MQProc;
static NSDictionary *rssSample(void){
    int size=proc_listpids(PROC_UID_ONLY,getuid(),NULL,0);
    if(size<=0||size>4000000)return @{};
    size+=4096;
    pid_t *pids=calloc(1,size);
    if(!pids)return @{};
    int n=proc_listpids(PROC_UID_ONLY,getuid(),pids,size)/(int)sizeof(pid_t);
    if(n<=0){free(pids);return @{};}
    MQProc *ps=calloc(n,sizeof(*ps));if(!ps){free(pids);return @{};}
    NSMutableDictionary *index=[NSMutableDictionary dictionaryWithCapacity:n];
    for(int i=0;i<n;i++){
        struct proc_taskallinfo inf={};
        if(pids[i]<=0||proc_pidinfo(pids[i],PROC_PIDTASKALLINFO,0,&inf,sizeof inf)!=(int)sizeof inf)continue;
        if(inf.pbsd.pbi_uid!=getuid())continue;
        const char *name=inf.pbsd.pbi_name[0]?inf.pbsd.pbi_name:inf.pbsd.pbi_comm;
        int kind=0;
        if(!strcasecmp(name,"claude")||!strncasecmp(name,"Claude Helper",13)||!strcasecmp(name,"claude-code"))kind=1;
        if(!strcasecmp(name,"ChatGPT")||!strncasecmp(name,"ChatGPT Helper",14)||!strcasecmp(name,"codex")||!strncasecmp(name,"Codex (",7)||!strncasecmp(name,"Codex Helper",12))kind=2;
        if(!strncasecmp(name,"Antigravity",11)||!strcasecmp(name,"agy")||!strncasecmp(name,"agy-desktop",11))kind=3;
        ps[i]=(MQProc){pids[i],(int)inf.pbsd.pbi_ppid,kind,inf.ptinfo.pti_resident_size};
        index[@(pids[i])]=@(i);
    }
    uint64_t bytes[4]={0};
    for(int i=0;i<n;i++){
        if(!ps[i].pid)continue;
        int cur=i;
        for(int d=0;d<40;d++){
            if(ps[cur].kind){bytes[ps[cur].kind]+=ps[i].bytes;break;}
            NSNumber *j=index[@(ps[cur].ppid)];if(!j)break;cur=j.intValue;
        }
    }
    free(ps);free(pids);
    return @{@"claude":@(bytes[1]>>20),@"codex":@(bytes[2]>>20),@"google":@(bytes[3]>>20)};
}


static NSString *deviceID(void) {
    NSString *f=file(@"device-v12.json");
    NSString *code=loadJSON(f)[@"id"];
    if(validID(code))return code;
    if([[NSFileManager defaultManager] fileExistsAtPath:f])return nil;
    NSString *u=[[[NSUUID UUID].UUIDString stringByReplacingOccurrencesOfString:@"-" withString:@""] substringToIndex:16];
    code=[@"MQ-" stringByAppendingString:u];
    return saveJSON(@{@"id":code},f)?code:nil;
}
static NSString *reportPath(NSString *dir,NSString *day){return join(dir,[day stringByAppendingString:@".json"]);}
static NSString *familyField(NSString *f,NSString *name){return [f stringByAppendingString:name];}
static void fold(NSMutableDictionary *result,NSDictionary *newValues){
    for(NSString *k in newValues){
        if([k isEqual:@"baseline31"]||[k isEqual:@"tasks20"]||[k isEqual:@"groups17"]||[k isEqual:@"roles18"]||[k isEqual:@"last18"]||[k isEqual:@"health19"]||[k isEqual:@"restart19"])continue;
        if([k containsString:@"Max"]||[k containsString:@"Peak"]||[k hasSuffix:@"RSSMiB"])peak(result,k,val(newValues,k));
        else if(![k hasPrefix:@"swapAtStart"]&&![k hasPrefix:@"swapLatest"])plus(result,k,val(newValues,k));
    }
}
static NSDictionary *summary(NSDictionary *doc){
    NSMutableDictionary *out=[doc mutableCopy],*all=[NSMutableDictionary dictionary];
    NSDictionary *bins=doc[@"bins5m"];
    for(NSString *t in bins)fold(all,bins[t]);
    NSMutableDictionary *cats=[NSMutableDictionary new];
    for(NSString *t in bins)rollup17(cats,allowedGroups17(Dict(bins[t])[@"groups17"]),NO,YES);
    if(cats.count)out[@"groups17"]=cats;
    NSMutableDictionary *roles=[NSMutableDictionary new];NSDictionary *latest=nil;
    for(NSString *t in [bins.allKeys sortedArrayUsingSelector:@selector(compare:)]){
        NSDictionary *bin=Dict(bins[t]),*snap=last18(bin[@"last18"]);
        NSDictionary *tasks=safe20(bin[@"tasks20"]);
        if(tasks.count)out[@"tasks20"]=combine20(out[@"tasks20"],tasks);
        if(bin[@"baseline31"])out[@"baseline31"]=combineBase31(out[@"baseline31"],bin[@"baseline31"],YES,0,NO);
        merge18(roles,allow18(bin[@"roles18"]),NO,YES);
        if(val(snap,@"at")>val(latest,@"at"))latest=snap;
        for(NSString *key in @[@"health19",@"restart19"])if(val(Dict(bin[key]),@"at")>val(Dict(out[key]),@"at"))out[key]=bin[key];
    }
    if(roles.count)out[@"roles18"]=roles;
    if(latest)out[@"last18"]=latest;
    [out removeObjectForKey:@"bins5m"];out[@"totals"]=all;
    return out;
}
static NSString *duration(long long s){
    if(s<60)return FORMAT(MQText(@"%lld s",@"%lld 秒"),s);
    if(s<3600)return FORMAT(MQText(@"%lld min %lld s",@"%lld 分 %lld 秒"),s/60,s%60);
    return FORMAT(MQText(@"%lld h %lld min",@"%lld 小时 %lld 分"),s/3600,(s%3600)/60);
}
static NSString *whenText(long long t){
    NSDateFormatter *date=[NSDateFormatter new];date.locale=[NSLocale localeWithLocaleIdentifier:@"en_US_POSIX"];
    date.dateFormat=@"MM-dd HH:mm:ss";return [date stringFromDate:[NSDate dateWithTimeIntervalSince1970:t]];
}
static NSString *memText(long long m){return m>1023?FORMAT(@"%.1f GB",m/1024.0):m?FORMAT(@"%lld MB",m):@"—";}
static void overview(NSDictionary *byDevice,NSString *selfID,NSString *dir){
    // Text that came from a file has already passed normalize(). Never load HTML from iCloud.
    NSMutableString *h=[NSMutableString stringWithString: MQText(@"<!doctype html><html lang='en'><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><meta http-equiv='Content-Security-Policy' content=\"default-src 'none'; style-src 'unsafe-inline'\"><title>MacQueue · Last seven days</title>",@"<!doctype html><html lang='zh-CN'><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><meta http-equiv='Content-Security-Policy' content=\"default-src 'none'; style-src 'unsafe-inline'\"><title>MacQueue · 最近七天</title>")];
    [h appendString:@"<style>*{box-sizing:border-box}body{background:#f1f5f4;color:#152f34;font:15px/1.75 -apple-system,'PingFang SC',sans-serif;margin:0}main{max-width:1010px;margin:32px auto;padding:0 20px}header{color:#087467;font-weight:650}h1,h2,h3,p{margin:0 0 8px}h1{font-size:32px}h2{font-size:22px}h3{font-size:16px;margin-top:24px}section{padding:clamp(17px,4vw,34px);background:white;border:1px solid #dbe6e3;border-radius:18px;margin:18px 0}small,p,footer{color:#536b70;font-size:14px}table{width:100%;border-collapse:collapse;white-space:nowrap;font-variant-numeric:tabular-nums}th,td{text-align:right;border-bottom:1px solid #dfebe7;padding:9px 7px}td:first-child,th:first-child{text-align:left}th{font-size:13px;color:#557171;background:#f4f8f6}.wrap{overflow:auto}.cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(145px,1fr));gap:8px;margin:18px 0}.cards div{padding:12px 16px;background:#eaf6f2;border-radius:10px}b{font-size:21px;color:#096453;display:block}.warn{color:#a35b15}em{display:block;border-radius:5px;background:#ecf3f0;width:90px;height:7px}i{background:#d48d35;height:7px;display:block;border-radius:5px}footer{padding-bottom:18px}</style>"];
    [h appendString:MQText(@"<main><header>MacQueue / 4.1</header><h1>Last seven days</h1>",@"<main><header>MacQueue　/　4.1</header><h1>最近七天的运行记录</h1>")];
    [h appendFormat:MQText(@"<p>Updated %@ · Macs reporting %lu · Dates use each device’s local time.</p>",@"<p>更新于 %@　·　%lu 台设备有记录　·　日期按各机器当地时间归档</p>"),whenText(time(NULL)),(unsigned long)byDevice.count];
    NSArray *devices=[byDevice.allKeys sortedArrayUsingSelector:@selector(compare:)];
    for(NSString *did in devices){
        NSArray *days=byDevice[did];NSDictionary *last=days.firstObject;
        NSMutableDictionary *tot=[NSMutableDictionary new],*app=[NSMutableDictionary new];
        for(NSString *k in families())app[k]=[NSMutableDictionary new];
        long long wait=0,resume=0,expired=0,pressureOK=0;
        for(NSDictionary *day in days){
            fold(tot,day[@"totals"]);
            for(NSString *f in families()){
                NSDictionary *d=day[@"apps"][f];fold(app[f],d);
                wait+=val(d,@"queued");resume+=val(d,@"resumed");expired+=val(d,@"expired");pressureOK+=val(d,@"recovered");
            }
        }
        [h appendFormat:MQText(@"<section><h2>%@ %@ <small> %@ · %@</small></h2><p>Last seen %@ · Observed %@ · Heavy task limit %lld</p>",@"<section><h2>%@　%@ <small> %@ · %@</small></h2><p>最后记录 %@　·　观察 %@　·　重任务上限 %lld 项</p>"),last[@"family"],[did isEqual:selfID]?MQText(@"This Mac",@"本机"):@"", [did substringFromIndex:11],memText(val(last,@"ramMiB")),whenText(val(last,@"updated")),duration(val(tot,@"seconds")),val(last,@"heavySlots")];
        [h appendFormat:MQText(@"<div class='cards'><div>High or critical<b>%@</b></div><div>Peak swap<b>%@</b></div><div>Queued<b>%lld</b></div><div>Resumed<b>%lld</b></div><div>Timed out<b class='warn'>%lld</b></div></div>",@"<div class='cards'><div>警告与危急<b>%@</b></div><div>交换空间峰值<b>%@</b></div><div>入队次数<b>%lld</b></div><div>排队后放行<b>%lld</b></div><div>等待超时<b class='warn'>%lld</b></div></div>"),duration(val(tot,@"warnSec")+val(tot,@"criticalSec")),memText(val(tot,@"swapPeakMiB")),wait,resume,expired];
        [h appendFormat:MQText(@"<p>Released after pressure eased %lld · Peak queue %lld · Slowdowns flagged %lld</p>",@"<p>其中 %lld 项在内存压力或恢复等待期结束后放行。最多同时等待 %lld 项，手动标记卡顿 %lld 次。</p>"),pressureOK,val(tot,@"queuePeak"),val(tot,@"marks")];
        long long cpuWait=0,cpuBack=0;
        for(NSDictionary *r in days)for(NSString *f in families()){
            cpuWait+=val(r[@"apps"][f],@"cpuQueued");cpuBack+=val(r[@"apps"][f],@"cpuResumed");
        }
        if(tot[@"cpuPeakPct"]||cpuWait)[h appendFormat:MQText(@"<p>Peak CPU %lld%% · CPU hold %@ · Queued for CPU %lld · Resumed %lld</p>",@"<p>CPU 峰值 %lld%% · 暂缓放行 %@ · 因 CPU 等待 %lld 项 · 已恢复 %lld 项</p>"),val(tot,@"cpuPeakPct"),duration(val(tot,@"cpuHoldSec")),cpuWait,cpuBack];
        long long lq=0,lr=0,em=0,ec=0,es=0,eu=0,lost=0;
        for(NSDictionary *d in app.allValues){
            lq+=val(d,@"longQueued");lr+=val(d,@"longResumed");em+=val(d,@"expiredMemory");ec+=val(d,@"expiredCPU");es+=val(d,@"expiredSlot");eu+=val(d,@"expiredSensor");lost+=val(d,@"lostWaiter");
        }
        [h appendFormat:MQText(@"<p>Reached 8 min <b>%lld</b> · Resumed after 8 min <b>%lld</b> · Disconnected %lld</p>",@"<p>等待达到 8 分钟 <b>%lld</b> 项 · 长等待后自动放行 <b>%lld</b> 项 · 断开 %lld 项</p>"),lq,lr,lost];
        if(expired)[h appendFormat:MQText(@"<p>At timeout · Memory %lld · CPU %lld · Queue %lld · Stale readings %lld · Unclassified %lld</p>",@"<p>超时当时的限制 · 内存 %lld · CPU %lld · 队列 %lld · 读数失效 %lld · 旧版或未知 %lld</p>"),em,ec,es,eu,MAX(0LL,expired-em-ec-es-eu)];
        [h appendString:MQText(@"<h3>By app</h3><div class='wrap'><table><tr><th>App</th><th>Light</th><th>Heavy</th><th>Subtasks</th><th>Queued</th><th>Resumed</th><th>After 8 min</th><th>Timed out</th><th>Mean wait</th><th>Max wait</th><th>Peak RSS</th></tr>",@"<h3>按应用查看</h3><div class='wrap'><table><tr><th>应用</th><th>直通</th><th>重命令</th><th>子任务</th><th>排队</th><th>恢复</th><th>长等后恢复</th><th>超时</th><th>平均等待</th><th>最长等待</th><th>RSS 峰值</th></tr>")];
        for(int i=0;i<3;i++){
            NSString *f=key(i);NSDictionary *d=app[f];long long n=val(d,@"resumed");
            [h appendFormat:@"<tr><td>%@</td><td>%lld</td><td>%lld</td><td>%lld</td><td>%lld</td><td>%lld</td><td>%lld</td><td>%lld</td><td>%@</td><td>%@</td><td>%@</td></tr>",nameOf(i),val(d,@"light"),val(d,@"heavy"),val(d,@"subagent"),val(d,@"queued"),n,val(d,@"longResumed"),val(d,@"expired"),n?FORMAT(MQText(@"%.1f s",@"%.1f 秒"),val(d,@"waitMs")/1000./n):@"—",n?FORMAT(MQText(@"%.1f s",@"%.1f 秒"),val(d,@"waitMaxMs")/1000.):@"—",memText(val(tot,familyField(f,@"RSSMiB")))];
        }
        [h appendString:@"</table></div>"];
        NSDictionary *week31=sumDays31(days);
        if(week31.count){
            [h appendString:MQText(@"<h3>Last seven days · Completed calls since 3.1</h3>",@"<h3>近七天 · 自 3.1 起观测到的已结束调用</h3>")];
            renderAudit31(h,week31);
            [h appendString:MQText(@"<details><summary>Daily prediction breakdown</summary>",@"<details><summary>逐日预测明细</summary>")];
            for(NSDictionary *one in days)if([one[@"audit31"] count]){[h appendFormat:@"<h3>%@</h3>",one[@"day"]];renderAudit31(h,one[@"audit31"]);}
            [h appendString:@"</details>"];
        }
        renderBase31(h,last[@"baseline31"]);
        render20(h,last);renderHealth19(h,last);renderRoles18(h,last);table17(h,last);
        for(NSDictionary *d in days)if(d!=last&&[Dict(d[@"groups17"]) count]){
            [h appendFormat:@"<details><summary>%@ · %@</summary>",MQText(@"Resource history",@"资源历史"),d[@"day"]];renderBase31(h,d[@"baseline31"]);render20(h,d);renderHealth19(h,d);renderRoles18(h,d);table17(h,d);
            [h appendString:@"</details>"];
        }
        [h appendString:MQText(@"<h3>Daily pressure</h3><div class='wrap'><table><tr><th>Date</th><th>Observed</th><th>Warning</th><th>Critical</th><th>Peak swap</th><th>Flags</th><th>High pressure</th></tr>",@"<h3>每天的压力</h3><div class='wrap'><table><tr><th>日期</th><th>采样时长</th><th>黄色警告</th><th>红色危急</th><th>交换峰值</th><th>标记卡顿</th><th>高压占比</th></tr>")];
        for(NSDictionary *day in days){
            NSDictionary *d=day[@"totals"];
            double pct=MIN(100.,100.*(val(d,@"warnSec")+val(d,@"criticalSec"))/MAX(1LL,val(d,@"seconds")));
            [h appendFormat:@"<tr><td>%@</td><td>%@</td><td>%@</td><td>%@</td><td>%@</td><td>%lld</td><td>%.1f%% <em><i style='width:%.2f%%'></i></em></td></tr>",day[@"day"],duration(val(d,@"seconds")),duration(val(d,@"warnSec")),duration(val(d,@"criticalSec")),memText(val(d,@"swapPeakMiB")),val(d,@"marks"),pct,pct];
        }
        [h appendString:@"</table></div></section>"];
    }
    [h appendString:MQText(@"<footer>Waits include only tasks eventually released. A release does not guarantee a successful command. RSS estimates include identified child processes and can count shared pages twice or miss brief peaks. Long sleep intervals and days without samples are excluded.<br>Only the latest daily snapshot for each Mac is shown. Connect other Macs to the same iCloud Drive or private GitHub repository. Reopen the report after syncing.</footer></main></html>",@"<footer>等待时长只统计排队后获得放行的请求。放行不等于执行成功。RSS 是同一应用及可识别子进程的驻留内存采样总和，共享页可能重复计算，短峰值可能漏采。长时间休眠不计入观察时长。没有数据的日期不会显示。<br>同一设备同一天只保留最新快照。其他 Mac 请开启相同的 iCloud 云盘，或者连接相同的 GitHub 私有仓库。若刚完成同步，请重新打开此报告。</footer></main></html>")];
    [h writeToFile:join(dir,@"7-days.html") atomically:YES encoding:NSUTF8StringEncoding error:NULL];
    saveJSON(@{@"schema":@1,@"updated":@(time(NULL)),@"local":selfID,@"devices":byDevice},join(dir,@"7-days.json"));
}


#import "GitHub.h"
@interface MQHistory : NSObject {
    dispatch_queue_t localQ,cloudQ,gitQ;
    NSString *device,*family,*localDir,*cloud,*dayKey,*outDir;
    NSMutableDictionary *bins,*scores31,*receipts31;
    NSDictionary *hookCounts,*lastTotals,*remoteCache,*backupCache;
    NSTimeInterval pendingAt,gitAt,attemptAt;
    BOOL fallback;
    NSTimeInterval prev,saveAt,cloudAt,rssAt,lastLocalReport;
    int oldPressure,limitNow;
    double lastReading17;
    BOOL dirty,hasSynced;
    NSUInteger cloudRevision; // Only read or changed on cloudQ.
}
@property(atomic,copy) NSDictionary *resources17,*today31;
@property(atomic) BOOL allowCloud,allowGit,gitBusy;
@property(atomic,copy) NSString *gitStatus;
@property(atomic) BOOL recording;
@property(atomic,copy) NSString *status;
@property(atomic,copy) NSString *localError;
@property(atomic) NSInteger devices;
@property(atomic) BOOL transferring;
@property(atomic) NSInteger generation;
-(void)sample:(int)level swap:(double)swap slots:(int)slots force:(BOOL)force mark:(BOOL)mark;
-(void)flush;
-(void)present;
-(void)preferences:(BOOL)rec sync:(BOOL)sync;
@end
@implementation MQHistory
-(instancetype)init {
    if((self=[super init])){
        localQ=dispatch_queue_create("local.macqueue.history",DISPATCH_QUEUE_SERIAL);
        cloudQ=dispatch_queue_create("local.macqueue.sync",DISPATCH_QUEUE_SERIAL);
        gitQ=dispatch_queue_create("local.macqueue.git",DISPATCH_QUEUE_SERIAL);
        device=deviceID();family=deviceFamily();outDir=file(@"Reports");
        localDir=device?join(outDir,device):nil;
        cloud=join(NSHomeDirectory(),@"Library/Mobile Documents/com~apple~CloudDocs");
#if defined(MQ_QA) || defined(MQ_TEST)
        cloud=join(base,@"MockCloud");
#endif
        self.status=@"正在检查 iCloud Drive";self.devices=1;
    }return self;
}
-(void)preferences:(BOOL)rec sync:(BOOL)sync {
    self.recording=rec;
    self.allowCloud=rec&&sync;
    self.allowGit=rec&&githubOn()&&validID(loadJSON(file(@"device-v12.json"))[@"id"]);
    self.gitStatus=self.allowGit?@"正在检查":@"未启用";
    self.generation++;
    self.status=rec?(sync?@"正在检查 iCloud Drive":(self.allowGit?@"iCloud 已关":@"仅本机记录")):@"已暂停采集";
    dispatch_async(localQ,^{
        if(!self.allowCloud){self->remoteCache=nil;self.devices=1;}
        if(!self.allowGit)self->backupCache=nil;
        self->pendingAt=0;self->fallback=!self.allowCloud;self->gitAt=0;
        self->prev=0;self->cloudAt=0;self->hasSynced=NO;
        if(!rec)[self store];
    });
}
-(NSDictionary *)snapshot {
    return @{@"schema":@1,@"version":@"4.1",@"device":device,@"family":family,@"day":dayKey,
        @"ramMiB":@([NSProcessInfo processInfo].physicalMemory>>20),@"updated":@(time(NULL)),@"heavySlots":@(limitNow),
        @"audit31":safeAudit31(scores31),@"apps":hookCounts?:@{},@"bins5m":bins?:@{}};
}
-(BOOL)store {
    if(!localDir||!safeDir(outDir,YES)||!safeDir(localDir,YES)){
        self.localError=@"未能创建本机记录目录";return NO;
    }
    if(!dirty||!dayKey)return YES;
    NSString *dest=reportPath(localDir,dayKey);
    if(!saveJSON([self snapshot],dest)){self.localError=@"本机保存失败，请检查磁盘";return NO;}
    dirty=NO;saveAt=NSDate.date.timeIntervalSince1970;self.localError=nil;return YES;
}
-(void)readDay:(NSString*)day {
    dayKey=day;
    NSDictionary *old=normalize(loadJSON(reportPath(localDir,day)),device,day);
    bins=[old[@"bins5m"] mutableCopy]?:[NSMutableDictionary new];hookCounts=old[@"apps"];lastTotals=hookCounts;
    scores31=[Dict(old[@"audit31"]) mutableCopy];self.today31=[scores31 copy];
    if(!receipts31)receipts31=[NSMutableDictionary new];
    lastLocalReport=0;prev=0;rssAt=0;
}
-(void)aggregate {
    if(!device||!safeDir(outDir,NO))return;
    NSMutableDictionary *result=[mergePeers(self.allowCloud?remoteCache:nil,self.allowGit?backupCache:nil) mutableCopy];
    NSMutableArray *own=[NSMutableArray new];
    for(NSString *key in recentDays()){
        NSDictionary *d=normalize(loadJSON(reportPath(localDir,key)),device,key);
        if(d)[own addObject:summary(d)];
    }
    if(own.count)result[device]=own;
    self.devices=result.count;overview(result,device,outDir);
    lastLocalReport=NSDate.date.timeIntervalSince1970;
}
-(void)present {
    dispatch_async(localQ,^{
        [self store];[self aggregate];
        NSURL *url=[NSURL fileURLWithPath:join(self->outDir,@"7-days.html")];
        if(goodFile(url.path))dispatch_async(dispatch_get_main_queue(),^{[[NSWorkspace sharedWorkspace]openURL:url];});
    });
}
-(void)flush {dispatch_sync(localQ,^{[self store];});}
-(void)sample:(int)level swap:(double)swap slots:(int)slots force:(BOOL)force mark:(BOOL)mark {
    if(!self.recording)return;
    NSDate *now=[NSDate date];NSInteger generation=self.generation;
    dispatch_async(localQ,^{@autoreleasepool{
        if(!self.recording||self.generation!=generation)return;
        if(!self->device){self.localError=@"设备编号不可读";return;}
        NSString *d=localDay(now);
        BOOL change=![self->dayKey isEqual:d];
        if(change){
            if(![self store])return;
            [self readDay:d];
        }
        NSTimeInterval t=now.timeIntervalSince1970;
        NSTimeInterval elapsed=self->prev?t-self->prev:0;
        NSInteger sec=(elapsed>0&&elapsed<12)?MAX(0LL,(long long)t-(long long)self->prev):0;
        NSDateComponents *v=[[NSCalendar currentCalendar] components:NSCalendarUnitHour|NSCalendarUnitMinute fromDate:now];
        NSString *when=FORMAT(@"%02ld:%02ld",(long)v.hour,(long)(v.minute/5)*5);
        NSMutableDictionary *b=[self->bins[when] mutableCopy]?:[NSMutableDictionary new];
        self->bins[when]=b;
        int last=self->oldPressure;
        self->prev=t;self->oldPressure=level;self->limitNow=slots;
        self->dirty=YES;
        NSDictionary *ctl=readJSON(@"control.json");
        BOOL full=monitor21(ctl);
        if(full&&val(ctl,@"joint15")&&fabs(t-val(ctl,@"measured"))<5){
            peak(b,@"cpuPeakPct",MIN(100LL,val(ctl,@"cpuPct")));if(val(ctl,@"cpuHold"))plus(b,@"cpuHoldSec",sec);
        }
        plus(b,@"samples",1);plus(b,@"seconds",sec);
        if(full)plus(b,last==1?@"normalSec":last==2?@"warnSec":last==4?@"criticalSec":@"unknownSec",sec);
        if(elapsed>=3 && elapsed<12){peak(b,@"timerLateMaxMs",llround((elapsed-2)*1000));plus(b,@"lateTicks",1);}
        if(mark)plus(b,@"marks",1);
        if(full&&swap>=0){long long m=llround(swap*1024);if(!b[@"swapAtStartMiB"])b[@"swapAtStartMiB"]=@(m);
            b[@"swapLatestMiB"]=@(m);peak(b,@"swapPeakMiB",m);}
        NSDictionary *q=readJSON(@"jobs.json");
        NSDictionary *daily=Dict(q[@"daily12"]);
        NSDictionary *stats=daily[d];
        if([stats isKindOfClass:NSDictionary.class]){
            self->hookCounts=safeApps(stats);
            NSDictionary *names=@{@"resumed":@"resumes",@"light":@"lightCalls",@"heavy":@"starts",@"expired":@"timeouts"};
            for(NSString *f in families())for(NSString *k in names){
                long long n=val(self->hookCounts[f],k)-val(self->lastTotals[f],k);
                if(n>0)plus(b,names[k],n);
            }
            self->lastTotals=self->hookCounts;
        }
        NSInteger line=0,executing=0;NSMutableSet *busy=[NSMutableSet set];
        for(NSDictionary *row in [Dict(q[@"wait"]) allValues])if(t-number(Dict(row)[@"seen"])<16)line++;
        for(NSDictionary *row in [Dict(q[@"run"]) allValues]){
            if(number(Dict(row)[@"until"])>t){executing++; if(row[@"app"])[busy addObject:row[@"app"]];}
        }
        peak(b,@"queuePeak",line);peak(b,@"runningPeak",executing);
        NSDictionary *rs=self.resources17;
        double at17=number(rs[@"time"]),lag=NSProcessInfo.processInfo.systemUptime-at17;
        if(at17>0&&lag>=0&&lag<10&&at17!=self->lastReading17){
            if(accumulate31(self->scores31,self->receipts31,rs,ctl,t))self.today31=[self->scores31 copy];
            NSDictionary *u=safe20(rs[@"evidence20"]);
            if(u.count&&(!ctl[@"track21"]||(track21(ctl)==!!val(u,@"track21")&&full==!!val(u,@"monitor21"))))
                b[@"tasks20"]=combine20(safe20(b[@"tasks20"]),u);
        }
        if(!full)self->lastReading17=at17;
        if(full&&at17>0&&lag>=0&&lag<10){
            if([rs[@"baseline31"] count]&&fabs(t-number(rs[@"wall"]))<10)
                b[@"baseline31"]=combineBase31(b[@"baseline31"],rs[@"baseline31"],NO,(int)sec,level==2||level==4);
            BOOL hot=!executing && (level==2||level==4||(val(ctl,@"cpuHold")&&fabs(t-val(ctl,@"measured"))<5));
            if(hot)plus(b,@"quietHotSec",sec);
            if(at17!=self->lastReading17){
                self->lastReading17=at17;
                peak(b,@"compressedPeakMiB",val(rs,@"compressed"));peak(b,@"wiredPeakMiB",val(rs,@"wired"));
                peak(b,@"suspectPeak",[rs[@"suspects"] count]);peak(b,@"unreadablePeak",val(rs,@"skipped"));
                NSMutableDictionary *gs=[b[@"groups17"] mutableCopy]?:[NSMutableDictionary new];
                rollup17(gs,allowedGroups17(rs[@"groups17"]),hot,NO);
                if(gs.count)b[@"groups17"]=gs;

                NSDictionary *h19=safeHealth19(rs[@"health19"]),*restart=safeRestart19(rs[@"restart19"]);
                if(h19.count)b[@"health19"]=h19;
                if(restart.count&&fabs(t-val(restart,@"at"))<30)b[@"restart19"]=restart;
                if([rs[@"roles18"] isKindOfClass:NSDictionary.class]){
                    NSMutableDictionary *roles=[b[@"roles18"] mutableCopy]?:[NSMutableDictionary new];
                    merge18(roles,allow18(rs[@"roles18"]),hot,NO);
                    if(roles.count)b[@"roles18"]=roles;
                    b[@"last18"]=@{@"at":@((long long)(t-lag)),@"e":@(val(rs,@"eligible18")),@"i":@(val(rs,@"idle18")),@"l":@(val(rs,@"growing18"))};
                }
            }
        }
        if(full&&(t-self->rssAt>=(executing?2:15)||t<self->rssAt||change||force||mark)){
            self->rssAt=t;
            NSDictionary *rss=rssSample();
            for(NSString *f in families())if(rss[f]){
                peak(b,familyField(f,@"RSSMiB"),val(rss,f));
                if([busy containsObject:f])peak(b,familyField(f,@"BusyRSSMiB"),val(rss,f));
            }
        }
        BOOL overdue=self.allowCloud&&((self->pendingAt>0&&t-self->pendingAt>=120)||(self.transferring&&t-self->attemptAt>=120));
        BOOL switchNow=overdue&&!self->fallback;
        if(overdue)self->fallback=YES;
        BOOL backup=self.allowGit&&!self.gitBusy&&(force||switchNow||!self->gitAt||t<self->gitAt||t-self->gitAt>=300);
        BOOL sync=self.allowCloud&&(force||change||t<self->cloudAt||t-self->cloudAt>=(self->hasSynced?300:60));
        if(sync||backup||change||force||mark||last!=level||t-self->saveAt>=30||t<self->saveAt){
            if(![self store])return;
            if(force||mark||change||t-self->lastLocalReport>=300)[self aggregate];
        }
        if(backup && (!self.allowCloud||switchNow||(!sync&&(!self.transferring||self->fallback)))) [self backup:generation];
        if(sync&&!self.transferring){
            self->hasSynced=self->cloudAt>0;
            self->cloudAt=t;self->attemptAt=t;
            [self transfer:d generation:generation forced:force];
        }
    }});
}


-(BOOL)driveOK {
#if defined(MQ_QA) || defined(MQ_TEST)
    return safeDir(cloud,NO);
#else
    return safeDir(cloud,NO) && [[NSFileManager defaultManager] isUbiquitousItemAtURL:[NSURL fileURLWithPath:cloud]];
#endif
}
-(BOOL)delivered:(NSString*)path {
#if defined(MQ_QA) || defined(MQ_TEST)
    return goodFile(path);
#else
    NSURL *url=[NSURL fileURLWithPath:path];
    NSDictionary *s=[url resourceValuesForKeys:@[NSURLIsUbiquitousItemKey,NSURLUbiquitousItemIsUploadedKey,NSURLUbiquitousItemIsUploadingKey,NSURLUbiquitousItemUploadingErrorKey] error:NULL];
    return [s[NSURLIsUbiquitousItemKey] boolValue] && [s[NSURLUbiquitousItemIsUploadedKey] boolValue] &&
           ![s[NSURLUbiquitousItemIsUploadingKey] boolValue] && !s[NSURLUbiquitousItemUploadingErrorKey];
#endif
}
-(BOOL)uploading:(NSString*)path {
#if defined(MQ_QA) || defined(MQ_TEST)
    return NO;
#else
    NSNumber *value=nil;
    [[NSURL fileURLWithPath:path] getResourceValue:&value forKey:NSURLUbiquitousItemIsUploadingKey error:NULL];
    return value.boolValue;
#endif
}
// macOS may take minutes to acknowledge a tiny file. Check the staged version
// without rewriting it, keeping the UI and scheduler independent from Drive.
-(void)watchUpload:(NSString*)path day:(NSString*)d generation:(NSInteger)gen
          revision:(NSUInteger)rev remaining:(NSUInteger)tries {
    if(!tries)return;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,15*NSEC_PER_SEC),cloudQ,^{@autoreleasepool{
        if(!self.allowCloud||self.generation!=gen||self->cloudRevision!=rev)return;
        if(!goodFile(path)||![self delivered:path]){
            [self watchUpload:path day:d generation:gen revision:rev remaining:tries-1];return;
        }
        NSDictionary *report=normalize(loadJSON(path),self->device,d);
        if(!report||!self.allowCloud||self.generation!=gen)return;
        NSString *receipt=file(@"cloud-receipts.json");
        NSMutableDictionary *sent=[loadJSON(receipt) mutableCopy]?:[NSMutableDictionary new];
        sent[d]=report[@"updated"];saveJSON(sent,receipt);
        NSString *msg=FORMAT(@"已上传 %@",[whenText(val(report,@"updated")) substringFromIndex:6]);
        dispatch_async(self->localQ,^{
            if(self.allowCloud && self.generation==gen && !self.transferring){self.status=msg;self->pendingAt=0;self->fallback=NO;if(!self.gitBusy&&self.allowGit)self.gitStatus=@"待命 · iCloud 已恢复";}
        });
    }});
}
-(BOOL)downloaded:(NSString*)path {
    if(!goodFile(path))return NO;
#if defined(MQ_QA) || defined(MQ_TEST)
    return YES;
#else
    NSURL *url=[NSURL fileURLWithPath:path];id state;
    [url getResourceValue:&state forKey:NSURLUbiquitousItemDownloadingStatusKey error:NULL];
    if([state isEqual:NSURLUbiquitousItemDownloadingStatusNotDownloaded]||[state isEqual:NSURLUbiquitousItemDownloadingStatusDownloaded]){
        [[NSFileManager defaultManager]startDownloadingUbiquitousItemAtURL:url error:NULL];
        if([state isEqual:NSURLUbiquitousItemDownloadingStatusNotDownloaded])return NO;
    }
    return YES;
#endif
}
-(NSDictionary *)pull:(NSString *)root generation:(NSInteger)gen {
    NSMutableDictionary *peers=[NSMutableDictionary new];
    NSFileManager *fm=[NSFileManager defaultManager]; NSArray *dates=recentDays();
    NSUInteger visited=0;
    for(NSString *peer in [fm contentsOfDirectoryAtPath:root error:NULL]){
        if(gen!=self.generation||!self.allowCloud)break;
        if(!validID(peer)||[peer isEqual:device])continue;
        if(++visited>48)break;
        NSString *folder=join(root,peer);if(!safeDir(folder,NO))continue;
        NSMutableArray *days=[NSMutableArray new];
        for(NSString *d in dates)@autoreleasepool{
            NSString *path=reportPath(folder,d);
            if(![self downloaded:path])continue;
            NSDictionary *data=normalize(loadJSON(path),peer,d);
            if(data)[days addObject:summary(data)];
        }
        if(days.count)peers[peer]=days;
    }
    return peers;
}
-(NSString *)push:(NSString *)root day:(NSString *)today generation:(NSInteger)gen {
    NSString *dir=join(root,device);
    if(!safeDir(dir,YES))return @"无法写入设备目录";
    NSString *receipt=file(@"cloud-receipts.json");
    NSMutableDictionary *sent=[loadJSON(receipt) mutableCopy]?:[NSMutableDictionary new];
    NSFileManager *fm=[NSFileManager defaultManager];int failed=0,waiting=0;
    NSArray *files=[[fm contentsOfDirectoryAtPath:localDir error:NULL] sortedArrayUsingSelector:@selector(compare:)];
    NSString *latest=nil,*pending=nil;
    for(NSString *entry in [files reverseObjectEnumerator])@autoreleasepool{
        if(gen!=self.generation||!self.allowCloud)return @"同步暂停";
        NSString *d=[entry stringByDeletingPathExtension];
        if(![entry.pathExtension isEqual:@"json"]||!validDate(d))continue;
        // An earlier upload for yesterday may precede its last local save.
        if(![d isEqual:today]&&[sent[d] isKindOfClass:NSNumber.class]){
            struct stat info;
            if(!lstat(join(localDir,entry).fileSystemRepresentation,&info) &&
               S_ISREG(info.st_mode) && info.st_mtime<=val(sent,d))continue;
        }
        NSDictionary *local=outbound31(loadJSON(join(localDir,entry)),device,d);
        if(!local){failed++;continue;}
        NSString *dst=join(dir,entry);
        if([fm fileExistsAtPath:dst]){
            if(!goodFile(dst)){failed++;continue;}
            if(![self downloaded:dst]){waiting++;continue;}
            NSDictionary *prior=normalize(loadJSON(dst),device,d);
            if(!prior||val(prior,@"updated")>val(local,@"updated")){failed++;continue;}
            if([self uploading:dst]){
                waiting++;if([d isEqual:today])pending=dst;
                continue;
            }
            if([self delivered:dst])sent[d]=prior[@"updated"];
            if([prior isEqual:local]){
                if(val(sent,d)!=val(local,@"updated")){waiting++;if([d isEqual:today])pending=dst;}
                continue;
            }
        }
        if(gen!=self.generation||!self.allowCloud)return @"同步暂停";
        if(!saveJSON(local,dst)){failed++;continue;}
        if([d isEqual:today])latest=dst;
        else if([self delivered:dst])sent[d]=local[@"updated"];
        else waiting++;
    }
    if(latest){
        BOOL ok=NO;
        for(int poll=0;poll<10 && self.allowCloud && gen==self.generation;poll++){
            [NSThread sleepForTimeInterval:1.0];
            if([self delivered:latest]){ok=YES;break;}
        }
        if(ok)sent[today]=@(val(loadJSON(latest),@"updated"));else {waiting++;pending=latest;}
    }
    saveJSON(sent,receipt);
    if(failed)return @"部分未同步 · 将重试";
    if(pending && waiting==1)[self watchUpload:pending day:today generation:gen revision:cloudRevision remaining:20];
    if(waiting)return @"已写入云盘 · 等待上传";
    if(!sent[today])return @"等待本机首份记录";
    return FORMAT(@"已上传 %@",[whenText(val(sent,today)) substringFromIndex:6]);
}
-(MQGit*)gitWorker {return [MQGit new];}
-(void)backup:(NSInteger)gen {
    if(!self.allowGit||self.gitBusy||self.generation!=gen)return;
    BOOL upload=fallback||!self.allowCloud;
    self.gitBusy=YES;gitAt=NSDate.date.timeIntervalSince1970;
    self.gitStatus=upload?@"备用同步中":@"检查其他设备";
    dispatch_async(gitQ,^{@autoreleasepool{
        MQGit *git=[self gitWorker];
        git.active=^BOOL{return self.allowGit && gen==self.generation;};
        [git sync:upload local:self->localDir device:self->device];
        dispatch_async(self->localQ,^{
            self.gitBusy=NO;
            if(!self.allowGit||gen!=self.generation)return;
            self.gitStatus=git.message;
            if(git.peers)self->backupCache=git.peers;
            [self aggregate];
            if(!upload&&self->fallback)[self backup:gen];
        });
    }});
}

-(void)transfer:(NSString*)today generation:(NSInteger)gen forced:(BOOL)forced {
    self.transferring=YES;self.status=@"正在同步";
    dispatch_async(cloudQ,^{ @autoreleasepool{
        self->cloudRevision++;
        NSString *msg=@"云盘不可用 · 已存本机";
        NSDictionary *peers=nil;
        NSTimeInterval pendingStart=0;
        if(self.allowCloud&&self.generation==gen&&[self driveOK]){
            NSString *root=join(self->cloud,@"MacQueue");
            if(safeDir(root,YES)){
                msg=[self push:root day:today generation:gen];
                if([msg containsString:@"等待上传"]){
                    struct stat info;NSString *path=reportPath(join(root,self->device),today);
                    if(!lstat(path.fileSystemRepresentation,&info)&&S_ISREG(info.st_mode))pendingStart=info.st_mtime;
                }
                if(self.allowCloud&&gen==self.generation)peers=[self pull:root generation:gen];
            }else msg=@"云盘目录不可写 · 已存本机";
        }
        NSTimeInterval first=pendingStart;
        dispatch_async(self->localQ,^{
            self.transferring=NO;
            if(!self.allowCloud || self.generation!=gen)return;
            self.status=msg;
            BOOL was=self->fallback;
            double now=NSDate.date.timeIntervalSince1970;
            if([msg hasPrefix:@"已上传"]){self->pendingAt=0;self->fallback=NO;}
            else if([msg containsString:@"等待上传"]){
                if(!self->pendingAt||self->pendingAt>now)self->pendingAt=first>0&&first<=now?first:now;
                self->fallback=was||now-self->pendingAt>=120;
            }else{self->pendingAt=0;self->fallback=YES;}
            if(self.allowGit&&!self.gitBusy && (forced||was!=self->fallback||!self->gitAt||now-self->gitAt>=295)) [self backup:gen];
            if(peers)self->remoteCache=peers;
            [self aggregate];
        });
    }});
}
@end
