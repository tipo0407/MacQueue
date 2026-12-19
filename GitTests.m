#define MQ_TEST 1
#define main macQueueEntry13
#import "MacQueue.m"
#undef main
#include <assert.h>
static BOOL permit=YES;
static BOOL advance=NO;
static NSString *remote=nil;
static NSString *pin=nil;
static BOOL forceMismatch=NO;
@interface FakePrefs : NSObject
@property NSMutableDictionary *fields;
@end
@implementation FakePrefs
-(id)objectForKey:(NSString*)k{return self.fields[k];}
-(BOOL)boolForKey:(NSString*)k{return [self.fields[k] boolValue];}
-(void)setBool:(BOOL)b forKey:(NSString*)k{self.fields[k]=@(b);}
@end
@interface LocalTransport : MQGit
@end
@implementation LocalTransport
-(NSString*)expectedProfileHash{return forceMismatch?@"mismatch":pin;}
-(instancetype)init{if((self=[super init]))self.gitURL=remote;return self;}
-(BOOL)privateGuard {if(!permit)self.message=@"refused";return permit;}
-(NSData*)run:(NSString*)exe args:(NSArray*)args input:(NSData*)payload{
    assert(![exe containsString:@"curl"]);
    assert(![[args componentsJoinedByString:@" "] containsString:@"ssh://"]);
    if(advance && [args containsObject:@"push"]){
        advance=NO;
        NSString *remoteDir=[@"--git-dir=" stringByAppendingString:remote];
        NSString *race=text13([super run:exe args:@[remoteDir,@"commit-tree",@"main^{tree}",@"-p",@"main",@"-m",@"Simulate other writer"] input:nil]);
        assert(race.length==40);
        NSData *moved=[super run:exe args:@[remoteDir,@"update-ref",@"refs/heads/main",race] input:nil];
        assert(moved);
    }
    NSData *data=[super run:exe args:args input:payload];
    if(!data&&![args containsObject:@"rev-parse"])NSLog(@"failed %@",args.firstObject);
    return data;
}
@end
@interface SimHistory : MQHistory
@property BOOL stuck;
@end
@implementation SimHistory
-(MQGit*)gitWorker{return [LocalTransport new];}
-(BOOL)uploading:(NSString*)p {return self.stuck;}
-(BOOL)delivered:(NSString*)p {return !self.stuck && goodFile(p);}
@end
static void finish13(SimHistory *h){
    [h flush];for(int i=0;i<750&&(h.transferring||h.gitBusy);i++)[NSThread sleepForTimeInterval:.04];[h flush];
    if(h.transferring||h.gitBusy)NSLog(@"Timeout %@ %@",h.status,h.gitStatus);
    assert(!h.gitBusy&&!h.transferring);
    NSLog(@"%@ / %@",h.status,h.gitStatus);
}
static NSString *head13(void){return loadJSON(ghFile(@"verified.json"))[@"commit"];}
int main(int argc,const char *argv[]){@autoreleasepool{
    assert(argc==2);remote=S(argv[1]);assert([remote hasPrefix:@"/private/tmp/"]);
    umask(0077);char dir[]="/private/tmp/MQGitTests.XXXXXX";assert(mkdtemp(dir));base=S(dir);
    assert(safeDir(githubDir(),YES));
    assert(!validProfile(@{@"repository":@"../escape"}));
    NSDictionary *profile=@{@"repository":@"example/reports",@"id":@"1234",@"readme":@"2df280345c7524e22c9ad59022a62960b4ffc5b0"};
    FakePrefs *pref=[FakePrefs new];pref.fields=[NSMutableDictionary new];
    assert(!existingReports32((NSUserDefaults*)pref));
    [pref setBool:YES forKey:@"Cloud14"];assert(!existingReports32((NSUserDefaults*)pref));
    pref.fields=[NSMutableDictionary new];
    migrateCloud((NSUserDefaults*)pref);assert(![pref boolForKey:@"Cloud14"]&&!githubOn());
    assert(!chineseUI && [statusText(@"已上传 07:00") isEqual:@"Uploaded 07:00"]);
    chineseUI=YES;assert([statusText(@"已上传 07:00") isEqual:@"已上传 07:00"]);chineseUI=NO;
    assert([[LocalTransport new]prepare]);assert(!githubOn());
    NSData *pub=[NSData dataWithContentsOfFile:ghFile(@"identity.pub")];
    NSString *ident=deviceID();
    assert(saveJSON(@{@"repository":@"example/reports"},ghFile(@"enabled.json")));
    assert(!syncProfile() && githubOn());
    pref.fields=[@{@"DisableSync12":@YES} mutableCopy];migrateCloud((NSUserDefaults*)pref);assert(![pref boolForKey:@"Cloud14"]);
    pref.fields=[NSMutableDictionary new];migrateCloud((NSUserDefaults*)pref);assert([pref boolForKey:@"Cloud14"]);
    pref.fields=[@{@"Cloud14":@NO} mutableCopy];migrateCloud((NSUserDefaults*)pref);assert(![pref boolForKey:@"Cloud14"]);
    pin=digest14([NSJSONSerialization dataWithJSONObject:profile options:(NSJSONWritingSortedKeys|NSJSONWritingWithoutEscapingSlashes) error:NULL]);
    assert(![[MQGit new]expectedProfileHash]);assert(![[MQGit new]recoverLegacy]);
    LocalTransport *bad=[LocalTransport new];
    forceMismatch=YES;assert(![bad sync:NO local:base device:ident]&&!syncProfile());forceMismatch=NO;
    assert(setGithub(NO)&&!githubOn()&&!legacyRepo());
    assert(saveJSON(@{@"repository":@"example/reports"},ghFile(@"enabled.json")));
    LocalTransport *git=[LocalTransport new];
    assert([git sync:NO local:base device:ident]);
    assert([syncProfile() isEqual:profile]&&githubOn()&&[ident isEqual:deviceID()]);
    assert([pub isEqual:[NSData dataWithContentsOfFile:ghFile(@"identity.pub")]]);
    puts("PASS paired 1.3 restore, offline retry guard, mismatched pin, disabled channels, fresh defaults, same device/key and languages");
    NSString *me=deviceID(),*other=@"MQ-B123456789ABCDEF",*day=recentDays()[0];
    assert(existingReports32((NSUserDefaults*)pref));
    NSString *out=file(@"Reports"),*mine=join(out,me),*week=join(out,@"7-days.json");
    NSString *drive=file(@"MockCloud"),*icloud=reportPath(join(join(drive,@"MacQueue"),me),day);
    SimHistory *h=[SimHistory new];[h preferences:YES sync:YES];
    [h sample:2 swap:1 slots:1 force:NO mark:YES];finish13(h);
    NSString *first=head13();assert(first.length==40 && [h.gitStatus containsString:@"已核对"]);
    assert([git sync:YES local:mine device:me]);assert([first isEqual:head13()]);
    puts("iCloud unavailable -> local Git upload, refetch, idempotence OK");
    NSString *theirs=join(out,other);assert(safeDir(theirs,YES));
    NSMutableDictionary *row=[loadJSON(reportPath(mine,day)) mutableCopy];
    row[@"device"]=other;row[@"family"]=@"Mac mini";row[@"prompt"]=@"FORBIDDEN";row[@"apps"]=@{@"codex":@{@"queued":@33,@"path":@"FORBIDDEN"}};
    row[@"audit31"]=@{@"shadow":@{@"googlePy":@{@"tp":@3,@"fn":@1,@"script":@"FORBIDDEN"},@"FORBIDDEN":@{@"tp":@5}}};
    row[@"bins5m"]=@{@"08:00":@{@"tasks20":@{@"at":@1024,@"top":@[@{@"agent":@42,@"id":@10,@"app":@0,@"kind":@1}]},@"baseline31":@{@"google":@{@"at":@1234,@"floor":@4300,@"name":@"FORBIDDEN"}},@"health19":@{@"at":@1234,@"ag":@24000,@"scope":@"FORBIDDEN"},@"restart19":@{@"at":@1234,@"before":@24000,@"after":@780,@"pid":@123,@"cmd":@"FORBIDDEN"},@"roles18":@{@"3":@{@"m":@18120,@"one":@17884,@"l":@1,@"s":@18120,@"t":@1,@"pid":@123,@"prompt":@"FORBIDDEN"},@"FORBIDDEN":@{@"n":@1}},@"last18":@{@"at":@(time(NULL)),@"i":@2,@"l":@1,@"pid":@123,@"name":@"FORBIDDEN"}}};
    assert(saveJSON(row,reportPath(theirs,day)));
    advance=YES;
    assert([git sync:YES local:theirs device:other]);assert(git.peers[me]);assert(git.retried);
    puts("Concurrent writer, non-forced retry OK");
    NSString *second=head13();assert(![second isEqual:first]);
    assert([git sync:NO local:mine device:me]);assert(git.peers[other]&&[git.peers[other] count]==1);
    assert((![[git git:@[@"show",FORMAT(@"FETCH_HEAD:reports/%@/%@.json",other,day)]] containsString:@"FORBIDDEN"]));
    NSDictionary *back=git.peers[other][0];
    assert(val(back[@"audit31"][@"shadow"][@"googlePy"],@"tp")==3&&val(back[@"baseline31"][@"google"],@"floor")==4300&&![back[@"tasks20"][@"top"] count]);
    puts("PASS Git numeric prediction totals, baseline and task list removal");
    assert([back[@"roles18"] count]==1&&val(back[@"roles18"][@"3"],@"one")==17884&&val(back[@"last18"],@"l")==1);
    assert(val(back[@"health19"],@"ag")==24000&&val(back[@"restart19"],@"after")==780&&!back[@"restart19"][@"pid"]);
    assert(!back[@"last18"][@"pid"]&&!back[@"roles18"][@"3"][@"pid"]);
    puts("PASS Git role rollup and allowlist");
    assert(safeDir(drive,YES));[h sample:1 swap:1 slots:1 force:YES mark:YES];finish13(h);
    assert([second isEqual:head13()] && [h.status containsString:@"已上传"] && [h.gitStatus containsString:@"待命"] && h.devices==2);
    assert(val(loadJSON(week)[@"devices"][other][0][@"apps"][@"codex"],@"queued")==33);
    NSString *peer=join(join(drive,@"MacQueue"),other);assert(safeDir(peer,YES));row[@"updated"]=@(time(NULL)+1);row[@"apps"]=@{@"codex":@{@"queued":@34}};assert(saveJSON(row,reportPath(peer,day)));
    [h sample:1 swap:2 slots:1 force:YES mark:NO];finish13(h);
    assert([loadJSON(week)[@"devices"][other] count]==1 && val(loadJSON(week)[@"devices"][other][0][@"apps"][@"codex"],@"queued")==34);
    puts("Two peers, newest snapshot across channels, failback and privacy OK");
    h.stuck=YES;NSDate *old=[NSDate dateWithTimeIntervalSinceNow:-180];
    assert([NSFileManager.defaultManager setAttributes:@{NSFileModificationDate:old} ofItemAtPath:icloud error:NULL]);
    [h sample:1 swap:3 slots:1 force:YES mark:YES];finish13(h);
    assert([h.gitStatus containsString:@"已核对"] && ![second isEqual:head13()]);
    permit=NO;NSString *third=head13();[h preferences:YES sync:NO];[h sample:1 swap:4 slots:1 force:YES mark:YES];finish13(h);
    assert([h.gitStatus isEqual:@"refused"] && [third isEqual:head13()]);
    [h preferences:NO sync:YES];[h sample:1 swap:3 slots:1 force:YES mark:YES];finish13(h);
    assert(!h.allowGit && [third isEqual:head13()]);assert(setGithub(NO));assert(!githubOn());
    puts("120s pending failover, visibility refusal, suspension OK");
    [NSFileManager.defaultManager removeItemAtPath:base error:NULL];return 0;
}}
