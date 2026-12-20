#define MQ_TEST 1
#define main testApp40
#import "MacQueue.m"
#undef main
#include <assert.h>

int main(void){@autoreleasepool{
    umask(0077);char d[]="/private/tmp/MQ40.XXXXXX";assert(mkdtemp(d));base=S(d);
    MQPolicy40 *policy=[MQPolicy40 new];long long t=time(NULL)-3600;
    assert([adapters40(@[@"my-agent",@"codex",@"my-agent",@"",@"../bad",@12]) isEqual:@[@"my-agent"]]);
    long long budget[3];
    for(int i=0;i<3;i++){
        policy.style=i;
        [policy step:t++ bundle:@"us.zoom.xos" ram:16384 free:6144 cpu:55 learned:YES autoMode:YES];
        budget[i]=policy.reserve;assert(!policy.guardKind&&policy.restrictPair==(i==0));
    }
    assert(budget[0]>budget[1]&&budget[1]>budget[2]);
    policy.automatic=YES;
    [policy step:t++ bundle:@"us.zoom.xos" ram:16384 free:6144 cpu:66 learned:YES autoMode:YES];
    assert(policy.hold&&policy.guardKind==1&&policy.restrictPair);
    [policy step:t++ bundle:nil ram:16384 free:6144 cpu:59 learned:YES autoMode:YES];assert(policy.hold);
    [policy step:t++ bundle:nil ram:16384 free:6144 cpu:30 learned:YES autoMode:YES];assert(!policy.hold&&policy.guardKind);
    t+=20;[policy step:t++ bundle:nil ram:16384 free:6144 cpu:30 learned:YES autoMode:YES];assert(!policy.guardKind);
    [policy step:t++ bundle:@"com.apple.FinalCut" ram:16384 free:2000 cpu:30 learned:YES autoMode:NO];
    assert(policy.guardKind==2&&policy.hold);
    policy.focusUntil=t+1800;policy.automatic=NO;
    [policy step:t++ bundle:nil ram:16384 free:1500 cpu:10 learned:NO autoMode:YES];assert(policy.hold&&policy.guardKind==3);
    [policy step:t+1800 bundle:nil ram:16384 free:1500 cpu:10 learned:NO autoMode:YES];assert(!policy.hold&&!policy.guardKind);
    MQLearning *m=[MQLearning new];
    NSDictionary *job=@{@"class14":@"google.compute",@"seq14":@1,@"at":@(t),@"free14":@5000,@"swap14":@0,@"until":@(t+90)};
    [m observe:@{@"run":@{@"x":job}} time:t pressure:1 free:5000 swap:0 ram:16384 learn:YES];
    [m observe:@{@"done14":@[@{@"seq":@1,@"at":@(t+2),@"ok":@1}]} time:t+2 pressure:2 free:1400 swap:0 ram:16384 learn:YES];
    assert(m.buffer40==384&&[MQLearning new].buffer40==384);
    [m reset];assert(!m.buffer40);
    puts("PASS profile reserves, pairing threshold, focus hysteresis, timer expiry and learned buffer persistence");
    MQReview40 *review=[MQReview40 new];
    NSMutableDictionary *ctl=[@{@"on":@1,@"predict30":@1,@"scope20":@"DO_NOT_STORE",@"monitor21":@1,@"track21":@1,@"collect":@1,@"cpuPct":@42,@"headroom":@3400} mutableCopy];
    NSMutableDictionary *r=[@{@"groups17":@{@"30":@{@"m":@2170,@"other":@"DO_NOT_STORE"}},@"scoreScope31":@"DO_NOT_STORE"} mutableCopy];
    NSDictionary *q=@{@"daily12":@{recentDays().firstObject:@{@"codex":@{@"resumed":@2,@"expired":@1,@"waitMs":@12000}}}};
    for(int j=0;j<200;j+=2){
        ctl[@"pressure"]=@(j>=64&&j<82?2:1);r[@"wall"]=@(t+j);
        r[@"tasks20"]=@[@{@"id":@1,@"mode30":@2,@"managed30":@1,@"phase":@3,@"peak":@140,@"estimate30":@500,@"scored30":@1,@"soloMs40":@4500,@"at":@(t),@"script":@"DO_NOT_STORE"}];
        [review record:t+j control:ctl jobs:q report:r];
    }
    assert(review.episodes.count==1);
    NSArray *rows=review.episodes.firstObject[@"rows"];assert(rows.count==91&&val(rows[0],@"t")==t+4&&val(rows.lastObject,@"t")==t+184);
    assert(val(rows[30],@"python")==2170&&val(rows[30],@"cause")==1);
    assert(val(review.summary,@"hot")==18&&val(review.summary,@"review")==1&&val(review.summary,@"reviewMs")==4500);
    assert(val(review.summary,@"resumed")==2);
    [review flag];[review record:t+200 control:ctl jobs:q report:r];
    [review flag];[review record:t+202 control:ctl jobs:q report:r];
    [review record:t+204 control:ctl jobs:q report:r];
    assert(val([review.episodes[1][@"rows"] lastObject],@"t")==t+204);
    [review flag];[review record:t+500 control:ctl jobs:q report:r];
    assert([review.episodes.lastObject[@"rows"] count]==1);
    ctl[@"collect"]=@0;
    [review record:t+502 control:ctl jobs:q report:r];[review flush];
    NSString *raw=[NSString stringWithContentsOfFile:file(@"review-v40.json") encoding:NSUTF8StringEncoding error:NULL];
    assert(raw.length&&![raw containsString:@"DO_NOT_STORE"]);
    review=[MQReview40 new];assert(review.episodes.count==4);
    [review clear];assert(![MQReview40 new].episodes.count);
    puts("PASS bounded replay, gaps, manual mark, suspension, forecast-only wait deduplication, persistence and privacy");
    ctl[@"collect"]=@1;t+=600;
    for(int i=0;i<6;i++){
        int mode=i%2+1;ctl[@"on"]=@(mode==2);ctl[@"shadow30"]=@(mode==1);
        for(int j=0;j<=64;j+=2){
            r[@"wall"]=@(t+j);ctl[@"pressure"]=@(j>=10&&j<(mode==1?40:20)?2:1);
            r[@"tasks20"]=@[@{@"id":@(100+i),@"mode30":@(mode),@"managed30":@1,@"phase":@2,@"start40":@(t+1),@"kind":@7,@"app":@1}];
            [review record:t+j control:ctl jobs:q report:r];
        }
        t+=100;
    }
    NSDictionary *result=review.summary;assert(val(result,@"pairs")==3&&val(result,@"live")==10&&val(result,@"shadow")==30);
    assert(val(comparison40(@[@{@"mode":@1,@"bucket":@2},@{@"mode":@2,@"bucket":@3}]),@"pairs")==0);
    [review flush];assert(val([MQReview40 new].summary,@"pairs")==3);
    puts("PASS matched 60 s windows, no cross-bucket comparison or mode leakage");
    return 0;
}}
