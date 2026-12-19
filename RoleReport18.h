static void renderRoles18(NSMutableString *html,NSDictionary *day){
    NSDictionary *list=allow18(day[@"roles18"]);
    if(!list.count)return;
    NSDictionary *last=Dict(day[@"last18"]);
    [html appendFormat:MQText(@"<h3>Inside apps · %@</h3><p>Latest sample %@ · Low activity %lld · Growth warnings %lld · Eligible for local review %lld</p>",@"<h3>应用内部 · %@</h3><p>最近采样 %@ · 长期低活动 %lld 项 · 增长预警 %lld 项 · 可在本机确认退出 %lld 项</p>"),day[@"day"],val(last,@"at")?whenText(val(last,@"at")):@"—",val(last,@"i"),val(last,@"l"),val(last,@"e")];
    [html appendString:MQText(@"<div class='wrap'><table><tr><th>App · Role</th><th>Avg footprint</th><th>Pressure¹</th><th>Peak</th><th>Largest process</th><th>Peak RSS</th><th>Count</th><th>Idle</th><th>High ≥5m</th><th>Growth</th><th>10 min ↑</th><th>Eligible</th></tr>",@"<div class='wrap'><table><tr><th>应用 · 角色</th><th>平均足迹</th><th>高压均值¹</th><th>峰值</th><th>单进程最大</th><th>驻留峰值</th><th>进程数</th><th>低活动</th><th>高占用≥5分</th><th>增长预警</th><th>10 分钟增幅</th><th>可复核</th></tr>")];
    NSArray *ordered=[list.allKeys sortedArrayUsingComparator:^NSComparisonResult(NSString *a,NSString *b){
        double av=number(list[a][@"s"])/MAX(1.,number(list[a][@"t"])),bv=number(list[b][@"s"])/MAX(1.,number(list[b][@"t"]));
        return [@(bv) compare:@(av)];
    }];
    for(NSString *k in ordered){
        NSDictionary *v=list[k];
        NSString *lastDelta=val(v,@"d")?FORMAT(@"+%@",memText(val(v,@"d"))):@"—";
        [html appendFormat:@"<tr><td>%@%@</td><td>%@</td><td>%@</td><td>%@</td><td>%@</td><td>%@</td><td>%lld</td><td>%lld</td><td>%lld</td><td class='%@'>%lld</td><td>%@</td><td>%lld</td></tr>",
         roleTitle18(k.intValue),val(v,@"f")?@" *":@"",memText(val(v,@"s")/MAX(1LL,val(v,@"t"))),memText(val(v,@"hs")/MAX(1LL,val(v,@"ht"))),
         memText(val(v,@"m")),memText(val(v,@"one")),memText(val(v,@"r")),val(v,@"n"),val(v,@"i"),val(v,@"a"),val(v,@"l")?@"warn":@"",val(v,@"l"),lastDelta,val(v,@"e")];
    }
    [html appendString:MQText(@"</table></div><p>¹ Average during a memory warning or CPU hold without a managed build. Averages cover samples where the role was seen. Other columns show independent daily peaks. The 10-minute increase refers to one process. Footprint includes compressed memory. RSS can double-count shared pages. * includes RSS estimates. These are alternative views of the groups below. Growth may be legitimate. Only an eligible detached tool can be reviewed on its own Mac.</p>",@"</table></div><p>¹ 无受管构建时，内存告警或 CPU 暂缓期间的平均足迹。均值仅统计角色出现时的样本，其余列分别取当天峰值。10 分钟增幅为单进程数值。足迹含压缩内存，驻留内存可能重复计入共享页。* 含驻留估算。此表与下方分组不可相加。增长可能来自正常工作，仅符合条件的脱离工具可在来源设备上逐项复核。</p>")];
}
static NSDictionary *last18(id input){
    if(![input isKindOfClass:NSDictionary.class]||!val(input,@"at")||val(input,@"at")>4102444800LL)return @{};
    return selectNumbers(input,@[@"at",@"e",@"i",@"l"]);
}
