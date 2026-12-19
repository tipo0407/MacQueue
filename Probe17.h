#import <sys/resource.h>
#import <sys/fcntl.h>
#import <signal.h>
// Never inspect argv, environment, file paths or file contents.
static NSDictionary *readProcess17(pid_t pid){
    struct proc_taskallinfo r={};
    if(pid<=1 || proc_pidinfo(pid,PROC_PIDTASKALLINFO,0,&r,sizeof r)!=sizeof r)return nil;
    struct proc_bsdinfo b=r.pbsd;
    if(b.pbi_pid!=pid||!b.pbi_start_tvsec||b.pbi_status==SZOMB)return nil;
    NSString *name=S(b.pbi_name[0]?b.pbi_name:b.pbi_comm);
    if(!name.length)return nil;
    long long born=(long long)b.pbi_start_tvsec*1000000+b.pbi_start_tvusec;
    struct rusage_info_v4 ru={};
    BOOL good=proc_pid_rusage(pid,RUSAGE_INFO_V4,(rusage_info_t *)&ru)==0;
    BOOL owned=getuid()!=0&&b.pbi_uid==getuid()&&b.pbi_ruid==getuid()&&b.pbi_svuid==getuid();
    BOOL fp=good&&ru.ri_phys_footprint;
    unsigned long long size=fp?ru.ri_phys_footprint:r.ptinfo.pti_resident_size;
    BOOL bundledLanguage=NO;
    if(owned&&[name.lowercaseString hasPrefix:@"language_server"]){
        char exe[PROC_PIDPATHINFO_MAXSIZE]={};
        if(proc_pidpath(pid,exe,sizeof exe)>0)bundledLanguage=strstr(exe,"/Antigravity.app/Contents/")!=NULL;
    }
    return @{@"resident18":@((r.ptinfo.pti_resident_size+524288)>>20),@"agLanguage18":@(bundledLanguage),@"pid":@(pid),@"uid":@(b.pbi_uid),@"own":@(owned),@"tty":@((b.pbi_flags&PROC_FLAG_CTTY)!=0),
        @"name":name,@"parent":@(b.pbi_ppid),@"start":@(born),@"mem":@((size+524288)>>20),@"bytes":@(size),
        @"ticks":@(r.ptinfo.pti_total_user+r.ptinfo.pti_total_system),@"rss":@(!fp),@"ioValid":@(good),
        @"io":@(ru.ri_diskio_bytesread+ru.ri_diskio_byteswritten),@"birth":@(ru.ri_proc_start_abstime)};
}
// ps can expose system RSS and smoothed CPU for PIDs whose Mach data are
// restricted. Fixed columns only. Never join these approximate rows to ancestry.
static void systemRows17(NSMutableDictionary *out,NSSet *unknown,int *skipped){
    if(!unknown.count)return;
    NSTask *task=[NSTask new];NSPipe *pipe=[NSPipe pipe];
    task.executableURL=[NSURL fileURLWithPath:@"/bin/ps"];
    task.arguments=@[@"-axo",@"pid=,rss=,%cpu=,ucomm="];task.environment=@{@"LC_ALL":@"C"};
    task.standardOutput=pipe;task.standardError=NSFileHandle.fileHandleWithNullDevice;
    if(![task launchAndReturnError:NULL])return;
    NSData *bytes=pipe.fileHandleForReading.readDataToEndOfFile;
    [task waitUntilExit];if(task.terminationStatus!=0)return;
    NSString *raw=[[NSString alloc]initWithData:bytes encoding:NSISOLatin1StringEncoding];
    double cores=MAX(1,NSProcessInfo.processInfo.activeProcessorCount);
    for(NSString *line in [raw componentsSeparatedByString:@"\n"]){
        NSScanner *s=[NSScanner scannerWithString:line];int pid;long long kb;double cpu;
        if(![s scanInt:&pid]||![unknown containsObject:@(pid)]||![s scanLongLong:&kb]||kb<0||![s scanDouble:&cpu]||!isfinite(cpu)||cpu<0)continue;
        NSString *name=[[line substringFromIndex:s.scanLocation] stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
        if(!name.length)continue;
        out[@(pid)]=@{@"pid":@(pid),@"name":name,@"own":@NO,@"rss":@YES,@"parent":@0,@"uid":@(-1),
            @"mem":@((kb+512)/1024),@"bytes":@(kb*1024),@"estimate":@(MIN(100.,cpu/cores))};
        (*skipped)--;
    }
}
static NSDictionary *all17(int *skipped){
    int cap=proc_listpids(PROC_ALL_PIDS,0,NULL,0);
    if(cap<=0||cap>4000000)return nil;
    cap+=4096;pid_t *list=calloc(1,cap);if(!list)return nil;
    int count=proc_listpids(PROC_ALL_PIDS,0,list,cap)/(int)sizeof(pid_t);
    NSMutableDictionary *out=[NSMutableDictionary new];
    NSMutableSet *unknown=[NSMutableSet new];
    for(int i=0;i<count;i++){@autoreleasepool{
        if(list[i]<=1)continue;
        NSDictionary *p=readProcess17(list[i]);
        if(p)out[@(list[i])]=p;
        else if(skipped){[unknown addObject:@(list[i])];(*skipped)++;}
    }}
    free(list);if(skipped)systemRows17(out,unknown,skipped);return out.count?out:nil;
}
static NSDictionary *snapshot15(void){return all17(NULL);}
static BOOL same17(NSDictionary *a,NSDictionary *b){
    if(![a[@"start"] isEqual:b[@"start"]]||![a[@"name"] isEqual:b[@"name"]])return NO;
    if(a[@"pid"]&&b[@"pid"]&&![a[@"pid"] isEqual:b[@"pid"]])return NO;
    for(NSString *k in @[@"uid",@"birth"])if((a[k]||b[k])&&![a[k] isEqual:b[k]])return NO;
    return YES;
}
static BOOL quiet17(NSDictionary *a,NSDictionary *b,double dt){
    if(![a[@"ioValid"] boolValue]||![b[@"ioValid"] boolValue]||![a[@"io"] isEqual:b[@"io"]]||dt<0||dt>10)return NO;
    double cpu=(number(b[@"ticks"])-number(a[@"ticks"]))*nanosPerTick15();
    return cpu>=0&&cpu<=MAX(1.,dt)*1000000.&&fabs(number(a[@"bytes"])-number(b[@"bytes"]))<1048576;
}
// Deny insufficient evidence. Any pipe, socket, terminal, event stream,
// writable file, unknown FD or inspection failure keeps the process protected.
static NSString *guard17(NSDictionary *r){
    int pid=[r[@"pid"] intValue];
    if(pid<=1||pid==getpid()||![r[@"own"] boolValue]||![r[@"birth"] unsignedLongLongValue]||[r[@"parent"] intValue]!=1||[r[@"tty"] boolValue]||[r[@"rss"] boolValue]||
       !matches([r[@"name"] lowercaseString],@"^(node|deno|bun|esbuild|python[0-9.]*|chromedriver|tsx|vite|webpack|rustc|swiftc|clang[+]*)$"))
        return MQText(@"Protected process or terminal",@"受保护的进程或终端");
    pid_t children[16]={};
    if(proc_listchildpids(pid,children,sizeof children)!=0)return MQText(@"Child process or unreadable tree",@"有子进程或无法核对关系");
    struct proc_fdinfo fds[256]={};
    int size=proc_pidinfo(pid,PROC_PIDLISTFDS,0,fds,sizeof fds);
    if(size<=0||size>=sizeof fds||size%sizeof(*fds))return MQText(@"Cannot verify handles",@"无法核对文件描述符");
    for(int i=0;i<size/sizeof(*fds);i++){
        if(fds[i].proc_fdtype==PROX_FDTYPE_KQUEUE)continue;
        if(fds[i].proc_fdtype!=PROX_FDTYPE_VNODE)return MQText(@"Connection, pipe or other handle",@"有连接、管道或其他句柄");
        struct vnode_fdinfo v={};
        if(proc_pidfdinfo(pid,fds[i].proc_fd,PROC_PIDFDVNODEINFO,&v,sizeof v)!=sizeof v)return MQText(@"Handle unavailable",@"无法读取句柄");
        mode_t mode=v.pvi.vi_stat.vst_mode;
        if(S_ISCHR(mode)){
            struct stat st={};
            if(!stat("/dev/null",&st)&&st.st_rdev==v.pvi.vi_stat.vst_rdev)continue;
        }
        if((!S_ISREG(mode)&&!S_ISDIR(mode))||(v.pfi.fi_openflags&FWRITE))return MQText(@"Writable file or device",@"可写文件或设备");
    }
    return nil;
}
static long long wired17(void){
    vm_statistics64_data_t vm={};mach_msg_type_number_t count=HOST_VM_INFO64_COUNT;
    mach_port_t host=mach_host_self();
    kern_return_t result=host_statistics64(host,HOST_VM_INFO64,(host_info64_t)&vm,&count);
    mach_port_deallocate(mach_task_self(),host);
    return result==KERN_SUCCESS?((uint64_t)vm.wire_count*vm_page_size>>20):0;
}
