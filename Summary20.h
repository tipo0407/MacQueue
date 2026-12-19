// No filenames, raw IDs or user-defined keys on either sync channel.
static NSString *kind20(long long k){
    NSArray *a=@[MQText(@"Shell",@"命令行"),MQText(@"Python script",@"Python 脚本"),MQText(@"Python inline",@"Python 内联"),
       MQText(@"Python tests",@"Python 测试"),MQText(@"Python training",@"Python 训练"),MQText(@"Python render",@"Python 渲染"),
       MQText(@"Python data",@"Python 数据处理"),MQText(@"Build",@"构建"),MQText(@"Subagent",@"启动子助手"),
       MQText(@"Browser test",@"浏览器测试"),MQText(@"Dev server",@"开发服务"),MQText(@"Tests",@"测试"),@"Node / Web"];
    return k>=0&&k<a.count?a[k]:@"—";
}
static NSString *phase20(long long k){
    NSArray *a=@[MQText(@"Unknown",@"未归属"),MQText(@"Queued",@"排队中"),MQText(@"Released",@"已放行"),
        MQText(@"Returned",@"已回传"),MQText(@"Error signal",@"错误信号"),MQText(@"Not run",@"未放行"),MQText(@"Unconfirmed",@"未确认")];
    return k>=0&&k<a.count?a[k]:@"—";
}
static BOOL track21(NSDictionary *c){return c[@"track21"]?val(c,@"track21")>0:val(c,@"on")&&val(c,@"collect");}
static BOOL monitor21(NSDictionary *c){return !c[@"monitor21"]||val(c,@"monitor21")>0;}
// 0 not configured, 1 disabled, 2 configured, 3/4 client/desktop pre,
// 5/6 client/desktop paired, 7 stale, 8 legacy history disabled, 9 tracking disabled.
static NSString *link20(long long k){
    NSArray *a=@[MQText(@"Not connected",@"未接入"),MQText(@"Scheduling off",@"调度已关"),MQText(@"Awaiting call",@"待真实调用"),
      MQText(@"Client · pre only",@"客户端 · 有前置回调"),MQText(@"Desktop · pre only",@"桌面端 · 有前置回调"),
      MQText(@"Client · paired",@"客户端 · 已配对"),MQText(@"Desktop · paired",@"桌面端 · 已配对"),MQText(@"Last call >15m",@"回调已超 15 分钟"),MQText(@"Recording off",@"记录已关"),MQText(@"Tracking off",@"追踪已关")];
    return k>=0&&k<a.count?a[k]:@"—";
}
static NSDictionary *safe20(id raw){
    NSDictionary *d=Dict(raw);
    if(!val(d,@"at")||val(d,@"at")>4102444800LL)return @{};
    NSMutableDictionary *s=selectNumbers(d,@[@"at",@"unknown",@"ambiguous",@"pyUnknown",@"pyPeak",@"pyMatched"]);
    for(NSString *k in @[@"monitor21",@"track21",@"schedule21"])if([d[k] isKindOfClass:NSNumber.class]&&val(d,k)<=1)s[k]=@(val(d,k));
    if(val(d,@"mode30")>=1&&val(d,@"mode30")<=2){
        s[@"mode30"]=@(val(d,@"mode30"));
        for(NSString *k in @[@"sim30",@"would30",@"queued30",@"budgetWait30",@"known30",@"observed30",@"tested30",@"over30",@"absErr30"])
            if([d[k] isKindOfClass:NSNumber.class]&&val(d,k)<=([k isEqual:@"absErr30"]?300000000:256))s[k]=@(val(d,k));
    }
    for(NSString *p in families())if(val(d,p)<=9)s[p]=@(val(d,p));
    NSMutableArray *a=[NSMutableArray new];
    if([d[@"top"] isKindOfClass:NSArray.class])for(id item in d[@"top"]){
        NSDictionary *r=Dict(item);
        if(!val(r,@"id")||!val(r,@"agent")||val(r,@"app")>2||val(r,@"kind")>12||val(r,@"phase")>6||val(r,@"lane")>2)continue;
        [a addObject:selectNumbers(r,@[@"id",@"agent",@"group",@"app",@"kind",@"phase",@"lane",@"m",@"py",@"n",@"at",@"cpu"])];
        if(a.count>=6)break;
    }
    if(a.count)s[@"top"]=a;return s;
}
static NSDictionary *combine20(NSDictionary *a,NSDictionary *b){
    if(!b.count)return a?:@{};
    NSMutableDictionary *s=[b mutableCopy],*map=[NSMutableDictionary new];
    for(NSString *f in @[@"unknown",@"ambiguous",@"pyUnknown",@"pyPeak",@"pyMatched"])peak(s,f,val(a,f));
    for(NSDictionary *src in @[a?:@{},b])for(NSDictionary *r in src[@"top"]){
        NSString *k=FORMAT(@"%@-%@-%@",r[@"app"],r[@"agent"],r[@"id"]);
        NSDictionary *prev=map[k];NSMutableDictionary *v=[r mutableCopy];
        for(NSString *f in @[@"m",@"py",@"n",@"cpu"])peak(v,f,val(prev,f));
        map[k]=v;
    }
    NSArray *top=[map.allValues sortedArrayUsingDescriptors:@[[NSSortDescriptor sortDescriptorWithKey:@"m" ascending:NO],[NSSortDescriptor sortDescriptorWithKey:@"at" ascending:NO]]];
    s[@"top"]=[top subarrayWithRange:NSMakeRange(0,MIN(top.count,6))];
    return safe20(s);
}
static void render20(NSMutableString *h,NSDictionary *day){
    NSDictionary *s=safe20(day[@"tasks20"]);if(!s.count)return;
    [h appendFormat:MQText(@"<h3>Task evidence · last check %@</h3><p>Antigravity %@ · Codex %@ · Claude %@</p>",@"<h3>任务与接入 · 最近检查 %@</h3><p>Antigravity %@ · Codex %@ · Claude %@</p>"),whenText(val(s,@"at")),link20(val(s,@"google")),link20(val(s,@"codex")),link20(val(s,@"claude"))];
    if(val(s,@"mode30")){
        [h appendFormat:MQText(@"<p>Latest task window · %lld measured · %lld predicted · Shadow %lld would wait out of %lld · %lld budget holds</p>",@"<p>最近任务窗口 · 实测 %lld 项 · 预测 %lld 项 · 影子模式建议等待 %lld / %lld 项 · 预算不足 %lld 项</p>"),val(s,@"observed30"),val(s,@"known30"),val(s,@"would30"),val(s,@"sim30"),val(s,@"budgetWait30")];
        if(val(s,@"tested30"))[h appendFormat:MQText(@"<p>%lld paired estimates · Mean absolute error %.0f MiB · %lld over reserve</p>",@"<p>%lld 项预测可核对 · 平均绝对误差 %.0f MiB · 超预留 %lld 次</p>"),val(s,@"tested30"),(double)val(s,@"absErr30")/val(s,@"tested30"),val(s,@"over30")];
    }
    if(s[@"track21"]){
        NSString *on=MQText(@"On",@"开"),*off=MQText(@"Off",@"关");
        [h appendFormat:MQText(@"<p>Latest settings · Resources %@ · Task tracking %@ · Scheduling %@</p>",@"<p>最近设置 · 资源监测 %@ · 任务追踪 %@ · 自动调度 %@</p>"),val(s,@"monitor21")?on:off,val(s,@"track21")?on:off,val(s,@"schedule21")?on:off];
    }
    [h appendFormat:MQText(@"<p>Antigravity Python · peak %@ · inferred %@ · unresolved %@. Peaks are independent.</p>",@"<p>Antigravity 的 Python 峰值 %@ · 推断归属 %@ · 无法归属 %@。各峰值独立，不能相加。</p>"),memText(val(s,@"pyPeak")),memText(val(s,@"pyMatched")),memText(val(s,@"pyUnknown"))];
    if(![s[@"top"] count])return;
    [h appendString:MQText(@"<p>Sampled task peaks. A paired callback confirms a return, not success. Process attribution is inferred. Numbers are local aliases.</p><table><tr><th>App · agent / task</th><th>Category</th><th>Peak</th><th>Python</th><th>Last signal</th></tr>",@"<p>任务采样峰值。配对只确认回传，不代表成功。进程归属为推断，编号为本机别名。</p><table><tr><th>应用 · 助手 / 任务</th><th>类别</th><th>峰值</th><th>Python</th><th>末次信号</th></tr>")];
    for(NSDictionary *v in s[@"top"])[h appendFormat:@"<tr><td>%@ · A%lld / T%lld</td><td>%@</td><td>%@</td><td>%@</td><td>%@</td></tr>",app18((int)val(v,@"app")),val(v,@"agent"),val(v,@"id"),kind20(val(v,@"kind")),val(v,@"m")?memText(val(v,@"m")):@"—",val(v,@"py")?memText(val(v,@"py")):@"—",phase20(val(v,@"phase"))];
    [h appendString:@"</table>"];
}
