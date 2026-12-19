#define MQ_TEST 1
#define main core31main
#import "MacQueue.m"
#undef main
#include <assert.h>
static NSDictionary *process31(int role,int mem){
    return @{@"role18":@(role),@"own":@1,@"mem":@(mem)};
}
int main(void){@autoreleasepool{
    umask(0077);char dir[]="/private/tmp/MQ31tests.XXXXXXXX";
    assert(mkdtemp(dir));base=S(dir);
    double now=NSDate.date.timeIntervalSince1970;
    NSMutableDictionary *ctl=[@{@"predict30":@1,@"track21":@1,@"monitor21":@1,@"collect":@1,@"scope20":@"fixture",@"links":@{@"google":@1,@"codex":@1}} mutableCopy];
    NSMutableArray *rows=[NSMutableArray new];
    int pairs[][2]={{384,384},{383,383},{384,383},{383,4096},{0,4096},{0,3},{4096,4096},{384,4096},{0,0},{0,0},{0,0},{0,42},{384,385}};
    for(int i=0;i<13;i++){
        [rows addObject:@{@"at":@((long long)now),@"app":@(i==12),@"kind":@1,@"id":@(i+1),@"mode30":@(i==12?2:1),@"phase":@(i==11?4:3),
          @"scored30":@(i<8||i==12),@"ambiguous31":@(i==8),@"rss31":@(i==9),@"peak":@(pairs[i][1]),@"estimate30":@(pairs[i][0]),@"script":@"SECRET"}];
    }
    NSMutableDictionary *counts=[NSMutableDictionary new],*seen=[NSMutableDictionary new],*windows=[NSMutableDictionary new];
    NSMutableDictionary *scan=[@{@"scoreScope31":@"fixture",@"tasks20":rows} mutableCopy];
    for(NSString *k in @[@"collect",@"track21",@"predict30",@"scope20"]){
        id save=ctl[k];ctl[k]=@0;assert(!accumulate31(counts,seen,scan,ctl,now));ctl[k]=save;
    }
    assert(!accumulate31(counts,seen,scan,ctl,now+31));
    assert(accumulate31(counts,seen,scan,ctl,now));
    scan[@"tasks20"]=rows.reverseObjectEnumerator.allObjects;
    assert(!accumulate31(counts,seen,scan,ctl,now+2));
    NSDictionary *z=total31(counts[@"shadow"]);
    assert(tested31(z)==6&&valid31(z)==8&&invalid31(z)==4&&heavy31(z)==5);
    assert(val(z,@"tp")==3&&val(z,@"fp")==1&&val(z,@"fn")==1&&val(z,@"tn")==1);
    assert(val(z,@"largeHit")==2&&val(z,@"large4Hit")==1&&val(z,@"largeMiss")==1&&val(z,@"largeCold")==1);
    assert([counts[@"shadow"][@"googlePy"] isEqual:counts[@"shadow"][@"google"]]);
    assert(val(counts[@"live"][@"codex"],@"tp")==1);
    assert([ratio31(0,0) isEqual:@"—"]);
    NSMutableString *html=[NSMutableString new];renderAudit31(html,counts);
    for(NSString *text in @[@"6/8 (75.0%)",@"3/5 (60.0%)",@"1/2 (50.0%)",@"1/4 (25.0%)"])assert([html containsString:text]);
    NSDictionary *d=@{@"audit31":counts};assert(tested31(total31(sumDays31(@[d,d])[@"shadow"]))==12);
    puts("PASS coverage 6/8, all heavy caught 3/5, FPR 1/2, FNR 1/4, 4 GiB boundary, excludes, mode, weekly, dedup");
    NSArray *busy=@[process31(MQLanguage18,1900),process31(MQRender18,400),process31(MQPython18,5000),process31(MQDetached18,9000),process31(MQNode18,80),process31(MQRoleCount18+MQMain18,400)];
    NSDictionary *g=nil;
    for(int i=0;i<=300;i+=2){
        g=baseline31(busy,windows,now+i,16384)[@"google"];
        if(i<300)assert(!g[@"floor"]);
    }
    assert(val(g,@"base")==2300&&val(g,@"floor")==2300&&val(g,@"high")&&!val(g,@"quiet")&&val(g,@"low")==1900&&val(g,@"py")==5000);
    NSDictionary *prev=combineBase31(nil,@{@"google":g},NO,2,YES);
    NSArray *quiet=@[process31(MQLanguage18,2048)];
    NSDictionary *v=baseline31(quiet,windows,now+302,16384);
    NSDictionary *merged=combineBase31(prev,v,NO,2,YES)[@"google"];
    assert(val(merged,@"floor")==2048&&val(merged,@"highSec")==4&&val(merged,@"quietWarnSec")==2&&val(merged,@"peak")==2300);
    assert(!baseline31(quiet,windows,now+314,16384)[@"google"][@"floor"]);
    assert(val(baseline31(@[@{@"role18":@0,@"own":@1,@"rss":@1}],windows,now+316,16384)[@"google"],@"partial"));
    assert(windows.count==0);
    puts("PASS baseline window, high with light workers, detached, Python exclusion, gaps and incomplete footprint");
    assert(saveJSON(ctl,file(@"control.json")));
    scan[@"time"]=@(NSProcessInfo.processInfo.systemUptime);scan[@"wall"]=@(now);scan[@"baseline31"]=@{@"google":g};
    MQHistory *h=[MQHistory new];h.resources17=scan;
    [h preferences:YES sync:NO];[h sample:1 swap:0 slots:1 force:YES mark:NO];[h flush];
    assert(valid31(total31(h.today31[@"shadow"]))==8);
    NSString *day=recentDays().firstObject,*me=deviceID();
    NSDictionary *saved=loadJSON(reportPath(join(file(@"Reports"),me),day));
    NSDictionary *out=outbound31(saved,me,day);
    assert(val(summary(out)[@"baseline31"][@"google"],@"floor")==2300);
    assert(![out.description containsString:@"SECRET"]&&![out.description containsString:@"fixture"]);
    h=[MQHistory new];[h preferences:YES sync:NO];[h sample:1 swap:0 slots:1 force:YES mark:NO];[h flush];
    assert(valid31(total31(h.today31[@"shadow"]))==8);
    puts("PASS durable daily totals, restart and report privacy");
    return 0;
}}
