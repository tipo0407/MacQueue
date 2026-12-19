#define MQ_TEST 1
#define main appEntry14
#import "MacQueue.m"
#undef main
#include <assert.h>
int main(void){@autoreleasepool{
    char tmp[]="/private/tmp/MQAdaptive.XXXXXXXX";assert(mkdtemp(tmp));base=S(tmp);
    MQLearning *m=[MQLearning new];
    long long t=time(NULL)-500;
    for(int j=0;j<32;j++)[m observe:@{} time:t++ pressure:1 free:4000 swap:100 ram:16384 learn:YES];
    assert(m.ceiling==1);
    for(int i=1;i<=3;i++){
        NSDictionary *job=@{@"class14":@"codex.build",@"seq14":@(i),@"at":@(t),@"free14":@4000,@"swap14":@100,@"until":@(t+100)};
        NSDictionary *q=@{@"run":@{@"ephemeral":job}};
        [m observe:q time:t++ pressure:1 free:3900 swap:100 ram:16384 learn:YES];
        [m observe:q time:t++ pressure:1 free:3800 swap:100 ram:16384 learn:YES];
        NSDictionary *done=@{@"done14":@[@{@"seq":@(i),@"at":@(t),@"ok":@1}]};
        [m observe:done time:t++ pressure:1 free:4000 swap:100 ram:16384 learn:YES];
        assert(m.total==i);assert(m.ceiling==(i==3?2:1));
        [m observe:done time:t++ pressure:1 free:4000 swap:100 ram:16384 learn:YES];assert(m.total==i);
    }
    assert(val(m.costs,@"codex.build")==492&&!m.costs[@"claude.build"]);
    [m observe:@{} time:t++ pressure:1 free:1700 swap:100 ram:16384 learn:YES];assert(m.ceiling==1);
    [m observe:@{} time:t++ pressure:1 free:4000 swap:100 ram:16384 learn:YES];assert(m.ceiling==2);
    [m observe:@{} time:t++ pressure:2 free:4000 swap:100 ram:16384 learn:YES];assert(m.ceiling==1);
    m=[MQLearning new];for(int j=0;j<50;j++)[m observe:@{} time:t++ pressure:1 free:4000 swap:100 ram:16384 learn:YES];
    assert(m.total==3&&m.ceiling==1);
    t+=300;for(int j=0;j<35;j++)[m observe:@{} time:t++ pressure:1 free:4000 swap:100 ram:16384 learn:YES];
    assert(m.ceiling==2);
    [m observe:@{} time:t++ pressure:1 free:4000 swap:240 ram:16384 learn:YES];assert(m.ceiling==1);
    [m reset];assert(m.total==0&&m.ceiling==1);assert([loadJSON(file(@"adaptive-v14.json"))[@"profiles"] count]==0);
    puts("PASS: stable samples 1 -> 2, cost by class, low headroom, pressure, persisted backoff, recovery, swap spike, reset");
    [NSFileManager.defaultManager removeItemAtPath:base error:NULL];return 0;
}}
