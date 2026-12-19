#import <CommonCrypto/CommonDigest.h>
// Private, single-purpose repository. No personal token or account SSH agent.
// Read only named regular blobs. Never check out remote files or run hooks.
static NSString *const host13=@"github.com ssh-ed25519 AAAAC3NzaC1lZDI1NTE5AAAAIOMqqnkVzrm0SdG6UOoqKLsabgH5C9okWi0dh2l9GKJl\n";
static NSString *githubDir(void){return file(@"GitHub");}
static NSString *ghFile(NSString *name){return join(githubDir(),name);}
static NSDictionary *validProfile(NSDictionary *p){
    if(![p isKindOfClass:NSDictionary.class]||!matches(p[@"id"],@"^[1-9][0-9]{0,17}$")||
       !matches(p[@"readme"],@"^[a-f0-9]{40}$"))return nil;
    if(!matches(p[@"repository"],@"^[A-Za-z0-9][A-Za-z0-9-]{0,38}/[A-Za-z0-9][A-Za-z0-9_.-]{0,61}$"))return nil;
    return @{@"repository":p[@"repository"],@"id":p[@"id"],@"readme":p[@"readme"]};
}
static NSDictionary *syncProfile(void){
    return safeDir(githubDir(),NO)?validProfile(loadJSON(ghFile(@"profile.json"))):nil;
}
static BOOL hasPair(void){
    struct stat s;
    return safeDir(githubDir(),NO) && goodFile(ghFile(@"identity")) && goodFile(ghFile(@"identity.pub")) &&
        !lstat(ghFile(@"identity").fileSystemRepresentation,&s) && !(s.st_mode&0077);
}
// 1.3 wrote the user-selected repository and a key pair but had no profile.
// Do not infer an opt-in from an old key, a cache, or a missing enable flag.
static NSString *legacyRepo(void){
    struct stat st;
    if(!hasPair()||lstat(ghFile(@"profile.json").fileSystemRepresentation,&st)==0||errno!=ENOENT)return nil;
    NSString *repo=loadJSON(ghFile(@"enabled.json"))[@"repository"];
    return matches(repo,@"^[A-Za-z0-9][A-Za-z0-9-]{0,38}/[A-Za-z0-9][A-Za-z0-9_.-]{0,61}$")?repo:nil;
}
static BOOL githubOn(void){
    NSDictionary *p=syncProfile();
    if(!p)return legacyRepo()!=nil;
    return hasPair()&&[p[@"repository"] isEqual:loadJSON(ghFile(@"enabled.json"))[@"repository"]];
}
// No bundled destination, profile import or first-run enrollment. A local
// identity plus a previously used channel is required before enabling sync UI.
static BOOL existingReports32(NSUserDefaults *prefs){
    if(!validID(loadJSON(file(@"device-v12.json"))[@"id"]))return NO;
    return (hasPair()&&(syncProfile()||legacyRepo()))||
      ([prefs boolForKey:@"Cloud14"]&&goodFile(file(@"cloud-receipts.json")));
}
static void migrateCloud(NSUserDefaults *prefs){
    if([prefs objectForKey:@"Cloud14"])return;
    NSString *did=loadJSON(file(@"device-v12.json"))[@"id"];
    NSDictionary *week=loadJSON(file(@"Reports/7-days.json"));
    id daily=validID(did)?Dict(week[@"devices"])[did]:nil;
    BOOL was13=[daily isKindOfClass:NSArray.class]&&[Dict([daily firstObject])[@"version"] isEqual:@"1.3"];
    BOOL existing=goodFile(file(@"cloud-receipts.json"))||legacyRepo()||
        (validID(did)&&([prefs objectForKey:@"DisableSync12"]||was13));
    [prefs setBool:(existing&&![prefs boolForKey:@"DisableSync12"]) forKey:@"Cloud14"];
}
static NSString *digest14(NSData *bytes){
    if(!bytes.length||bytes.length>4096)return nil;
    unsigned char hash[CC_SHA256_DIGEST_LENGTH];CC_SHA256(bytes.bytes,(CC_LONG)bytes.length,hash);
    NSMutableString *result=[NSMutableString new];for(int i=0;i<CC_SHA256_DIGEST_LENGTH;i++)[result appendFormat:@"%02x",hash[i]];
    return result;
}
static BOOL setGithub(BOOL on){NSDictionary *p=syncProfile();return (!on||p)&&safeDir(githubDir(),YES)&&saveJSON(on?@{@"repository":p[@"repository"]}:@{},ghFile(@"enabled.json"));}
static BOOL gitAvailable(void){
    return [[NSFileManager defaultManager]isExecutableFileAtPath:@"/Library/Developer/CommandLineTools/usr/bin/git"] ||
      [[NSFileManager defaultManager]isExecutableFileAtPath:@"/Applications/Xcode.app/Contents/Developer/usr/bin/git"];
}
static NSString *text13(NSData *data){
    return data?[[[NSString alloc]initWithData:data encoding:NSUTF8StringEncoding] stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet]:nil;
}
static NSDictionary *json13(NSData *data) {
    if(!data.length||data.length>=MQ_REPORT_MAX17)return nil;
    id o=[NSJSONSerialization JSONObjectWithData:data options:0 error:NULL];
    return [o isKindOfClass:NSDictionary.class]?o:nil;
}
static NSDictionary *mergePeers(NSDictionary *primary,NSDictionary *secondary){
    NSMutableDictionary *merged=[NSMutableDictionary new];
    for(NSDictionary *source in @[primary?:@{},secondary?:@{}])for(NSString *dev in source){
        if(!validID(dev))continue;
        if(!merged[dev])merged[dev]=[NSMutableDictionary new];
        for(NSDictionary *row in source[dev]){
            NSString *d=row[@"day"];
            if(!validDate(d))continue;
            if(!merged[dev][d]||val(row,@"updated")>val(merged[dev][d],@"updated"))merged[dev][d]=row;
        }
    }
    NSArray *days=recentDays();NSMutableDictionary *result=[NSMutableDictionary new];
    for(NSString *dev in merged){
        NSMutableArray *list=[NSMutableArray new];
        for(NSString *d in days)if(merged[dev][d])[list addObject:merged[dev][d]];
        if(list.count)result[dev]=list;
    }
    return result;
}
typedef BOOL (^MQStillActive)(void);
@interface MQGit : NSObject
@property(nonatomic,copy) MQStillActive active;
@property(nonatomic,copy) NSString *message;
@property(nonatomic,copy) NSDictionary *peers;
@property(nonatomic,copy) NSString *gitURL;
@property(nonatomic,copy) NSDictionary *profile;
@property(nonatomic) BOOL verified;
@property(nonatomic) BOOL retried;
-(BOOL)sync:(BOOL)upload local:(NSString*)dir device:(NSString*)ident;
-(NSString*)prepare;
@end
@implementation MQGit
-(instancetype)init{
    if((self=[super init])){self.profile=syncProfile();NSString *repo=self.profile[@"repository"]?:legacyRepo();if(repo)self.gitURL=FORMAT(@"ssh://git@github.com/%@.git",repo);self.active=^BOOL{return YES;};}return self;
}
// Never pass a credential via argv, shell interpolation, or environment.
// All input and output go through pipes. Child errors aren't persisted.
-(NSData*)run:(NSString*)exe args:(NSArray*)args input:(NSData*)payload {
    if(!self.active())return nil;
    NSTask *p=[NSTask new];p.executableURL=[NSURL fileURLWithPath:exe];p.arguments=args;
    p.currentDirectoryURL=[NSURL fileURLWithPath:githubDir() isDirectory:YES];
    p.environment=@{@"PATH":@"/usr/bin:/bin:/usr/sbin:/sbin",@"HOME":githubDir(),@"LC_ALL":@"C",
        @"MQ_KEY_HOME":githubDir(),@"GIT_CONFIG_GLOBAL":@"/dev/null",@"GIT_CONFIG_NOSYSTEM":@"1",
        @"GIT_TERMINAL_PROMPT":@"0",@"GIT_SSH_VARIANT":@"ssh",@"GIT_NO_REPLACE_OBJECTS":@"1",
        @"GIT_SSH_COMMAND":@"/usr/bin/ssh -F /dev/null -o BatchMode=yes -o IdentityAgent=none -o IdentitiesOnly=yes -o ForwardAgent=no -o ConnectTimeout=10 -o ServerAliveInterval=6 -o ServerAliveCountMax=2 -o HostKeyAlgorithms=ssh-ed25519 -o GlobalKnownHostsFile=/dev/null -o StrictHostKeyChecking=yes -o UpdateHostKeys=no -o \"UserKnownHostsFile=\\\"$MQ_KEY_HOME/github_hosts\\\"\" -i \"$MQ_KEY_HOME/identity\"",
        @"GIT_AUTHOR_NAME":@"MacQueue",@"GIT_COMMITTER_NAME":@"MacQueue",
        @"GIT_AUTHOR_EMAIL":@"macqueue@localhost.invalid",@"GIT_COMMITTER_EMAIL":@"macqueue@localhost.invalid"};
    NSPipe *pipe=[NSPipe pipe];NSPipe *input=payload?[NSPipe pipe]:nil;
    p.standardOutput=pipe;p.standardError=[NSFileHandle fileHandleWithNullDevice];
    p.standardInput=input?:[NSFileHandle fileHandleWithNullDevice];
    if(![p launchAndReturnError:NULL])return nil;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,40*NSEC_PER_SEC),dispatch_get_global_queue(QOS_CLASS_UTILITY,0),^{if(p.running)[p terminate];});
    if(input){
        NSError *e=nil;[input.fileHandleForWriting writeData:payload error:&e];[input.fileHandleForWriting closeFile];
        if(e){if(p.running)[p terminate];return nil;}
    }
    NSMutableData *out=[NSMutableData new];NSError *err=nil;
    for(;;){
        NSData *chunk=[pipe.fileHandleForReading readDataUpToLength:65536 error:&err];
        if(!chunk.length)break;
        if(out.length+chunk.length>MQ_REPORT_MAX17){if(p.running)[p terminate];return nil;}
        [out appendData:chunk];
    }
    [p waitUntilExit];
    return !err&&p.terminationStatus==0&&self.active()?out:nil;
}
-(NSString*)prepare {
    if(!safeDir(githubDir(),YES))return nil;
    if(!hasPair()){
        if([NSFileManager.defaultManager fileExistsAtPath:ghFile(@"identity")]||
           [NSFileManager.defaultManager fileExistsAtPath:ghFile(@"identity.pub")])return nil;
        if(![self run:@"/usr/bin/ssh-keygen" args:@[@"-q",@"-t",@"ed25519",@"-N",@"",@"-C",@"MacQueue",@"-f",ghFile(@"identity")] input:nil])return nil;
    }
    if(!hasPair())return nil;
    NSString *publicKey=text13([NSData dataWithContentsOfFile:ghFile(@"identity.pub")]);
    return [publicKey hasPrefix:@"ssh-ed25519 "]&&publicKey.length<180?publicKey:nil;
}
-(NSData*)git:(NSArray*)args input:(NSData*)input{
    NSArray *prefix=@[@"--git-dir=reports.git",@"-c",@"core.hooksPath=/dev/null",@"-c",@"gc.auto=0",@"-c",@"protocol.allow=never",@"-c",@"protocol.ssh.allow=always",@"-c",@"fetch.recurseSubmodules=false",@"-c",@"push.recurseSubmodules=no",@"-c",@"commit.gpgSign=false"];
#ifdef MQ_TEST
    prefix=[prefix arrayByAddingObjectsFromArray:@[@"-c",@"protocol.file.allow=always"]];
#endif
    return [self run:@"/usr/bin/git" args:[prefix arrayByAddingObjectsFromArray:args] input:input];
}
-(NSString*)git:(NSArray*)args{return text13([self git:args input:nil]);}
-(BOOL)privateGuard {
    // Check visibility by name AND immutable repo ID. Only a normal GitHub
    // anonymous 404 counts. A successful SSH fetch and pinned README are also required.
    for(NSString *endpoint in @[[@"repos/" stringByAppendingString:self.profile[@"repository"]], [@"repositories/" stringByAppendingString:self.profile[@"id"]]]){
        NSData *data=[self run:@"/usr/bin/curl" args:@[@"-q",@"-sS",@"--proto",@"=https",@"--connect-timeout",@"6",@"--max-time",@"12",@"-H",@"Cache-Control: no-cache",@"--include",@"--write-out",@"\n%{http_code}",[@"https://api.github.com/" stringByAppendingString:endpoint]] input:nil];
        NSString *response=text13(data);
        if(![response hasSuffix:@"\n404"]||![response.lowercaseString containsString:@"\nx-github-request-id:"]||![response containsString:@"\"Not Found\""]){
            self.message=[response hasSuffix:@"\n200"]?@"仓库公开 · 已阻止上传":@"隐私检查未通过 · 暂停上传";return NO;
        }
    }
    return YES;
}
-(BOOL)fetch{
    if(![self git:@[@"fetch",@"--quiet",@"--depth=1",@"--no-tags",@"--no-recurse-submodules",self.gitURL,@"refs/heads/main"]]){
        self.message=@"连接失败 · 请检查授权或网络";return NO;
    }
    if(![[self git:@[@"rev-parse",@"FETCH_HEAD:README.md"]] isEqual:self.profile[@"readme"]]){
        self.message=@"仓库标识已变 · 暂停同步";return NO;
    }
    return [self git:@[@"update-ref",@"refs/heads/synced",@"FETCH_HEAD"]]!=nil;
}
-(NSData*)blob:(NSString*)obj{
    if(!matches(obj,@"^[a-f0-9]{40}$"))return nil;
    NSString *len=[self git:@[@"cat-file",@"-s",obj]];
    if(!len.length||len.longLongValue<2||len.longLongValue>=MQ_REPORT_MAX17)return nil;
    return [self git:@[@"cat-file",@"blob",obj] input:nil];
}
-(NSDictionary*)readPeers:(NSString*)ident{
    NSString *list=[self git:@[@"ls-tree",@"-r",@"--full-tree",@"FETCH_HEAD",@"--",@"reports"]];
    if(!list)return nil;
    NSMutableDictionary *out=[NSMutableDictionary new];NSArray *days=recentDays();int count=0;
    for(NSString *line in [list componentsSeparatedByString:@"\n"])@autoreleasepool{
        if(!self.active())return nil;
        if(![line hasPrefix:@"100644 blob "])continue;
        NSArray *entry=[line componentsSeparatedByString:@"\t"];if(entry.count!=2)continue;
        NSArray *path=[entry[1] componentsSeparatedByString:@"/"];if(path.count!=3||![path[0] isEqual:@"reports"])continue;
        NSString *dev=path[1],*day=[path[2] stringByDeletingPathExtension];
        if(!validID(dev)||[ident isEqual:dev]||![days containsObject:day]||![path[2] isEqual:[day stringByAppendingString:@".json"]])continue;
        if(++count>84)break;
        NSString *blob=[entry[0] substringFromIndex:12];
        NSDictionary *d=normalize(json13([self blob:blob]),dev,day);if(!d)continue;
        if(!out[dev])out[dev]=[NSMutableArray new];[out[dev] addObject:summary(d)];
    }
    return mergePeers(out,nil);
}
// A legacy import requires a previously provisioned LOCAL pin. A new install
// has none. Never recover a target from remote metadata alone.
-(NSString*)expectedProfileHash {
    id value=loadJSON(ghFile(@"enabled.json"))[@"profileSHA256"];
    return matches(value,@"^[a-f0-9]{64}$")?value:nil;
}
-(BOOL)recoverLegacy {
    NSString *repo=legacyRepo();
    if(!repo||!self.gitURL||!self.active()||!self.expectedProfileHash)return NO;
    if(![self git:@[@"fetch",@"--quiet",@"--depth=1",@"--no-tags",@"--no-recurse-submodules",self.gitURL,@"refs/heads/macqueue-sync-v1"]])return NO;
    NSString *oid=[self git:@[@"rev-parse",@"FETCH_HEAD:profile.json"]];
    NSData *raw=[self blob:oid];
    if(![digest14(raw) isEqual:self.expectedProfileHash])return NO;
    NSDictionary *candidate=raw.length<1048576?validProfile(json13(raw)):nil;
    if(![candidate[@"repository"] isEqual:repo])return NO;
    self.profile=candidate;
    if(![self privateGuard]||![self fetch]||!self.active()||![repo isEqual:legacyRepo()])return NO;
    NSData *bytes=[NSJSONSerialization dataWithJSONObject:candidate options:NSJSONWritingSortedKeys error:NULL];
    NSString *temporary=ghFile([NSUUID UUID].UUIDString);
    if(!bytes||![bytes writeToFile:temporary options:NSDataWritingWithoutOverwriting error:NULL])return NO;
    BOOL saved=self.active()&&[repo isEqual:legacyRepo()]&&link(temporary.fileSystemRepresentation,ghFile(@"profile.json").fileSystemRepresentation)==0;
    unlink(temporary.fileSystemRepresentation);return saved;
}
-(BOOL)sync:(BOOL)upload local:(NSString*)dir device:(NSString*)ident{
    self.message=@"未同步 · 将重试";self.verified=NO;
    if(!self.gitURL||(self.profile&&![syncProfile() isEqual:self.profile])||(!self.profile&&!legacyRepo())){self.message=@"同步配置已更改";return NO;}
    if(!self.active()||!validID(ident)||!safeDir(dir,NO))return NO;
    if(!gitAvailable()){self.message=@"需安装 Apple 命令行工具";return NO;}
    if(!hasPair()){self.message=@"请连接本机";return NO;}
    if(![host13 writeToFile:ghFile(@"github_hosts") atomically:YES encoding:NSUTF8StringEncoding error:NULL])return NO;
    if(!safeDir(ghFile(@"reports.git"),YES))return NO;
    if(!goodFile(ghFile(@"reports.git/HEAD"))&&![self git:@[@"init",@"--bare",@"--quiet",@"--template="]])return NO;
    if(!self.profile){
        if(![self recoverLegacy]){self.message=@"旧配置待恢复 · 将重试";return NO;}
    }else if(![self fetch])return NO;
    if(!self.active()||!githubOn()||![syncProfile() isEqual:self.profile])return NO;
    if(upload){
        if(![self git:@[@"read-tree",@"FETCH_HEAD"]])return NO;
        NSMutableDictionary *required=[NSMutableDictionary new];BOOL changed=NO;
        NSDictionary *receipts=loadJSON(file(@"cloud-receipts.json"));NSString *today=recentDays()[0];
        for(NSString *day in recentDays())@autoreleasepool{
            NSString *fileName=reportPath(dir,day);
            if(!goodFile(fileName)){if([day isEqual:today])return NO;continue;}
            NSDictionary *d=outbound31(loadJSON(fileName),ident,day);
            if(!d||!val(d,@"updated"))return NO;
            if(![day isEqual:today] && val(receipts,day)>=val(d,@"updated"))continue;
            NSString *path=FORMAT(@"reports/%@/%@.json",ident,day);
            NSString *spec=[@"FETCH_HEAD:" stringByAppendingString:path];
            NSData *bytes=[NSJSONSerialization dataWithJSONObject:d options:NSJSONWritingSortedKeys error:NULL];
            if(!bytes||bytes.length>=MQ_REPORT_MAX17)return NO;
            required[path]=bytes;
            NSString *old=[self git:@[@"rev-parse",@"--verify",spec]];
            if(old){
                NSData *previous=[self blob:old];if([previous isEqual:bytes])continue;
                NSDictionary *prior=normalize(json13(previous),ident,day);
                if(!prior||val(prior,@"updated")>val(d,@"updated")){self.message=@"远端版本冲突 · 已保留";return NO;}
            }
            NSString *blob=text13([self git:@[@"hash-object",@"-w",@"--stdin"] input:bytes]);
            if(!matches(blob,@"^[a-f0-9]{40}$")||![self git:@[@"update-index",@"--add",@"--cacheinfo",@"100644",blob,path]])return NO;
            changed=YES;
        }
        if(!required.count||![self privateGuard])return NO;
        if(changed){
            NSString *tree=[self git:@[@"write-tree"]];if(!matches(tree,@"^[a-f0-9]{40}$"))return NO;
            NSString *commit=[self git:@[@"commit-tree",tree,@"-p",@"FETCH_HEAD",@"-m",@"Sync MacQueue daily metrics"]];
            if(!matches(commit,@"^[a-f0-9]{40}$")||!self.active())return NO;
            NSString *parent=[self git:@[@"rev-parse",@"FETCH_HEAD"]];
            if(!matches(parent,@"^[a-f0-9]{40}$"))return NO;
            if(![self git:@[@"push",@"--quiet",self.gitURL,[commit stringByAppendingString:@":refs/heads/main"]]]){
                // A second Mac may have won the race. Rebuild against the new tip once.
                if(!self.retried && self.active() && [self fetch] &&
                   ![[self git:@[@"rev-parse",@"FETCH_HEAD"]] isEqual:parent]){
                    self.retried=YES;return [self sync:upload local:dir device:ident];
                }
                self.message=@"写入失败 · 检查写权限或稍后重试";return NO;
            }
            if(![self fetch])return NO;
        }
        for(NSString *path in required){
            NSString *obj=[self git:@[@"rev-parse",[@"FETCH_HEAD:" stringByAppendingString:path]]];
            if(![[self blob:obj] isEqual:required[path]]){self.message=@"读回不一致 · 将重试";return NO;}
        }
        NSString *sha=[self git:@[@"rev-parse",@"FETCH_HEAD"]];
        if(!matches(sha,@"^[a-f0-9]{40}$"))return NO;
        long long verified=time(NULL);
        long long reportAt=val(json13(required[FORMAT(@"reports/%@/%@.json",ident,today)]),@"updated");
        if(!saveJSON(@{@"commit":sha,@"verifiedAt":@(verified),@"updated":@(reportAt),@"files":@(required.count)},ghFile(@"verified.json")))return NO;
        self.verified=YES;
        self.message=FORMAT(@"备用已核对 %@",[whenText(verified) substringFromIndex:6]);
    }else self.message=@"待命 · 已检查其他设备";
    self.peers=[self readPeers:ident];
    if(!self.peers){self.message=@"接收失败 · 将重试";return NO;}
    return YES;
}
@end
