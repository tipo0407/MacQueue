#import <AppKit/AppKit.h>
// This disposable LSUIElement runs only under a fresh test directory.
int main(){@autoreleasepool{
 [NSApplication sharedApplication];
 [NSApp setActivationPolicy:NSApplicationActivationPolicyAccessory];

 [NSTimer scheduledTimerWithTimeInterval:100 repeats:NO block:^(NSTimer *timer){[NSApp terminate:nil];}];
 [NSTimer scheduledTimerWithTimeInterval:4 repeats:NO block:^(NSTimer *timer){
    NSString *dir=NSBundle.mainBundle.bundleURL.URLByDeletingLastPathComponent.path;
    for(NSString *event in @[@"PreInvocation",@"Stop"]){
      NSTask *child=[NSTask new];
      child.executableURL=[NSURL fileURLWithPath:@"/usr/bin/perl"];
      child.arguments=@[@"-f",[dir stringByAppendingPathComponent:@"Agent.pl"],@"hook",@"google"];
      child.environment=@{@"HOME":dir,@"PATH":@"/usr/bin:/bin"};
      NSPipe *input=[NSPipe pipe];child.standardInput=input;
      NSData *data=[NSJSONSerialization dataWithJSONObject:@{@"conversationId":@"test-only",@"hookEventName":event,@"fullyIdle":@YES} options:0 error:NULL];
      if([child launchAndReturnError:NULL]){[input.fileHandleForWriting writeData:data];[input.fileHandleForWriting closeFile];[child waitUntilExit];}
    }
 }];
 [NSApp run];
}return 0;}
