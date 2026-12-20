// User preferences are distinct from the adaptive model. Never learn a higher
// limit from a shared build or use predicted costs to override sensor holds.
static int foreground40(NSString *bundle){
    NSString *s=bundle.lowercaseString;
    if(!s.length)return 0;
    for(NSString *key in @[@"us.zoom.xos",@"com.microsoft.teams2",@"com.microsoft.teams",@"com.apple.facetime",@"com.cisco.webexmeetingsapp",@"com.cisco.webex2"])
        if([s isEqual:key])return 1;
    for(NSString *key in @[@"com.apple.finalcut",@"com.apple.logic10",@"com.blackmagic-design.davinciresolve",@"com.adobe.premierepro",@"com.adobe.photoshop",@"com.obsproject.obs-studio",@"org.blenderfoundation.blender",@"com.apple.imovieapp",@"com.adobe.aftereffects"])
        if([s isEqual:key]||[s hasPrefix:[key stringByAppendingString:@"."]])return 2;
    return 0;
}
static NSArray *profiles40(void){
    return @[MQText(@"Responsive",@"流畅优先"),MQText(@"Balanced",@"平衡"),MQText(@"Throughput",@"效率优先")];
}
static NSString *guardName40(int kind){
    return @[MQText(@"Off",@"未保护"),MQText(@"Meeting app",@"会议应用"),MQText(@"Creative app",@"创作应用"),MQText(@"Focus timer",@"专注计时")][MAX(0,MIN(kind,3))];
}
static BOOL validAdapter40(NSString *s){return matches(s,@"^[a-z][a-z0-9-]{1,30}$")&&![families() containsObject:s];}
static NSArray *adapters40(id raw){
    NSMutableOrderedSet *a=[NSMutableOrderedSet orderedSet];
    if([raw isKindOfClass:NSArray.class])for(id x in raw){
        if(validAdapter40(x))[a addObject:x];
        if(a.count==12)break;
    }
    return a.array;
}
@interface MQPolicy40 : NSObject
@property int style,guardKind;
@property long long focusUntil,guardUntil,reserve,extra,previous;
@property BOOL automatic,hold,restrictPair;
@property(copy) NSArray *adapters;
-(void)step:(long long)now bundle:(NSString*)bundle ram:(long long)ram free:(long long)free
        cpu:(int)cpu learned:(BOOL)learned autoMode:(BOOL)autoMode;
@end
@implementation MQPolicy40
-(void)step:(long long)now bundle:(NSString*)bundle ram:(long long)ram free:(long long)free
        cpu:(int)cpu learned:(BOOL)learned autoMode:(BOOL)autoMode {
    if(now<self.previous||now-self.previous>10){self.guardUntil=0;self.hold=NO;}
    if(now<self.previous)self.focusUntil=0;
    self.previous=now;
    int active=self.automatic?foreground40(bundle):0;
    if(active){self.guardUntil=now+12;self.guardKind=active;}
    else if(!self.automatic||now>=self.guardUntil)self.guardKind=0;
    if(now<self.focusUntil)self.guardKind=3;
    else if(self.guardKind==3)self.guardKind=0;
    long long baseReserve=MAX(1024LL,ram/12);
    long long pad=0;
    if(autoMode){
        if(self.style==0)pad=MAX(768LL,ram/16);
        else if(self.style==1||!learned)pad=MAX(256LL,ram/48);
    }
    self.extra=self.guardKind?MAX(1024LL,MIN(4096LL,ram/10)):0;
    self.reserve=baseReserve+pad+self.extra;
    self.restrictPair=self.guardKind||(autoMode&&cpu>=(self.style==0?45:self.style==1?60:70));
    // Hysteresis. Guard only new heavy work. A focus hold never changes a client deadline.
    self.hold=self.guardKind && (free<self.reserve+(self.hold?256:0)||cpu>=(self.hold?55:65));
}
@end
