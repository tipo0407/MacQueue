#import <Foundation/Foundation.h>
#include <assert.h>
#import "Language.h"
#define FORMAT(s,...) [NSString stringWithFormat:(s),__VA_ARGS__]
#import "Updates32.h"
static NSData *sample32(NSString *ver){
    NSString *hash=[@"a" stringByPaddingToLength:64 withString:@"a" startingAtIndex:0];
    return [FORMAT(@"%@  MacQueue-%@-Public-Beta.pkg\n",hash,ver) dataUsingEncoding:NSUTF8StringEncoding];
}
int main(int argc,const char **argv){@autoreleasepool{
    NSString *domain=[@"local.macqueue.test." stringByAppendingString:NSUUID.UUID.UUIDString];
    MQUpdate32 *u=[MQUpdate32 new];u.prefs=[[NSUserDefaults alloc]initWithSuiteName:domain];
    assert(!u.automatic&&![u due:90000]&&!u.available);[u checkIfDue];assert(!u.task);
    assert([newVersion32(sample32(@"3.10.1")) isEqual:@"3.10.1"]);
    for(NSString *bad in @[@"3.2\n",@"3.1?x",@"02.1",@"4.03",@"1.3/abc",@"4",@"5.1.2.2",@"3.2-../../",@"https://invalid.example/"])
        assert(!newVersion32(sample32(bad)));
    assert(!newVersion32([NSMutableData dataWithLength:513]));
    assert(newer32(@"3.10",@"3.2")&&newer32(@"3.2.1",@"3.2")&&!newer32(@"3.2.0",@"3.2")&&!newer32(@"3.1",@"3.2"));
    NSURLRequest *r=request32();
    assert([r.HTTPMethod isEqual:@"GET"]&&!r.HTTPBody&&!r.URL.query&&[r.URL.absoluteString isEqual:MQFeed32]&&!r.HTTPShouldHandleCookies);
    for(int i=0;i<2;i++){
        NSURL *issue=issue32(i);
        assert([issue.host isEqual:@"github.com"]&&[issue.path isEqual:@"/tipo0407/MacQueue/issues/new"]);
        assert([issue.query isEqual:i?@"template=feature_request.md":@"template=bug_report.md"]);
    }
    [u.prefs setBool:YES forKey:@"CheckDaily32"];[u.prefs setDouble:90000 forKey:@"Attempt32"];
    assert(![u due:176399]&&[u due:176400]&&[u due:80000]);
    // Drive the exact delegate paths without sending packets.
    NSURLSession *s=[NSURLSession sessionWithConfiguration:NSURLSessionConfiguration.ephemeralSessionConfiguration];
    for(int i=0;i<7;i++){
        NSURLSessionDataTask *t=[s dataTaskWithRequest:r];u.task=t;u.bytes=[NSMutableData data];
        NSHTTPURLResponse *response=[[NSHTTPURLResponse alloc]initWithURL:i==1?issue32(0):r.URL statusCode:i==2?503:200 HTTPVersion:nil headerFields:nil];
        [u URLSession:s dataTask:t didReceiveResponse:response completionHandler:^(NSURLSessionResponseDisposition action){assert(action==((i==1||i==2)?NSURLSessionResponseCancel:NSURLSessionResponseAllow));}];
        [u URLSession:s task:t willPerformHTTPRedirection:response newRequest:r completionHandler:^(NSURLRequest *q){assert(!q);}];
        [u URLSession:s dataTask:t didReceiveData:i==3?[NSMutableData dataWithLength:513]:sample32(i==4?@"bad":i==0?@"4.2":@"4.1")];
        [u URLSession:s task:t didCompleteWithError:i==5?[NSError errorWithDomain:NSURLErrorDomain code:-1009 userInfo:nil]:nil];
        assert(u.available==(i<6));
        assert([u.prefs boolForKey:@"CheckFailed32"]==(i>0&&i<6));[t cancel];
    }
    [s invalidateAndCancel];[u setAutomaticCheck:NO];
    assert(![u due:999999]);
    puts("PASS default offline, fixed GET and feedback drafts, daily guard, numeric ordering, failure/redirect/oversize handling");
    if(argc>1){
        [u.prefs removeObjectForKey:@"PublicVersion32"];[u.prefs removeObjectForKey:@"Attempt32"];
        [u setAutomaticCheck:YES];assert(u.task);
        NSDate *end=[NSDate dateWithTimeIntervalSinceNow:22];
        while(u.task&&end.timeIntervalSinceNow>0)[NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:.1]];
        NSLog(@"%@",u.message);
        assert(!u.task&&u.latest&&![u.prefs boolForKey:@"CheckFailed32"]);
        if(argc==3)assert([u.latest isEqual:[NSString stringWithUTF8String:argv[2]]]);
        MQUpdate32 *relaunch=[MQUpdate32 new];relaunch.prefs=u.prefs;[relaunch checkIfDue];assert(!relaunch.task);
        [relaunch setAutomaticCheck:NO];assert(!u.automatic);
        puts("PASS opt-in live check, persistence, no duplicated request on relaunch");
    }
    [u.prefs removePersistentDomainForName:domain];return 0;
}}
