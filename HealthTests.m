#define MQ_TEST 1
#define main testApp41
#import "MacQueue.m"
#undef main
#include <assert.h>
static NSDictionary *reading41(long long t){
    return @{@"groups17":@{@"4":@{@"m":@5000}},@"count":@23,@"wall":@(t)};
}
static void testHooks41(NSString *home){
    NSString *source=[NSFileManager.defaultManager.currentDirectoryPath stringByAppendingPathComponent:@"Agent.pl"];
    for(int i=0;i<3;i++){
        NSTask *task=[NSTask new];task.executableURL=[NSURL fileURLWithPath:@"/usr/bin/perl"];
        task.arguments=@[@"-f",source,@"attach",key(i)];task.environment=@{@"HOME":home,@"PATH":@"/usr/bin:/bin"};
        [task launch];[task waitUntilExit];assert(!task.terminationStatus);
    }
    assert(!checkHooks41(7,home,source));
    for(int i=0;i<3;i++){
        NSString *path=join(home,[configPath(i) substringFromIndex:2]);
        NSDictionary *original=loadJSON(path);
        NSString *section=i==2?@"macqueue-local-v1":@"hooks";
        NSMutableDictionary *g=[original[section] mutableCopy];[g removeObjectForKey:@"PostToolUse"];
        assert(saveJSON(@{section:g},path));
        NSData *before=[NSData dataWithContentsOfFile:path];
        assert(checkHooks41(7,home,source)==(1<<i));
        assert([before isEqual:[NSData dataWithContentsOfFile:path]]);
        assert(saveJSON(original,path));
    }
    assert(!validHook41(@{@"hooks":@{@"PreToolUse":@[[NSNull null]]}},1));
    assert(!checkHooks41(7,home,source));
    assert(saveJSON(@{},join(home,@"Library/Application Support/MacQueue/Agent.pl")));
    assert(checkHooks41(7,home,source)==7&&!checkHooks41(0,home,source));
    puts("PASS all 3 hook sets, missing returns, malformed input, read-only checks, helper mismatch and opt-out");
}
int main(void){@autoreleasepool{
    umask(0077);char dir[]="/private/tmp/MQHealth.XXXXXX";assert(mkdtemp(dir));base=S(dir);
    long long start=time(NULL)-12000;
    assert(priorRun41(loadJSON(file(@"lifecycle-v41.json")))==0);
    for(int i=1;i<=3;i++){
        assert(lifecycle41(i,start));NSDictionary *d=loadJSON(file(@"lifecycle-v41.json"));
        assert(priorRun41(d)==i&&d.count==3);
    }
    assert(monitorLost41(YES,start,nil,start+15));
    assert(!monitorLost41(NO,start,nil,start+50));
    assert(!monitorLost41(YES,start,reading41(start+50),start+51));
    NSDictionary *proof=@{@"wall":@(start),@"checked20":@{@"codex":@(start-300)},@"evidence20":@{@"codex":@6}};
    assert(recentPair41(proof,@"codex",start)&&!recentPair41(proof,@"codex",start+100));
    assert(!recentPair41(proof,@"google",start));
    assert(recommendation41(8192)==0&&recommendation41(16384)==0&&recommendation41(32768)==1);
    puts("PASS lifecycle markers, stale samples and callback evidence, low-RAM recommendation");
    MQReview40 *h=[MQReview40 new];
    NSMutableDictionary *c=[@{@"collect":@1,@"monitor21":@1,@"track21":@1,@"on":@1,@"pressure":@2,@"cpuPct":@40}mutableCopy];
    int pattern[]={2,46,2,4,44,4,30,4,4,44,46,30};
    for(int i=0;i<12;i++){
        long long begin=start+i*600;
        for(int dt=0;dt<=pattern[i];dt+=2)
            [h record:begin+dt control:c jobs:@{} report:dt?reading41(begin+dt):nil];
    }
    assert(!h.episodes.count);
    long long t=start+7500;
    for(int dt=0;dt<=182;dt+=2)
        [h record:t+dt control:c jobs:@{} report:dt?reading41(t+dt):nil];
    assert(h.episodes.count==1&&val(h.episodes[0],@"late41")==1&&val(h.episodes[0],@"at")==t+60);
    assert([h.episodes[0][@"rows"] count]==91);
    [h record:t+500 control:c jobs:@{@"wait":@{@"key":@{@"seen":@(t+500)}}} report:reading41(t+500)];
    assert(h.episodes.count==2&&val(h.episodes.lastObject,@"at")==t+500);
    [h record:t+700 control:c jobs:@{} report:nil];[h flag];[h record:t+700 control:c jobs:@{} report:nil];
    assert(h.episodes.count==3&&val(h.episodes.lastObject,@"flag")&&val(h.episodes.lastObject,@"at")==t+700);
    for(int j=0;j<=80;j+=2){
        c[@"pressure"]=j<70?@1:@2;
        [h record:t+900+j control:c jobs:@{} report:reading41(t+900+j)];
    }
    assert(h.episodes.count==4);
    NSDictionary *e=h.episodes.lastObject;
    assert(!val(e,@"late41")&&val(e,@"at")==t+970&&val([e[@"rows"] firstObject],@"t")==t+910);
    [h flush];MQReview40 *loaded=[MQReview40 new];
    assert(loaded.episodes.count==4&&val(loaded.episodes.firstObject,@"late41"));
    puts("PASS 12 background-wake patterns filtered, sustained pressure captured, active waits and manual override, normal transitions and persistence");
    testHooks41(base);return 0;
}}
