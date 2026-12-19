// Stable public category IDs. Never use a process name as a report key.
static NSArray<NSString*> *groupNames17(void){
    static NSArray *names; static dispatch_once_t once;
    dispatch_once(&once,^{names=@[@"Other", @"Antigravity",@"Codex",@"Claude",@"Chrome",@"Safari / WebKit",@"Other browsers",@"Docker / VM",@"VS Code",@"Xcode / Simulator",@"Node / Web",@"Python",@"Java / Gradle",@"Build tools",@"Local models",@"Media",@"WindowServer",@"Spotlight",@"Cloud sync",@"macOS services",@"MacQueue",@"Grok Build / Cursor",@"Other agents",@"Messaging",@"Language servers",@"Browser tests",@"Terminals",@"Databases",@"ChatGPT",@"Antigravity · Node",@"Antigravity · Python",@"Antigravity · Build / JVM",@"Codex · Node",@"Codex · Python",@"Codex · Build / JVM",@"Claude · Node",@"Claude · Python",@"Claude · Build / JVM"];});
    return names;
}
static NSString *groupTitle17(int n){
    static NSArray *zh;static dispatch_once_t once;
    dispatch_once(&once,^{zh=@[@"其他进程",@"Antigravity",@"Codex",@"Claude",@"Chrome",@"Safari / WebKit",@"其他浏览器",@"Docker / 虚拟机",@"VS Code",@"Xcode / 模拟器",@"Node / 网站服务",@"Python",@"Java / Gradle",@"构建工具",@"本地模型",@"音视频",@"WindowServer",@"Spotlight",@"云端同步",@"macOS 服务",@"MacQueue",@"Grok Build / Cursor",@"其他编程助手",@"通信应用",@"语言服务",@"自动化浏览器",@"终端",@"数据库",@"ChatGPT",@"Antigravity · Node",@"Antigravity · Python",@"Antigravity · 编译 / JVM",@"Codex · Node",@"Codex · Python",@"Codex · 编译 / JVM",@"Claude · Node",@"Claude · Python",@"Claude · 编译 / JVM"];});
    if(n<0||n>=groupNames17().count)n=0;
    return MQText(groupNames17()[n],zh[n]);
}
static int groupID17(NSString *s){
    NSString *n=s.lowercaseString;
    if([n hasPrefix:@"antigravity"]||[n isEqual:@"agy"]||[n hasPrefix:@"agy-desktop"])return 1;
    if([n isEqual:@"chatgpt"]||[n hasPrefix:@"chatgpt helper"])return 28;
    if([n isEqual:@"codex"]||[n hasPrefix:@"codex helper"]||[n hasPrefix:@"codex ("])return 2;
    if([n isEqual:@"claude"]||[n isEqual:@"claude-code"]||[n hasPrefix:@"claude helper"])return 3;
    if([n hasPrefix:@"google chrome"])return 4;
    if([n hasPrefix:@"safari"]||[n hasPrefix:@"com.apple.webkit"])return 5;
    if([n hasPrefix:@"firefox"]||[n hasPrefix:@"microsoft edge"]||[n hasPrefix:@"brave browser"]||[n hasPrefix:@"arc helper"]||[n isEqual:@"arc"]||[n hasPrefix:@"chromium"]||[n hasPrefix:@"zen browser"])return 6;
    if([n containsString:@"docker"]||[n containsString:@"virtualization"]||[n hasPrefix:@"qemu"]||[n hasPrefix:@"orbstack"]||[n hasPrefix:@"com.parallels"]||[n isEqual:@"vmm"])return 7;
    if([n isEqual:@"code"]||[n hasPrefix:@"code helper"]||[n isEqual:@"visual studio code"])return 8;
    if([n hasPrefix:@"xcode"]||[n containsString:@"simulator"]||[n hasPrefix:@"sourcekit"])return 9;
    if([@[@"node",@"nodejs",@"deno",@"bun",@"pnpm",@"yarn",@"npm",@"esbuild",@"next-server",@"vite",@"webpack",@"tsx"] containsObject:n])return 10;
    if([n hasPrefix:@"python"]||[n isEqual:@"uv"])return 11;
    if([n hasPrefix:@"java"]||[n hasPrefix:@"gradle"])return 12;
    if([n hasPrefix:@"clang"]||[n hasPrefix:@"swift"]||[@[@"go",@"cargo",@"rustc",@"ld",@"make",@"cmake",@"ninja",@"gcc"] containsObject:n])return 13;
    if([n hasPrefix:@"ollama"]||[n containsString:@"llama"]||[n hasPrefix:@"lm studio"]||[n hasPrefix:@"mlx"])return 14;
    if([n hasPrefix:@"ffmpeg"]||[n hasPrefix:@"final cut"]||[n hasPrefix:@"davinci"]||[n hasPrefix:@"adobe premiere"]||[n hasPrefix:@"blender"]||[n hasPrefix:@"vtencoder"])return 15;
    if([n isEqual:@"windowserver"])return 16;
    if([n hasPrefix:@"mdworker"]||[n hasPrefix:@"mds"]||[n containsString:@"spotlight"])return 17;
    if([@[@"bird",@"cloudd",@"fileproviderd",@"icloudphotosd"] containsObject:n]||[n hasPrefix:@"google drive"]||[n hasPrefix:@"onedrive"]||[n hasPrefix:@"dropbox"])return 18;
    if([n isEqual:@"macqueue"])return 20;
    if([n hasPrefix:@"cursor"]||[n hasPrefix:@"grok build"])return 21;
    if([@[@"opencode",@"muse",@"gemini",@"copilot",@"windsurf"] containsObject:n])return 22;
    if([n hasPrefix:@"slack"]||[n hasPrefix:@"wechat"]||[n hasPrefix:@"teams"]||[n hasPrefix:@"discord"]||[n hasPrefix:@"zoom.us"])return 23;
    if([n containsString:@"language_server"]||[n containsString:@"language-server"]||[n hasSuffix:@"-lsp"]||[n isEqual:@"gopls"])return 24;
    if([n hasPrefix:@"chromedriver"]||[n hasPrefix:@"playwright"]||[n containsString:@"headless"])return 25;
    if([@[@"terminal",@"iterm2",@"warp",@"ghostty",@"alacritty"] containsObject:n])return 26;
    if([n hasPrefix:@"postgres"]||[n hasPrefix:@"mysql"]||[n hasPrefix:@"redis-server"]||[n hasPrefix:@"mongod"])return 27;
    return 0;
}
// m = peak footprint with RSS fallback in MiB, c = peak permille of Mac CPU,
// q/u = same peaks during pressure with no tracked build, n = process count,
// f = fallback count, t = sample count (not seconds).
static NSDictionary *allowedGroups17(id input){
    NSMutableDictionary *groups=[NSMutableDictionary new];
    if(![input isKindOfClass:NSDictionary.class])return groups;
    for(int i=0;i<groupNames17().count;i++){
        NSString *key=@(i).stringValue;
        id r=input[key]; if(![r isKindOfClass:NSDictionary.class])continue;
        NSMutableDictionary *v=selectNumbers(r,@[@"m",@"c",@"n",@"f",@"busy",@"q",@"u",@"t",@"sum",@"hs",@"ht"]);
        if(v.count)groups[key]=v;
    }
    return groups;
}
static void rollup17(NSMutableDictionary *groups,NSDictionary *samples,BOOL hot,BOOL folding){
    for(NSString *key in samples){
        NSDictionary *s=samples[key];
        NSMutableDictionary *v=[groups[key] mutableCopy]?:[NSMutableDictionary new];
        for(NSString *f in @[@"m",@"c",@"n",@"f",@"busy",@"q",@"u"])if(val(s,f)>0)peak(v,f,val(s,f));
        if(hot){peak(v,@"q",val(s,@"m"));peak(v,@"u",val(s,@"c"));}
        plus(v,@"sum",folding?val(s,@"sum"):val(s,@"m"));
        if(hot||(folding&&val(s,@"ht"))){plus(v,@"hs",folding?val(s,@"hs"):val(s,@"m"));plus(v,@"ht",folding?val(s,@"ht"):1);}
        plus(v,@"t",folding?val(s,@"t"):1);
        groups[key]=v;
    }
}
static void table17(NSMutableString *html,NSDictionary *day){
    NSDictionary *cats=allowedGroups17(day[@"groups17"]);
    if(!cats.count)return;
    NSDictionary *tot=day[@"totals"];
    [html appendFormat:MQText(@"<h3>Resource peaks · %@</h3><p>Pressure without a tracked build %@ · Peak compressed %@ · Wired %@ · Review candidates %lld</p>",@"<h3>资源峰值 · %@</h3><p>没有受管构建时的高压时长 %@ · 压缩峰值 %@ · 有线内存峰值 %@ · 疑似残留最多 %lld 项</p>"),day[@"day"],duration(val(tot,@"quietHotSec")),memText(val(tot,@"compressedPeakMiB")),memText(val(tot,@"wiredPeakMiB")),val(tot,@"suspectPeak")];
    [html appendString:MQText(@"<div class='wrap'><table><tr><th>Group</th><th>Avg</th><th>Memory</th><th>CPU</th><th>Avg¹</th><th>Memory¹</th><th>CPU¹</th><th>Processes</th><th>Heavy</th></tr>",@"<div class='wrap'><table><tr><th>分类</th><th>平均</th><th>内存</th><th>CPU</th><th>高压平均¹</th><th>高压峰值¹</th><th>高压 CPU¹</th><th>进程数</th><th>高占用</th></tr>")];
    NSArray *ids=[cats.allKeys sortedArrayUsingComparator:^NSComparisonResult(NSString *a,NSString *b){
        for(NSString *k in @[@"q",@"m",@"u"]){NSComparisonResult c=[@(val(cats[b],k)) compare:@(val(cats[a],k))];if(c!=NSOrderedSame)return c;}return [a compare:b];
    }];
    for(NSString *k in ids){
        NSDictionary *g=cats[k];
        if(val(g,@"m")<16 && val(g,@"c")<10)continue;
        [html appendFormat:@"<tr><td>%@%@</td><td>%@</td><td>%@</td><td>%.1f%%</td><td>%@</td><td>%@</td><td>%@</td><td>%lld</td><td>%lld</td></tr>",groupTitle17(k.intValue),val(g,@"f")?@" *":@"",memText(val(g,@"sum")/MAX(1LL,val(g,@"t"))),memText(val(g,@"m")),val(g,@"c")/10.,memText(val(g,@"hs")/MAX(1LL,val(g,@"ht"))),memText(val(g,@"q")),g[@"q"]?FORMAT(@"%.1f%%",val(g,@"u")/10.):@"—",val(g,@"n"),val(g,@"busy")];
    }
    [html appendString:MQText(@"</table></div><p>¹ Warning, critical memory or CPU hold without a tracked heavy command. Includes other work. Averages use samples while present. Other columns peak independently. * Includes RSS estimates. Node, Python and build workers have separate rows where the host is known. Heavy counts sustained high-use processes. CPU is a share of the whole Mac. Names and PIDs stay on the source Mac.</p>",@"</table></div><p>¹ 内存告警或 CPU 暂缓期间，没有受管重命令运行的采样。其他任务仍可能活跃。平均值只取该分类存在时的样本，其余列独立取峰值，不可相加。* 含 RSS 估算。已归属的 Node、Python 和编译进程单独列出，不在宿主中重复计数。高占用为持续占用较高的进程数。CPU 按整机计算。进程名与 PID 只在来源设备显示。</p>")];
}
