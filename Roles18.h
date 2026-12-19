// Public schema. Each process maps to a single fixed app / role pair.
// The labels are local. Raw process names, executable paths and PIDs are never report keys.
enum { MQMain18, MQRender18, MQGPU18, MQLanguage18, MQExtension18, MQBridge18, MQNode18, MQPython18,
       MQBuild18, MQHelper18, MQShell18, MQBrowser18, MQWorker18, MQOther18, MQDetached18, MQRoleCount18 };
static NSString *app18(int app){
    return app>=0&&app<3?@[@"Antigravity",@"Codex",@"Claude"][app]:@"—";
}
static NSString *role18(int k){
    if(k<0||k>=MQRoleCount18)return @"—";
    static NSArray *en,*zh;static dispatch_once_t once;
    dispatch_once(&once,^{
        en=@[@"Main process",@"Renderer",@"GPU helper",@"Language server",@"Plug-in helper",@"Desktop bridge",@"Node / Web",@"Python",@"Build / JVM",@"Helper",@"Shell",@"Browser tool",@"Server helper",@"Other child",@"Detached tool"];
        zh=@[@"主进程",@"渲染进程",@"GPU 辅助进程",@"语言服务器",@"插件辅助进程",@"桌面桥接服务",@"Node / Web",@"Python",@"编译 / JVM",@"辅助进程",@"命令行外壳",@"浏览器工具",@"语言服务子进程",@"其他子进程",@"脱离的工具"];
    });
    return MQText(en[k],zh[k]);
}
static NSString *roleTitle18(int code){
    if(code<0||code>=3*MQRoleCount18)return @"—";
    return FORMAT(@"%@ · %@",app18(code/MQRoleCount18),role18(code%MQRoleCount18));
}
static NSDictionary *allow18(id raw){
    NSMutableDictionary *out=[NSMutableDictionary new];
    if(![raw isKindOfClass:NSDictionary.class])return out;
    for(int i=0;i<3*MQRoleCount18;i++){
        NSString *k=@(i).stringValue;NSDictionary *v=raw[k];if(![v isKindOfClass:NSDictionary.class])continue;
        NSDictionary *a=selectNumbers(v,@[@"t",@"s",@"m",@"one",@"r",@"c",@"n",@"i",@"im",@"is",@"l",@"d",@"e",@"f",@"a",@"as",@"ht",@"hs"]);
        if(a.count)out[k]=a;
    }
    return out;
}
static void merge18(NSMutableDictionary *all,NSDictionary *entries,BOOL hot,BOOL foldDay){
    for(NSString *k in entries){
        NSDictionary *p=entries[k];NSMutableDictionary *o=[all[k] mutableCopy]?:[NSMutableDictionary new];
        for(NSString *f in @[@"m",@"one",@"r",@"c",@"n",@"i",@"im",@"is",@"l",@"d",@"e",@"f",@"a",@"as"])
            if(val(p,f)>0)peak(o,f,val(p,f));
        plus(o,@"t",foldDay?val(p,@"t"):1);plus(o,@"s",foldDay?val(p,@"s"):val(p,@"m"));
        if(hot||(foldDay&&val(p,@"ht"))){plus(o,@"ht",foldDay?val(p,@"ht"):1);plus(o,@"hs",foldDay?val(p,@"hs"):val(p,@"m"));}
        all[k]=o;
    }
}
