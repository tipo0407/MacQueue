// A prediction describes peak physical footprint at arrival. Gate decisions
// have other inputs (slots, CPU, cooldown) and never define the truth label.
static NSArray *clients31(void){return @[@"google",@"codex",@"claude"];}
static NSArray *groups31(void){return @[@"google",@"codex",@"claude",@"googlePy"];}
static NSArray *fields31(void){
    return @[@"tp",@"tn",@"fp",@"fn",@"coldHeavy",@"coldLight",@"unmeasured",@"failed",@"ambiguous",@"rss",
        @"largeHit",@"largeMiss",@"largeCold",@"large4Hit",@"wait",@"budgetWait",@"absError",@"overReserve"];
}
static NSString *groupTitle31(NSString *k){
    if([k isEqual:@"googlePy"])return @"Antigravity · Python";
    return app18((int)[clients31() indexOfObject:k]);
}
static NSDictionary *safeAudit31(id raw){
    NSMutableDictionary *out=[NSMutableDictionary new];
    for(NSString *mode in @[@"shadow",@"live"]){
        NSDictionary *apps=Dict(Dict(raw)[mode]);NSMutableDictionary *ms=[NSMutableDictionary new];
        for(NSString *key in groups31()){
            NSDictionary *a=Dict(apps[key]);NSMutableDictionary *s=[NSMutableDictionary new];
            for(NSString *f in fields31()){
                long long x=val(a,f);
                if(x>0&&x<=([f isEqual:@"absError"]?100000000000LL:10000000LL))s[f]=@(x);
            }
            if(s.count)ms[key]=s;
        }
        if(ms.count)out[mode]=ms;
    }
    return out;
}
static NSString *class31(NSDictionary *row){
    if(!val(row,@"mode30"))return nil;
    long long phase=val(row,@"phase");
    if(phase==4)return @"failed";
    if(phase!=3)return nil;
    if(!val(row,@"scored30")||!val(row,@"peak")){
        if(val(row,@"ambiguous31"))return @"ambiguous";
        if(val(row,@"rss31"))return @"rss";
        return @"unmeasured";
    }
    BOOL actual=val(row,@"peak")>=384;
    long long predicted=val(row,@"estimate30");
    if(!predicted)return actual?@"coldHeavy":@"coldLight";
    return predicted>=384?(actual?@"tp":@"fp"):(actual?@"fn":@"tn");
}
static NSString *classTitle31(NSString *f){
    if(!f)return @"";
    return @{@"tp":MQText(@"Heavy hit",@"命中重任务"),@"tn":MQText(@"Light hit",@"命中轻任务"),
      @"fp":MQText(@"False positive",@"误判为重任务"),@"fn":MQText(@"False negative",@"漏判重任务"),
      @"coldHeavy":MQText(@"Heavy · no forecast",@"重任务未覆盖"),@"coldLight":MQText(@"Light · no forecast",@"轻任务未覆盖"),
      @"unmeasured":MQText(@"Insufficient samples",@"采样不足"),@"ambiguous":MQText(@"Ambiguous match",@"归属冲突"),
      @"rss":MQText(@"RSS only",@"仅 RSS 估算"),@"failed":MQText(@"Error signal",@"错误信号")}[f]?:@"";
}
// One entry per terminal call, even when Tasks is reordered or scanned again.
// The bounded receipt set is in RAM. The app changes scope on restart.
static BOOL accumulate31(NSMutableDictionary *day,NSMutableDictionary *receipts,NSDictionary *r,NSDictionary *ctl,double t){
    if(!val(ctl,@"predict30")||!track21(ctl)||!val(ctl,@"collect")||![ctl[@"scope20"] isEqual:r[@"scoreScope31"]])return NO;
    for(NSString *key in receipts.allKeys)if(t-number(receipts[key])>90)[receipts removeObjectForKey:key];
    BOOL changed=NO;
    for(NSDictionary *a in r[@"tasks20"]){
        long long ix=val(a,@"app"),seq=val(a,@"id"),at=val(a,@"at"),mode=val(a,@"mode30");
        if(ix>2||!seq||!at||!mode||mode>2||t-at>30||t-at< -1)continue;
        NSString *client=clients31()[ix];
        if(val(Dict(ctl[@"links"]),client)!=1)continue;
        NSString *f=class31(a);if(!f)continue;
        NSString *receipt=FORMAT(@"%@/%lld",ctl[@"scope20"],seq);
        if(receipts[receipt])continue;
        receipts[receipt]=@(t);changed=YES;
        NSString *m=mode==1?@"shadow":@"live";
        NSMutableDictionary *apps=[Dict(day[m]) mutableCopy];
        BOOL py=ix==0&&val(a,@"kind")>=1&&val(a,@"kind")<=6;
        for(NSString *k in py?@[client,@"googlePy"]:@[client]){
            NSMutableDictionary *z=[Dict(apps[k]) mutableCopy];
            plus(z,f,1);
            long long estimate=val(a,@"estimate30"),peakM=val(a,@"peak");
            if(val(a,@"phase")==3&&val(a,@"scored30")&&peakM){
                if(peakM>=4096){
                    plus(z,!estimate?@"largeCold":estimate<384?@"largeMiss":@"largeHit",1);
                    if(estimate>=4096)plus(z,@"large4Hit",1);
                }
                if(estimate){
                    plus(z,@"absError",llabs(peakM-estimate));
                    if(peakM>val(a,@"reserve30"))plus(z,@"overReserve",1);
                }
                if(val(a,@"reason30"))plus(z,@"wait",1);
                if(val(a,@"reason30")==1)plus(z,@"budgetWait",1);
            }
            apps[k]=z;
        }
        day[m]=apps;
    }
    return changed;
}
static long long tested31(NSDictionary *a){return val(a,@"tp")+val(a,@"tn")+val(a,@"fp")+val(a,@"fn");}
static long long valid31(NSDictionary *a){return tested31(a)+val(a,@"coldHeavy")+val(a,@"coldLight");}
static long long heavy31(NSDictionary *a){return val(a,@"tp")+val(a,@"fn")+val(a,@"coldHeavy");}
static long long invalid31(NSDictionary *a){return val(a,@"failed")+val(a,@"ambiguous")+val(a,@"unmeasured")+val(a,@"rss");}
static NSString *ratio31(long long n,long long den){
    if(!den||n>den)return @"—";
    return FORMAT(@"%lld/%lld (%.1f%%)",n,den,100.*n/den);
}
static NSDictionary *total31(NSDictionary *apps){
    NSMutableDictionary *z=[NSMutableDictionary new];
    for(NSString *k in clients31())for(NSString *f in fields31())plus(z,f,val(apps[k],f));
    return z;
}
static NSDictionary *sumDays31(NSArray *days){
    NSMutableDictionary *res=[NSMutableDictionary new];
    for(NSDictionary *day in days){
        NSDictionary *clean=safeAudit31(day[@"audit31"]);
        for(NSString *m in clean){
            NSMutableDictionary *apps=res[m]?:[NSMutableDictionary new];
            for(NSString *k in clean[m]){
                NSMutableDictionary *z=apps[k]?:[NSMutableDictionary new];
                for(NSString *f in fields31())plus(z,f,val(clean[m][k],f));
                apps[k]=z;
            }
            res[m]=apps;
        }
    }
    return res;
}
static NSString *line31(NSDictionary *z){
    return FORMAT(MQText(@"Coverage %@   ·   Heavy caught %@   ·   False + %lld / − %lld",@"预测覆盖 %@   ·   重任务命中 %@   ·   误判 %lld   ·   漏判 %lld"),
           ratio31(tested31(z),valid31(z)),ratio31(val(z,@"tp"),heavy31(z)),val(z,@"fp"),val(z,@"fn"));
}
static void renderAudit31(NSMutableString *h,NSDictionary *audit){
    if(!audit.count)return;
    for(NSString *m in @[@"shadow",@"live"]){
        NSDictionary *apps=audit[m];if(!apps.count)continue;
        [h appendFormat:@"<h3>%@ · %@</h3><p><b>%@</b></p>",MQText(@"Prediction quality",@"预测质量"),[m isEqual:@"shadow"]?MQText(@"Shadow Mode",@"影子模式"):MQText(@"Scheduling",@"自动调度"),line31(total31(apps))];
        [h appendString:MQText(@"<div class='wrap'><table><tr><th>App</th><th>Coverage</th><th>Heavy caught</th><th>False positive</th><th>False negative</th><th>Heavy, no estimate</th><th>Excluded</th><th>Mean |error|</th></tr>",@"<div class='wrap'><table><tr><th>应用</th><th>预测覆盖</th><th>重任务命中</th><th>误判率</th><th>漏判率</th><th>重任务未覆盖</th><th>未计分</th><th>平均绝对误差</th></tr>")];
        for(NSString *k in groups31()){
            NSDictionary *a=apps[k];if(!a.count)continue;
            [h appendFormat:@"<tr><td>%@</td><td>%@</td><td>%@</td><td>%@</td><td>%@</td><td>%lld</td><td>%lld</td><td>%@</td></tr>",groupTitle31(k),ratio31(tested31(a),valid31(a)),ratio31(val(a,@"tp"),heavy31(a)),ratio31(val(a,@"fp"),val(a,@"fp")+val(a,@"tn")),ratio31(val(a,@"fn"),val(a,@"fn")+val(a,@"tp")),val(a,@"coldHeavy"),invalid31(a),tested31(a)?FORMAT(@"%.1f MiB",(double)val(a,@"absError")/tested31(a)):@"—"];
        }
        [h appendString:@"</table></div>"];
        for(NSString *k in groups31()){
            NSDictionary *a=apps[k];if(!a.count)continue;
            long long big=val(a,@"largeHit")+val(a,@"largeMiss")+val(a,@"largeCold");
            if(big||[k isEqual:@"googlePy"])[h appendFormat:MQText(@"<p><b>%@</b> · ≥4 GiB measured %lld · Flagged heavy %lld · Predicted ≥4 GiB %lld · Misses %lld · No forecast %lld</p>",@"<p><b>%@</b> · 实测 ≥4 GiB 共 %lld 项 · 提前识别为重任务 %lld · 预测也达到 4 GiB 的有 %lld 项 · 漏判 %lld · 未覆盖 %lld</p>"),groupTitle31(k),big,val(a,@"largeHit"),val(a,@"large4Hit"),val(a,@"largeMiss"),val(a,@"largeCold")];
        }
        NSDictionary *z=total31(apps);
        [h appendFormat:MQText(@"<p>Excluded · Under-sampled %lld · Ambiguous %lld · RSS %lld · Error %lld. Over reserve %lld. Budget waits %lld of %lld waits among measured calls.</p>",@"<p>未计分 · 采样不足 %lld · 归属冲突 %lld · RSS 估算 %lld · 失败 %lld。超预留 %lld 次。有效观测中因预测预算等待 %lld 次，共建议或实际等待 %lld 次。</p>"),val(z,@"unmeasured"),val(z,@"ambiguous"),val(z,@"rss"),val(z,@"failed"),val(z,@"overReserve"),val(z,@"budgetWait"),val(z,@"wait")];
    }
    [h appendString:MQText(@"<p>Heavy means a sampled peak of at least 384 MiB. Coverage counts prior predictions among valid measurements. Heavy caught includes cold starts in the denominator. Error rates use only predictions, grouped by observed light or heavy. No denominator is shown as —. Python is a subset. CPU or slot delays do not establish prediction errors.</p>",@"<p>以采样峰值 384 MiB 为重任务分界。覆盖率为有预测的有效观测占比。重任务命中以所有实测重任务为分母，含未覆盖。误判率与漏判率只看已有预测的任务，分别以实测轻任务和重任务为分母。无分母显示 —。Python 为子集，合计不重复。CPU 或名额等待不等于误判。</p>")];
}
