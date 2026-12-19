// Only aggregate readings leave this file. There is no process control.
#import <mach/mach.h>
typedef struct {
    unsigned int prev[CPU_STATE_MAX]; BOOL primed,blocked,single;
    long long last,hot,cool,limitUntil;
    int cores,cpu,room,seconds;
    double load;
    long long compressed;
} MQCapacity;
static int utilization15(MQCapacity *c){
    host_cpu_load_info_data_t info={};mach_msg_type_number_t n=HOST_CPU_LOAD_INFO_COUNT;
    mach_port_t host=mach_host_self();
    kern_return_t r=host_statistics(host,HOST_CPU_LOAD_INFO,(host_info_t)&info,&n);
    mach_port_deallocate(mach_task_self(),host);
    if(r!=KERN_SUCCESS){c->primed=NO;return -1;}
    uint64_t total=0,idle=0;
    for(int i=0;i<CPU_STATE_MAX;i++){
        uint32_t d=info.cpu_ticks[i]-c->prev[i];c->prev[i]=info.cpu_ticks[i];total+=d;
        if(i==CPU_STATE_IDLE)idle=d;
    }
    if(!c->primed||!total){c->primed=YES;return -1;}
    return (int)llround(100.0*(total-idle)/total);
}
static long long compressed15(void){
    vm_statistics64_data_t vm={};mach_msg_type_number_t n=HOST_VM_INFO64_COUNT;
    mach_port_t h=mach_host_self();
    kern_return_t r=host_statistics64(h,HOST_VM_INFO64,(host_info64_t)&vm,&n);
    mach_port_deallocate(mach_task_self(),h);return r==KERN_SUCCESS?((uint64_t)vm.compressor_page_count*vm_page_size>>20):0;
}
// Hysteresis avoids oscillating on bursty CPU use. A large load average alone
// can reflect sleeping I/O, so it can never close the gate by itself.
static void step15(MQCapacity *c,long long now,int cpu,double load,int cores){
    BOOL startup=!c->last;
    if(now<c->last||now-c->last>5){c->hot=c->cool=c->limitUntil=0;c->blocked=NO;}
    c->last=now;c->cores=MAX(1,cores);c->cpu=cpu;c->load=load;
    BOOL hot=cpu>=90||(cpu>=85&&load>=1.5*c->cores);
    if(hot){if(!c->hot)c->hot=now;if(now-c->hot>=4)c->blocked=YES;}else c->hot=0;
    if(cpu<0){c->blocked=NO;c->cool=0;c->limitUntil=startup?0:now+10;}
    if(c->blocked&&cpu>=0&&cpu<=75){
        if(!c->cool)c->cool=now;
        if(now-c->cool>=8){c->blocked=NO;c->cool=0;}
    }else c->cool=0;
    c->seconds=c->cool?(int)MAX(0LL,c->cool+8-now):0;
    if(cpu>=75||c->blocked||(cpu>=65&&load>=1.25*c->cores))c->limitUntil=now+15;
    c->single=cpu<0||now<c->limitUntil;
}
static void sample15(MQCapacity *c,long long now){
    if(c->last==now)return;
    if(c->last && (now-c->last>5||now<c->last))c->primed=NO;
    double load=0;if(getloadavg(&load,1)!=1)load=-1;
    step15(c,now,utilization15(c),load,(int)NSProcessInfo.processInfo.activeProcessorCount);
    c->compressed=compressed15();
}
// A planning estimate for additional lightweight sessions, separate from
// heavy task permits. Budget 384 MiB and 0.25 logical CPU per light agent.
static int room15(MQCapacity c,long long budget,int pressure,BOOL recovering){
    if(c.blocked||c.cpu<0||pressure!=1||recovering||budget<=0)return 0;
    int byCPU=MAX(0,85-c.cpu)*c.cores/25;
    return (int)MIN(budget/384,byCPU);
}
