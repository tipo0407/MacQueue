#define MQ_TEST 1
#define main core20
#import "MacQueue.m"
#undef main
#include <assert.h>
static NSMutableDictionary *rp(int pid,int parent,int app,int role,int time,NSString *name){
    return [@{@"pid":@(pid),@"start":@((long long)time*1000000),@"parent":@(parent),@"uid":@502,@"own":@1,@"name":name,@"role18":@(app*MQRoleCount18+role),@"agLanguage18":@(app==0&&role==MQLanguage18),@"mem":@550,@"cpu":@9} mutableCopy];
}
static NSDictionary *call(int root,int id,int phase){
    return @{@"client":@(root),@"app":@"google",@"seq":@(id),@"ordinal":@(id),@"group":@2,@"session":@"SECRET",@"short":@"abcdef01",@"script":@"PRIVATE.py",@"kind":@6,@"phase":@(phase),@"lane":@2,@"go":@103,@"pre":@101,@"at":@113,@"post":@(phase==3?113:0)};
}
int main(void){@autoreleasepool{
    NSMutableDictionary *config=[@{@"links":@{@"google":@1,@"codex":@1},@"scope20":@"S",@"on":@1,@"collect":@1} mutableCopy];
    NSMutableDictionary *client=rp(40,1,0,MQLanguage18,85,@"language_server"),*python=rp(43,40,0,MQPython18,105,@"python3"),*old=rp(45,40,0,MQPython18,80,@"python"),*child=rp(48,43,0,MQPython18,158,@"python"),*other=rp(46,1,0,MQLanguage18,76,@"language_server");
    NSDictionary *tree=@{@40:client,@43:python,@45:old,@46:other,@48:child};
    NSMutableDictionary *items=[@{@"x":call(40,3,3)} mutableCopy],*peaks=[NSMutableDictionary new];
    NSDictionary *doc=@{@"scope":@"S",@"items":items};
    NSDictionary *(^take)(int)=^NSDictionary*(int time){return traceSample20(tree,@[python,old,child],config,doc,peaks,time);};
    NSDictionary *a=take(160),*s=a[@"evidence20"];
    assert(val(s,@"google")==6&&val(s,@"codex")==2&&val(s,@"claude")==0);
    assert(val(s,@"pyMatched")==1100&&val(s,@"pyUnknown")==550&&val(python,@"task20")==3&&!old[@"task20"]);
    for(int mask=0;mask<16;mask++){
        BOOL full=!!(mask&1),tracking=!!(mask&2),schedule=!!(mask&4),collect=!!(mask&8);
        config[@"monitor21"]=@(full);config[@"track21"]=@(tracking);
        config[@"on"]=@(schedule);config[@"collect"]=@(collect);
        NSDictionary *r=take(160),*e=r[@"evidence20"];
        assert(val(e,@"google")== (tracking?6:9)&&val(e,@"codex")== (tracking?2:9)&&val(e,@"claude")==0);
        assert(val(e,@"pyMatched")== (tracking?1100:0));
        assert(val(e,@"monitor21")==full&&val(e,@"track21")==tracking&&val(e,@"schedule21")==schedule);
        if(!tracking)assert(![r[@"tasks20"] count]&&!python[@"task20"]&&![e[@"top"] count]);
        NSDictionary *out=combine20(s,e);
        assert(val(out,@"schedule21")==schedule&&val(out,@"google")==val(e,@"google"));
        if(!tracking)assert(!val(out,@"track21"));
    }
    config[@"on"]=@0;
    config[@"scope20"]=@"new";assert(!val(take(160)[@"evidence20"],@"pyMatched"));
    config[@"scope20"]=@"S";
    puts("2.1 control matrix (8 combinations x 2 recording states), new scopes and evidence export OK");
    NSDictionary *unsanitized=@{@"at":@123,@"google":@6,@"script":@"SECRET",@"top":@[@{@"app":@0,@"kind":@6,@"phase":@3,@"agent":@3,@"id":@3,@"pid":@99,@"short":@"SECRET",@"command":@"PRIVATE"}]};
    NSDictionary *clean=combine20(s,safe20(unsanitized));
    assert(![clean.description containsString:@"SECRET"]&&![clean.description containsString:@"PRIVATE"]&&![clean.description containsString:@"pid"]&&val([clean[@"top"] firstObject],@"py")==1100);
    assert(val(take(1300)[@"evidence20"],@"google")==7);
    items[@"y"]=call(46,5,2);assert(val(take(160)[@"evidence20"],@"pyMatched")==1100);
    items[@"z"]=call(40,9,2);assert(val(take(160)[@"evidence20"],@"ambiguous")==2);
    [items removeObjectForKey:@"z"];client[@"start"]=@104000000;
    assert(!val(take(160)[@"evidence20"],@"pyMatched"));
    client[@"start"]=@85000000;python[@"uid"]=@501;
    assert(!val(take(160)[@"evidence20"],@"pyMatched"));
    python[@"uid"]=@502;items[@"x"]=call(40,3,1);
    assert(val(take(160)[@"evidence20"],@"google")==4);
    assert(!val(take(160)[@"evidence20"],@"pyMatched"));
    [items removeAllObjects];assert(!val(take(160)[@"evidence20"],@"pyMatched"));
    puts("Task identity, overlapping calls, cross-client separation, old PID, late child, stale link, numeric-only sync OK");
}}
