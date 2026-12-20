// Small native chart. The slider provides keyboard access and the text below
// it describes the selected reading without relying on colors.
@interface MQTimeline40:NSView
@property(copy) NSArray *rows;
@property NSInteger index;
@property long long event;
@end
@implementation MQTimeline40
-(void)drawRect:(NSRect)dirty {
    NSRect b=self.bounds;roundRect(b,10,[Muted colorWithAlphaComponent:.07]);
    if(!self.rows.count)return;
    double w=b.size.width-28,start=val(self.rows.firstObject,@"t");
    double scale=w/MAX(2.,val(self.rows.lastObject,@"t")-start);
    NSBezierPath *path=[NSBezierPath bezierPath];path.lineWidth=2;
    BOOL line=NO;
    for(NSUInteger i=0;i<self.rows.count;i++){
        NSDictionary *s=self.rows[i];long long t=val(s,@"t");double x=14+(t-start)*scale;
        double next=i+1<self.rows.count?14+(val(self.rows[i+1],@"t")-start)*scale:x+1;
        [tint((int)val(s,@"p")) setFill];NSRectFill(NSMakeRect(x,12,MAX(1.,next-x),9));
        double y=30+val(s,@"cpu")*.49;
        if(val(s,@"cpu")>100){line=NO;continue;}
        if(line)[path lineToPoint:NSMakePoint(x,y)];else [path moveToPoint:NSMakePoint(x,y)];
        line=YES;
    }
    [Blue setStroke];[path stroke];
    if(self.event>=start){
        double x=14+(self.event-start)*scale;
        [Muted setFill];for(int i=7;i<90;i+=6)NSRectFill(NSMakeRect(round(x),i,1,3));
    }
    if(self.index>=0&&self.index<self.rows.count){
        NSDictionary *s=self.rows[self.index];double x=14+(val(s,@"t")-start)*scale;
        [Ink setFill];NSRectFill(NSMakeRect(round(x)-1,6,2,80));
        if(val(s,@"cpu")<=100)[[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(x-4,26+.49*val(s,@"cpu"),8,8)]fill];
    }
}
@end
static NSRect box40(CGFloat x,CGFloat y,CGFloat w,CGFloat h){return NSMakeRect(x,508-y-h,w,h);}
static NSTextField *label40(NSView *view,NSString *text,int y,int h,int size,BOOL bold){
    NSTextField *l=[NSTextField wrappingLabelWithString:text];
    l.font=[NSFont systemFontOfSize:size weight:bold?NSFontWeightSemibold:NSFontWeightRegular];
    l.textColor=bold?Ink:Muted;l.frame=box40(26,y,598,h);
    l.lineBreakMode=NSLineBreakByWordWrapping;
    [view addSubview:l];return l;
}
static NSButton *action40(NSView *view,NSString *text,int x,int y,int w,id target,SEL action){
    NSButton *b=[NSButton buttonWithTitle:text target:target action:action];b.frame=box40(x,y,w,32);
    [view addSubview:b];return b;
}
static void rule40(NSView *v,int y){
    NSBox *b=[[NSBox alloc]initWithFrame:box40(26,y,598,1)];b.boxType=NSBoxSeparator;[v addSubview:b];
}
static NSString *level40(long long p){
    return p==1?MQText(@"Normal",@"正常"):p==2?MQText(@"Warning",@"警告"):p==4?MQText(@"Critical",@"危急"):MQText(@"Unknown",@"未知");
}
static NSString *span40(long long ms){
    return ms<60000?FORMAT(MQText(@"%.1f s",@"%.1f 秒"),ms/1000.):duration(ms/1000);
}
