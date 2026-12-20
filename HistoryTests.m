// Offline only. All files, including the mock Drive, are inside a new temporary directory.
#define MQ_TEST 1
#define main macQueueAppEntry
#import "MacQueue.m"
#undef main
#include <assert.h>
@interface SlowDrive : MQHistory
@property (atomic) BOOL busy;
@end
@implementation SlowDrive
-(BOOL)uploading:(NSString*)path {return self.busy;}
-(BOOL)delivered:(NSString*)path {return !self.busy && [super delivered:path];}
@end

static void settle(MQHistory *h){
    [h flush];
    for(int i=0;i<160 && h.transferring;i++)[NSThread sleepForTimeInterval:.05];
    [h flush];assert(!h.transferring);
}
int main(void){@autoreleasepool{
    umask(0077);
    char dir[]="/private/tmp/MQTests.XXXXXX";
    assert(mkdtemp(dir));base=S(dir);
    MQHistory *h=[MQHistory new];
    NSString *me=deviceID(),*peer=@"MQ-ABCDEF1234567890";
    NSString *day=recentDays()[0],*yesterday=recentDays()[1],*older=recentDays()[2];
    NSString *out=file(@"Reports"),*local=join(out,me),*week=join(out,@"7-days.json");
    NSString *drive=file(@"MockCloud"),*root=join(drive,@"MacQueue"),*other=join(root,peer),*mine=join(root,me);
    NSString *f=reportPath(local,day),*dest=reportPath(mine,day);
    NSDictionary *jobs=@{@"daily12":@{day:@{@"codex":@{@"light":@3,@"heavy":@1,@"longQueued":@5,@"longResumed":@3,@"expired":@2,@"expiredSensor":@1,@"expiredMemory":@1,@"prompt":@"SECRET"}}},@"run":@{@"SECRET":@{@"app":@"codex",@"until":@(time(NULL)+20)}},@"wait":@{@"SECRET2":@{@"app":@"google",@"seen":@(time(NULL)),@"pid":@123}}};
    assert(saveJSON(jobs,file(@"jobs.json")));
    h.resources17=@{@"time":@(NSProcessInfo.processInfo.systemUptime),@"items":@[@"SECRET"],@"wired":@320,@"groups17":@{@"4":@{@"m":@2400,@"c":@12,@"pid":@333,@"name":@"SECRET"},@"SECRET":@{@"m":@1}}};
    [h preferences:YES sync:YES];[h sample:2 swap:2 slots:1 force:YES mark:YES];settle(h);
    assert([h.status containsString:@"云盘不可用"] && goodFile(f) && !goodFile(dest));
    assert([loadJSON(week)[@"devices"] count]==1);
    NSDictionary *sum=summary(loadJSON(f))[@"totals"];
    NSDictionary *migrated=loadJSON(f);
    assert([migrated[@"version"] isEqual:@"4.0"]);
    NSDictionary *r=summary(migrated)[@"groups17"];
    assert(r.count==1&&val(r[@"4"],@"m")==2400&&!r[@"4"][@"pid"]&&!r[@"4"][@"q"]&&val(sum,@"wiredPeakMiB")==320);
    assert(val(migrated[@"apps"][@"codex"],@"longResumed")==3);
    assert(val(migrated[@"apps"][@"codex"],@"expiredSensor")==1);
    NSString *report16=[NSString stringWithContentsOfFile:join(out,@"7-days.html") encoding:NSUTF8StringEncoding error:nil];
    assert([report16 containsString:@"<b>3</b>"] && ![report16 containsString:@"SECRET"]);
    assert(val(sum,@"marks")==1 && val(sum,@"queuePeak")==1 && val(sum,@"runningPeak")==1 && val(sum,@"swapPeakMiB")==2048);
    puts("Offline save, pressure, queue, slots and manual mark OK");
    assert(safeDir(drive,YES)&&safeDir(root,YES)&&safeDir(other,YES)&&safeDir(mine,YES));
    NSMutableDictionary *old=[loadJSON(f) mutableCopy];old[@"day"]=yesterday;old[@"updated"]=@10;
    assert(saveJSON(old,reportPath(mine,yesterday)));
    assert(saveJSON(@{yesterday:@10},file(@"cloud-receipts.json")));
    old[@"updated"]=@(time(NULL));old[@"extra"]=@"SECRET";
    assert(saveJSON(old,reportPath(local,yesterday)));
    old[@"day"]=older;assert(saveJSON(old,reportPath(local,older)));
    NSDictionary *otherDoc=@{@"version":@"3.1",@"device":peer,
        @"audit31":@{@"shadow":@{@"google":@{@"tp":@4,@"coldHeavy":@1,@"fn":@2,@"name":@"SECRET"},@"googlePy":@{@"tp":@4,@"fn":@2,@"largeMiss":@2,@"largeHit":@3,@"large4Hit":@1,@"path":@"SECRET"}}},@"schema":@1,@"day":day,@"family":@"Mac mini",@"updated":@(time(NULL)),@"ramMiB":@16384,@"apps":@{@"google":@{@"queued":@7,@"prompt":@"SECRET"}},@"bins5m":@{@"09:00":@{@"baseline31":@{@"google":@{@"at":@(time(NULL)),@"floor":@2480,@"low":@2096,@"limit":@2048,@"role":@3,@"sec":@300,@"high":@1,@"quiet":@1,@"pid":@314,@"name":@"SECRET"}},@"warnSec":@30,@"seconds":@40,@"argv":@"SECRET",@"groups17":@{@"4":@{@"q":@2321,@"pid":@111,@"junk":@"SECRET"},@"bad":@{@"m":@1}}}},@"rogue":@"SECRET"};
    assert(saveJSON(otherDoc,reportPath(other,day)));
    NSString *bad=join(root,@"MQ-12345678ABCDEFFF");assert(!symlink(other.fileSystemRepresentation,bad.fileSystemRepresentation));
    assert(!safeDir(bad,NO));
    assert(!symlink(f.fileSystemRepresentation,reportPath(other,yesterday).fileSystemRepresentation));
    assert(!goodFile(reportPath(other,yesterday)));
    [h sample:1 swap:1.5 slots:1 force:YES mark:NO];settle(h);
    NSDictionary *devices=loadJSON(week)[@"devices"];
    assert(h.devices==2 && devices.count==2 && [devices[peer] count]==1);
    assert([devices[peer][0][@"family"] isEqual:@"Mac mini"]);
    NSDictionary *remote31=devices[peer][0];
    assert(valid31(total31(remote31[@"audit31"][@"shadow"]))==7);
    assert(val(remote31[@"audit31"][@"shadow"][@"googlePy"],@"largeMiss")==2);
    assert(val(remote31[@"baseline31"][@"google"],@"floor")==2480);
    assert(![devices[me][0][@"audit31"] count]);
    NSString *remoteHtml=[NSString stringWithContentsOfFile:join(out,@"7-days.html") encoding:NSUTF8StringEncoding error:NULL];
    assert([remoteHtml containsString:@"6/7 (85.7%)"]&&[remoteHtml containsString:@"4/7 (57.1%)"]&&[remoteHtml containsString:@"2.42 GiB"]&&[remoteHtml containsString:@"Antigravity · Python"]);
    puts("PASS simulated 16 GiB Mac mini 3.1 cloud import, no double-counting, separate device totals and HTML");
    assert(val(devices[peer][0][@"groups17"][@"4"],@"q")==2321&&[devices[peer][0][@"groups17"] count]==1);
    assert(val(devices[peer][0][@"totals"],@"warnSec")==30 && val(devices[peer][0][@"apps"][@"google"],@"queued")==7);
    assert(val(devices[me][0][@"apps"][@"codex"],@"light")==3);
    assert(val(loadJSON(reportPath(mine,yesterday)),@"updated")>10 && goodFile(reportPath(mine,older)));
    for(NSString *path in @[week,join(out,@"7-days.html"),dest,reportPath(mine,yesterday),reportPath(mine,older)]){
        NSString *content=[NSString stringWithContentsOfFile:path encoding:NSUTF8StringEncoding error:NULL];
        assert(content.length && ![content containsString:@"SECRET"] && ![content containsString:@"/private/"] && ![content containsString:@"pid"]);
    }
    puts("Retry, previous-day revision, two Macs, symlink rejection and allowlist OK");
    [h sample:1 swap:1 slots:1 force:YES mark:NO];settle(h);
    assert(h.devices==2 && val(loadJSON(week)[@"devices"][me][0][@"totals"],@"lightCalls")==3);
    assert(val(loadJSON(week)[@"devices"][me][0][@"totals"],@"marks")==1);
    NSDictionary *saved=loadJSON(dest);
    [h preferences:YES sync:NO];[h sample:1 swap:3 slots:1 force:YES mark:YES];settle(h);
    assert(h.devices==1 && [saved isEqual:loadJSON(dest)] && val(summary(loadJSON(f))[@"totals"],@"marks")==2);
    NSDictionary *before=loadJSON(f);
    [h preferences:NO sync:YES];[h sample:4 swap:3 slots:1 force:YES mark:YES];settle(h);
    assert(!h.allowCloud && [before isEqual:loadJSON(f)] && [saved isEqual:loadJSON(dest)]);
    h=[MQHistory new];[h preferences:YES sync:YES];[h sample:1 swap:1 slots:1 force:YES mark:NO];settle(h);
    assert([deviceID() isEqual:me] && h.devices==2 && val(summary(loadJSON(dest))[@"totals"],@"marks")==2);
    assert(val(summary(loadJSON(dest))[@"totals"],@"lightCalls")==3);
    puts("Idempotence, pause recording, pause cloud, restart and resume OK");
    SlowDrive *slow=[SlowDrive new];slow.busy=YES;
    [slow preferences:YES sync:YES];
    NSDictionary *staged=loadJSON(dest);
    [slow sample:1 swap:1 slots:1 force:YES mark:YES];settle(slow);
    assert([slow.status containsString:@"等待上传"] && [staged isEqual:loadJSON(dest)]);
    slow.busy=NO;
    for(int i=0;i<180 && ![slow.status hasPrefix:@"已上传"];i++)[NSThread sleepForTimeInterval:.1];
    assert([slow.status hasPrefix:@"已上传"] && [staged isEqual:loadJSON(dest)]);
    [slow sample:1 swap:1 slots:1 force:YES mark:NO];settle(slow);
    assert(val(summary(loadJSON(dest))[@"totals"],@"marks")==3);
    puts("Delayed cloud acknowledgement and next update OK");
    assert(saveJSON(@{@"wait":@{},@"run":@{}},file(@"jobs.json")));
    slow.resources17=@{@"health19":@{@"at":@(time(NULL)),@"ag":@370,@"ls":@170,@"state":@3,@"seen":@3,@"idle":@3,@"pid":@42,@"scope":@"SECRET"},@"restart19":@{@"at":@(time(NULL)),@"before":@18000,@"after":@370,@"ls0":@16000,@"ls1":@170,@"command":@"SECRET"},@"roles18":@{@"1":@{@"m":@830,@"one":@750,@"n":@2,@"d":@320,@"l":@1,@"i":@1,@"im":@80,@"pid":@111,@"name":@"SECRET"},@"45":@{@"m":@1},@"PID":@{@"x":@"SECRET"}},@"growing18":@1,@"idle18":@1,@"time":@(NSProcessInfo.processInfo.systemUptime),@"items":@[@"SECRET"],@"groups17":@{@"4":@{@"m":@1200,@"c":@210,@"busy":@3,@"name":@"SECRET"},@"901":@{@"m":@1}}};
    [slow sample:4 swap:1 slots:1 force:YES mark:NO];settle(slow);
    NSDictionary *cats=summary(normalize(loadJSON(dest),me,day))[@"groups17"];
    assert(cats.count==1&&val(cats[@"4"],@"q")==1200&&val(cats[@"4"],@"u")==210&&val(cats[@"4"],@"ht")==1&&val(cats[@"4"],@"busy")==3);
    assert(val(cats[@"4"],@"m")==2400&&val(cats[@"4"],@"sum")==3600);
    puts("Quiet pressure averages, 5-minute category rollup, paired Drive privacy OK");
    NSDictionary *newday=summary(normalize(loadJSON(dest),me,day));
    assert(val(newday[@"health19"],@"ag")==370&&val(newday[@"restart19"],@"before")==18000);
    assert([newday[@"roles18"] count]==1&&val(newday[@"roles18"][@"1"],@"one")==750);
    assert(val(newday[@"roles18"][@"1"],@"hs")==830&&val(newday[@"last18"],@"l")==1);
    for(NSString *testPath in @[dest,week,join(out,@"7-days.html")]){
        NSString *content=[NSString stringWithContentsOfFile:testPath encoding:NSUTF8StringEncoding error:NULL];
        assert(content.length&&![content containsString:@"SECRET"]&&![content containsString:@"pid"]);
        if([testPath hasSuffix:@"html"])assert([content containsString:@"Antigravity · Renderer"]);
    }
    NSMutableDictionary *old17=[migrated mutableCopy];old17[@"version"]=@"1.7";
    assert([normalize(old17,me,day)[@"version"] isEqual:@"1.7"]);
    old17[@"version"]=@"1.8";assert([normalize(old17,me,day)[@"version"] isEqual:@"1.8"]);
    puts("PASS 1.7 migration, Drive roles, pressure, alert status, HTML and privacy");
    // A 24-hour stress case including every category and warning interval.
    NSMutableDictionary *bins=[NSMutableDictionary new],*full=[NSMutableDictionary new];
    for(int i=0;i<groupNames17().count;i++)full[@(i).stringValue]=@{@"n":@18,@"m":@1100,@"c":@300,@"busy":@1,@"f":@3,@"t":@75,@"sum":@82500,@"q":@1000,@"u":@80,@"hs":@75000,@"ht":@75};
    NSMutableDictionary *roles=[NSMutableDictionary new];
    for(int i=0;i<3*MQRoleCount18;i++)roles[@(i).stringValue]=@{@"n":@16,@"m":@24325,@"r":@3733,@"c":@200,@"t":@75,@"s":@1500000,@"ht":@75,@"hs":@1500000,@"l":@1,@"i":@3,@"im":@4482,@"one":@21545,@"d":@1234,@"e":@1,@"f":@2,@"is":@86400,@"a":@2,@"as":@86400};
    for(int i=0;i<288;i++)bins[@(i).stringValue]=@{@"roles18":roles,@"groups17":full,@"seconds":@300,@"normalSec":@50,@"warnSec":@245,@"samples":@150,@"compressedPeakMiB":@4000,@"wiredPeakMiB":@3000};
    long bytes=[NSJSONSerialization dataWithJSONObject:bins options:0 error:NULL].length;
    assert(bytes+320000<MQ_REPORT_MAX17);
    printf("24 h stress report with all categories %ld bytes\n",bytes);
    [NSFileManager.defaultManager removeItemAtPath:base error:NULL];return 0;
}}
