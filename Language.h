#include <stdatomic.h>
static _Atomic(bool) chineseUI;
static inline NSString *MQText(NSString *en,NSString *zh) { return chineseUI ? zh : en; }
// Sync logic keeps its existing status codes regardless of language changes.
static NSString *statusText(NSString *s){
    if(chineseUI||!s.length)return s;
    static NSDictionary *map;static dispatch_once_t once;
    dispatch_once(&once,^{map=@{
        @"旧配置待恢复 · 将重试":@"Restore pending",
        @"正在检查 iCloud Drive":@"Checking iCloud Drive",
        @"正在检查":@"Checking",
        @"未启用":@"Off",
        @"iCloud 已关":@"iCloud off",
        @"仅本机记录":@"Local only",
        @"已暂停采集":@"Stats paused",
        @"未能创建本机记录目录":@"Cannot create stats folder",
        @"本机保存失败，请检查磁盘":@"Save failed · Check disk",
        @"设备编号不可读":@"Cannot read device ID",
        @"已上传 ":@"Uploaded ",
        @"待命 · iCloud 已恢复":@"Ready · iCloud restored",
        @"无法写入设备目录":@"Cannot write device folder",
        @"同步暂停":@"Sync paused",
        @"部分未同步 · 将重试":@"Partial sync · Retrying",
        @"已写入云盘 · 等待上传":@"Pending upload",
        @"等待本机首份记录":@"Waiting for first report",
        @"备用同步中":@"Backing up",
        @"检查其他设备":@"Checking other Macs",
        @"正在同步":@"Syncing",
        @"云盘不可用 · 已存本机":@"iCloud offline · Saved locally",
        @"云盘目录不可写 · 已存本机":@"iCloud read-only · Saved locally",
        @"仓库公开 · 已阻止上传":@"Public repo · Blocked",
        @"隐私检查未通过 · 暂停上传":@"Privacy check failed",
        @"连接失败 · 请检查授权或网络":@"Check access or network",
        @"仓库标识已变 · 暂停同步":@"Repo changed · Paused",
        @"未同步 · 将重试":@"Sync failed · Retrying",
        @"同步配置已更改":@"Settings changed",
        @"需安装 Apple 命令行工具":@"Developer tools needed",
        @"请连接本机":@"Connect this Mac",
        @"远端版本冲突 · 已保留":@"Remote conflict · Kept",
        @"写入失败 · 检查写权限或稍后重试":@"Write failed · Retrying",
        @"读回不一致 · 将重试":@"Mismatch · Retrying",
        @"备用已核对 ":@"Verified ",
        @"待命 · 已检查其他设备":@"Ready · Checked peers",
        @"接收失败 · 将重试":@"Read failed · Retrying"
    };});
    if(map[s])return map[s];
    for(NSString *prefix in @[@"已上传 ",@"备用已核对 "])
        if([s hasPrefix:prefix]) return [map[prefix] stringByAppendingString:[s substringFromIndex:prefix.length]];
    return s;
}
