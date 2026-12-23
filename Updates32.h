// Public update checks are independent of the reporting system. No profile,
// machine ID, installed version, task detail, environment or cookies in the URL.
static NSString *const MQRepo32=@"https://github.com/tipo0407/MacQueue";
static NSString *const MQFeed32=@"https://raw.githubusercontent.com/tipo0407/MacQueue/main/SHA256SUMS.txt";
static NSString *version32(void){
    return [NSBundle.mainBundle objectForInfoDictionaryKey:@"CFBundleShortVersionString"]?:@"4.1";
}
static NSString *newVersion32(NSData *data){
    if(!data.length||data.length>512)return nil;
    NSString *s=[[NSString alloc]initWithData:data encoding:NSASCIIStringEncoding];
    if(!s)return nil;
    NSRegularExpression *re=[NSRegularExpression regularExpressionWithPattern:
      @"\\A[0-9A-Fa-f]{64}  MacQueue-([1-9][0-9]{0,3}\\.(?:0|[1-9][0-9]{0,3})(?:\\.(?:0|[1-9][0-9]{0,3}))?)-(?:Public-Beta|Beta|macOS)\\.pkg(?:\\r?\\n)?\\z" options:0 error:NULL];
    NSTextCheckingResult *match=[re firstMatchInString:s options:0 range:NSMakeRange(0,s.length)];
    return match?[s substringWithRange:[match rangeAtIndex:1]]:nil;
}
static BOOL newer32(NSString *remote,NSString *local){
    NSArray *a=[remote componentsSeparatedByString:@"."],*b=[local componentsSeparatedByString:@"."];
    for(int i=0;i<3;i++){
        NSInteger x=i<a.count?[a[i] integerValue]:0,y=i<b.count?[b[i] integerValue]:0;
        if(x!=y)return x>y;
    }
    return NO;
}
static NSURL *issue32(BOOL idea){
    // A static template name is the only query parameter. GitHub opens a draft.
    return [NSURL URLWithString:[MQRepo32 stringByAppendingString:idea?@"/issues/new?template=feature_request.md":@"/issues/new?template=bug_report.md"]];
}
static NSURLRequest *request32(void){
    NSMutableURLRequest *r=[NSMutableURLRequest requestWithURL:[NSURL URLWithString:MQFeed32]
        cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:12];
    r.HTTPShouldHandleCookies=NO;
    [r setValue:@"MacQueue" forHTTPHeaderField:@"User-Agent"];
    [r setValue:@"text/plain" forHTTPHeaderField:@"Accept"];
    return r;
}
@interface MQUpdate32:NSObject<NSURLSessionDataDelegate>
@property(nonatomic,strong) NSUserDefaults *prefs;
@property(nonatomic,strong) NSURLSessionDataTask *task;
@property(nonatomic,strong) NSMutableData *bytes;
@property(nonatomic,copy) void (^changed)(void);
@property(nonatomic,readonly) BOOL automatic,available;
@property(nonatomic,readonly) NSString *latest;
@end
@implementation MQUpdate32
-(instancetype)init {if((self=[super init]))_prefs=NSUserDefaults.standardUserDefaults;return self;}
-(BOOL)automatic{return [self.prefs boolForKey:@"CheckDaily32"];}
-(NSString*)latest{return [self.prefs stringForKey:@"PublicVersion32"];}
-(BOOL)available{return newer32(self.latest,version32());}
-(BOOL)due:(NSTimeInterval)t {
    double last=[self.prefs doubleForKey:@"Attempt32"];
    return self.automatic&&!self.task&&(!last||t-last>=86400||last>t+300);
}
-(void)setAutomaticCheck:(BOOL)on {
    [self.prefs setBool:on forKey:@"CheckDaily32"];
    if(!on&&self.task){[self.task cancel];self.task=nil;self.bytes=nil;}
    if(on)[self checkIfDue];
    if(self.changed)self.changed();
}
-(void)checkIfDue{if([self due:NSDate.date.timeIntervalSince1970])[self check];}
-(void)check {
    if(self.task)return;
    [self.prefs setDouble:NSDate.date.timeIntervalSince1970 forKey:@"Attempt32"];
    NSURLSessionConfiguration *cfg=NSURLSessionConfiguration.ephemeralSessionConfiguration;
    cfg.URLCache=nil;cfg.HTTPCookieStorage=nil;cfg.URLCredentialStorage=nil;cfg.HTTPShouldSetCookies=NO;
    cfg.timeoutIntervalForResource=18;cfg.waitsForConnectivity=NO;
    NSURLSession *s=[NSURLSession sessionWithConfiguration:cfg delegate:self delegateQueue:NSOperationQueue.mainQueue];
    self.bytes=[NSMutableData data];
    self.task=[s dataTaskWithRequest:request32()];
    [self.task resume];[s finishTasksAndInvalidate];
    if(self.changed)self.changed();
}
-(void)URLSession:(NSURLSession*)s task:(NSURLSessionTask*)t willPerformHTTPRedirection:(NSHTTPURLResponse*)r newRequest:(NSURLRequest*)q completionHandler:(void (^)(NSURLRequest*))reply{
    reply(nil);
}
-(void)URLSession:(NSURLSession*)s dataTask:(NSURLSessionDataTask*)t didReceiveResponse:(NSURLResponse*)r completionHandler:(void (^)(NSURLSessionResponseDisposition))reply{
    BOOL ok=t==self.task&&[r isKindOfClass:NSHTTPURLResponse.class]&&[(NSHTTPURLResponse*)r statusCode]==200&&
      [r.URL.absoluteString isEqual:MQFeed32]&&r.expectedContentLength<=512;
    if(!ok&&t==self.task)self.bytes=nil;
    reply(ok?NSURLSessionResponseAllow:NSURLSessionResponseCancel);
}
-(void)URLSession:(NSURLSession*)s dataTask:(NSURLSessionDataTask*)t didReceiveData:(NSData*)chunk{
    if(self.task!=t)return;
    if(chunk.length>512-self.bytes.length){self.bytes=nil;[t cancel];return;}
    [self.bytes appendData:chunk];
}
-(void)URLSession:(NSURLSession*)s task:(NSURLSessionTask*)t didCompleteWithError:(NSError*)e{
    if(!t||t!=self.task)return;
    NSString *version=e?nil:newVersion32(self.bytes);
    if(version)[self.prefs setObject:version forKey:@"PublicVersion32"];
    [self.prefs setBool:!version forKey:@"CheckFailed32"];
    self.bytes=nil;self.task=nil;
    if(self.changed)self.changed();
}
-(NSString*)message{
    if(self.task)return MQText(@"Checking GitHub…",@"正在检查 GitHub…");
    if([self.prefs boolForKey:@"CheckFailed32"])return MQText(@"Check failed · Try again later",@"检查失败 · 请稍后重试");
    if(!self.latest)return MQText(@"No checks yet",@"尚未检查");
    if(self.available)return FORMAT(MQText(@"Version %@ available",@"有新版本 %@"),self.latest);
    if(newer32(version32(),self.latest))return FORMAT(MQText(@"Published version %@ · Local build is newer",@"已发布 %@ · 本机版本更新"),self.latest);
    return FORMAT(MQText(@"Up to date · Version %@",@"已是最新版本 %@"),self.latest);
}
@end
