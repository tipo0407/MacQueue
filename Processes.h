#import <mach/mach_time.h>
// Visible processes, in-memory inventory. No arguments, environment, project or window data.
#import <libproc.h>
#import <sys/proc_info.h>
static NSString *owner15(NSString *s){
    NSString *n=s.lowercaseString;
    if([n isEqual:@"claude"]||[n isEqual:@"claude-code"]||[n hasPrefix:@"claude helper"])return @"Claude";
    if([n isEqual:@"chatgpt"]||[n hasPrefix:@"chatgpt helper"]||[n isEqual:@"codex"]||[n hasPrefix:@"codex helper"]||[n hasPrefix:@"codex ("])return @"Codex";
    if([n hasPrefix:@"antigravity"]||[n isEqual:@"agy"]||[n hasPrefix:@"agy-desktop"])return @"Antigravity";
    return nil;
}
static BOOL isTool15(NSString *s){
    return matches(s.lowercaseString,@"^(node|deno|bun|npm|yarn|pnpm|vite|esbuild|watchman|python[0-9.]*|ruby|php|java|gradle|swiftc|clang[+]*|cargo|rustc|go|bash|zsh|sh|chromedriver|ffmpeg|tsx|uv|webpack|next-server)$");
}
// proc_taskinfo reports Mach absolute time ticks. Apple silicon and Intel
// have different timebases. Convert only elapsed ticks to avoid precision loss.
static double nanosPerTick15(void){
    static double ratio;static dispatch_once_t once;
    dispatch_once(&once,^{mach_timebase_info_data_t tb={};mach_timebase_info(&tb);ratio=tb.denom?(double)tb.numer/tb.denom:1.;});
    return ratio;
}
#import "Probe17.h"
#import "Trend18.h"
#import "Predict30.h"
#import "Tasks20.h"
#import "TaskTree21.h"
static NSDictionary *rank15(NSDictionary *items,NSString *key){
    NSNumber *best=@0;NSString *winner=@"";
    for(NSString *name in items)if([items[name][key] compare:best]==NSOrderedDescending){best=items[name][key];winner=name;}
    return @{@"name":winner,@"value":best};
}
@interface MQProcesses:NSObject {
    NSDictionary *prior;
    NSMutableDictionary *peaks20,*windows31;
    NSUInteger baselineGeneration31;
    double prevTime;
    BOOL limited21;
}
@property(atomic,copy) NSDictionary *report;
@property(atomic,weak) MQHistory *history31;
@property(atomic) BOOL busy;
@property(atomic) NSUInteger generation21;
-(void)scan;
-(BOOL)requestExit:(NSDictionary*)target;
-(NSDictionary*)measure:(NSDictionary*)rows time:(double)t cores:(int)cores;
@end
#import "Measure17.h"
