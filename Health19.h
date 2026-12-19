// Fixed numeric report fields. Activity digests and process identities stay local.
enum { MQUnknown19, MQActive19, MQSettling19, MQIdle19, MQExpired19, MQQueue19, MQOff19 };
static NSString *activityName19(long long state){
    if(state==MQActive19)return MQText(@"Active or unfinished",@"有会话未结束");
    if(state==MQSettling19)return MQText(@"Waiting 30s after activity",@"等待静置 30 秒");
    if(state==MQIdle19)return MQText(@"Observed sessions idle",@"已观察会话均空闲");
    if(state==MQExpired19)return MQText(@"Idle evidence expired",@"空闲证据已过期");
    if(state==MQQueue19)return MQText(@"Queued or running",@"有任务排队或运行");
    if(state==MQOff19)return MQText(@"Tracking off",@"跟踪未开启");
    return MQText(@"Idle not confirmed",@"空闲未确认");
}
static NSDictionary *safeHealth19(id raw){
    if(![raw isKindOfClass:NSDictionary.class]||!val(raw,@"at")||val(raw,@"at")>4102444800LL)return @{};
    return selectNumbers(raw,@[@"at",@"state",@"seen",@"idle",@"ag",@"ls",@"large",@"threshold"]);
}
static NSDictionary *safeRestart19(id raw){
    if(![raw isKindOfClass:NSDictionary.class]||!val(raw,@"at")||val(raw,@"at")>4102444800LL||!val(raw,@"before")||!val(raw,@"after"))return @{};
    return selectNumbers(raw,@[@"at",@"before",@"after",@"ls0",@"ls1",@"free0",@"free1",@"swap0",@"swap1",@"assisted"]);
}
static NSString *change19(long long m){
    return !m?@"0 MiB":FORMAT(@"%@%@",m<0?@"−":@"+",memText(llabs(m)));
}
static NSString *recoveryNote19(NSDictionary *d){
    return FORMAT(MQText(@"Footprint %@ → %@ (%@)  ·  Available est. %@  ·  Swap %@",@"足迹 %@ → %@（%@） · 可用估算 %@ · 交换空间 %@"),
        memText(val(d,@"before")),memText(val(d,@"after")),change19(val(d,@"after")-val(d,@"before")),
        change19(val(d,@"free1")-val(d,@"free0")),change19(val(d,@"swap1")-val(d,@"swap0")));
}
static void renderHealth19(NSMutableString *h,NSDictionary *day){
    NSDictionary *r=safeHealth19(day[@"health19"]),*d=safeRestart19(day[@"restart19"]);
    if(r.count){
        [h appendFormat:MQText(@"<h3>Antigravity · %@</h3><p>%@ · %lld of %lld observed sessions idle · Footprint %@ · Language server %@</p><p>All three apps · %lld processes at or above %@ for five minutes</p>",@"<h3>Antigravity · %@</h3><p>%@ · 已观察会话中 %lld / %lld 空闲 · 足迹 %@ · 语言服务器 %@</p><p>三个应用合计 %lld 个进程连续 5 分钟达到 %@</p>"),
        whenText(val(r,@"at")),activityName19(val(r,@"state")),val(r,@"idle"),val(r,@"seen"),memText(val(r,@"ag")),memText(val(r,@"ls")),val(r,@"large"),memText(val(r,@"threshold"))];
    }
    if(d.count)[h appendFormat:MQText(@"<p>Last Antigravity relaunch · %@ · %@<br>Language server %@ → %@. Other apps can affect system readings.</p>",@"<p>最近一次 Antigravity 重启 · %@ · %@<br>语言服务器 %@ → %@。系统读数也受其他应用影响。</p>"),
        whenText(val(d,@"at")),recoveryNote19(d),memText(val(d,@"ls0")),memText(val(d,@"ls1"))];
}
