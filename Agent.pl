#!/usr/bin/perl
use strict;
use warnings;
use utf8;
use Fcntl qw(:DEFAULT :flock O_NOFOLLOW);
use Time::HiRes qw(time sleep clock_gettime CLOCK_MONOTONIC);
use JSON::PP;
use Digest::SHA qw(sha256_hex hmac_sha256_hex);
use Encode qw(encode);
use File::Path qw(make_path);
use File::Temp qw(tempfile);
use File::Basename qw(dirname);
use POSIX ();
umask 0077;
my $json = JSON::PP->new->utf8->allow_nonref(0);
my $pretty = JSON::PP->new->utf8->canonical->pretty;
my $home = $ENV{HOME} // die "No home";
my $base = "$home/Library/Application Support/MacQueue";
my ($action,$provider) = @ARGV;
my %path = (claude=>"$home/.claude/settings.json",codex=>"$home/.codex/hooks.json",google=>"$home/.gemini/config/hooks.json");
my @apps = qw(claude codex google);
my $tag = 'macqueue-local-v1';
my $agent = "$base/Agent.pl";
# The client owns the invocation. Wait in the original hook only. Keep a
# two-minute margin for the client to handle a bounded, explicit denial.
use constant WAIT16 => 4*60*60;
use constant CLIENT16 => WAIT16+120;
my $temp;
END { unlink $temp if defined $temp && -f $temp }
sub bytes {
    my ($file,$limit) = @_;
    return undef unless -e $file || -l $file;
    die "Unsafe file: $file\n" unless -f $file && !-l $file && (-O $file || $file eq $0) && -s $file < ($limit||8388608);
    sysopen(my $fh, $file, O_RDONLY|O_NOFOLLOW) or die "$file: $!\n";
    local $/; my $b = <$fh>; close $fh; return $b // '';
}
sub obj {
    my ($file) = @_;
    my $raw=bytes($file);
    return {} if !defined $raw;
    my $j=eval{$json->decode($raw)};
    die "Invalid JSON: $file\n" unless ref $j eq 'HASH';
    return $j;
}
sub write_atom {
    my ($file,$data,$verify,$orig) = @_;
    my $dir=dirname($file);
    make_path($dir,{mode=>0700}) unless -d $dir;
    die "Unsafe directory: $dir\n" if -l $dir || !-O $dir;
    my ($fh,$fn)=tempfile("mq-XXXXXXXX",DIR=>$dir,UNLINK=>0);
    $temp=$fn; binmode $fh;
    print $fh $data or die "Write: $!";
    close $fh or die "Close: $!";
    if ($verify) {
        my $cur=bytes($file);
        die "File changed: $file\n" if defined($orig)!=defined($cur) || (defined $orig && $cur ne $orig);
    }
    rename($fn,$file) or die "Save $file: $!";
    $temp=undef;
}
sub lockfile {
    my $path=shift;
    sysopen(my $lock,"$base/$path",O_CREAT|O_RDWR|O_NOFOLLOW,0600) or die "Lock: $!";
    flock($lock,LOCK_EX) or die "Lock: $!";
    return $lock;
}
sub command {
    return '/usr/bin/perl -f "$HOME/Library/Application Support/MacQueue/Agent.pl" hook '.$_[0];
}
sub entry {
    my ($p,$event)=@_;
    my $match=$p eq 'google' ? '^(run_command|invoke_subagent)$' : '^(Bash|Agent|Task|spawn_agent)$';
    my $handler={type=>'command',command=>command($p),timeout=>($event eq 'PreToolUse'?CLIENT16:8)};
    return {matcher=>$match,hooks=>[$handler]};
}
sub owned {
    my ($e,$p)=@_;
    return 0 unless ref $e eq 'HASH' && ref $e->{hooks} eq 'ARRAY' && @{$e->{hooks}}==1;
    my $a=$e->{hooks}[0];
    return ref $a eq 'HASH' && ($a->{command}//'') eq command($p);
}
sub has {
    my ($c,$p)=@_;
    my $s= $p eq 'google' ? $c->{$tag} : $c->{hooks};
    return 0 unless ref $s eq 'HASH' && ref $s->{PreToolUse} eq 'ARRAY';
    return scalar grep {owned($_,$p)} @{$s->{PreToolUse}};
}
sub pre16 {
    my ($doc,$p)=@_;
    my $group=$doc->{$p eq 'google' ? $tag : 'hooks'};
    return unless ref $group eq 'HASH' && ref $group->{PreToolUse} eq 'ARRAY';
    my @ours=grep {owned($_,$p)} @{$group->{PreToolUse}};
    return unless @ours==1;
    return $ours[0]{hooks}[0];
}
# Only upgrade the unchanged, enabled 540-second entry shipped in 1.3–1.5.
# Codex includes timeout in its trust hash, so upgrade Codex by explicit opt-in.
sub migrate16 {
    my ($doc,$p)=@_;
    my $handler=pre16($doc,$p) or return 0;
    return 0 unless $pretty->encode($handler) eq $pretty->encode({type=>'command',command=>command($p),timeout=>540});
    my $file=$path{$p}; my $old=bytes($file);die "Missing settings" unless defined $old;
    die "Settings changed" unless $pretty->encode($json->decode($old)) eq $pretty->encode($doc);
    $handler->{timeout}=CLIENT16;
    my $backup="$base/Backups/$p-".int(time*1000)."-$$.json";
    write_atom($backup,$old,1,undef);
    write_atom($file,$pretty->encode($doc),1,$old);
    return 1;
}

# Native lifecycle entries are flat. Keep custom handlers and disabled groups intact.
sub events19 { return qw(SessionStart PreInvocation Stop) }
sub handler19 { return {type=>'command',command=>command('google'),timeout=>5} }
sub install19 {
    my ($g,$add)=@_;
    for my $ev (events19()) {
        my $handlers=$g->{$ev}//[];
        die "Unexpected lifecycle format" unless ref($handlers) eq 'ARRAY';
        my @others=grep {ref($_) ne 'HASH'||($_->{command}//'') ne command('google')} @$handlers;
        push @others,handler19() if $add;
        if(@others){$g->{$ev}=\@others}else{delete $g->{$ev}}
    }
}
sub migrate19 {
    my ($doc)=@_;
    my $g=$doc->{$tag};
    return unless ($g->{enabled}//1);
    for my $key (keys %$g){return unless $key=~/^(PreToolUse|PostToolUse|enabled)$/}
    for my $k (qw(PreToolUse PostToolUse)){
        return unless $pretty->encode($g->{$k}) eq $pretty->encode([entry('google',$k)]);
    }
    my $f=$path{google};my $old=bytes($f);
    return unless defined $old && $pretty->encode($json->decode($old)) eq $pretty->encode($doc);
    install19($g,1);
    write_atom("$base/Backups/google-life-".int(time*1000)."-$$.json",$old,1,undef);
    write_atom($f,$pretty->encode($doc),1,$old);
}
sub configure {
    my ($mode,$p)=@_;
    my $file=$path{$p};
    die "Unexpected app" unless $file;
    my $old=bytes($file);
    return if $mode eq 'detach' && !defined $old;
    my $doc=defined $old ? eval{$json->decode($old)} : {};
    die "Invalid JSON: $file\n" unless ref($doc) eq 'HASH';
    return if $mode eq 'detach' && !has($doc,$p);
    my $key=$p eq 'google' ? $tag : 'hooks';
    die "Unexpected $key format\n" if exists $doc->{$key} && ref($doc->{$key}) ne 'HASH';
    my $group=$doc->{$key}//={};
    if ($p eq 'google' && keys %$group && !has($doc,$p)) {die "Hook group name in use\n"}
    for my $e ('PreToolUse','PostToolUse', ($p eq 'claude' ? ('PostToolUseFailure') : ())) {
        my $ar=$group->{$e}//[];
        die "Unexpected $e format\n" unless ref $ar eq 'ARRAY';
        my @kept=grep {!owned($_,$p)} @$ar;
        if ($mode eq 'attach') { push @kept,entry($p,$e) }
        if (@kept) {$group->{$e}=\@kept} else {delete $group->{$e}}
    }
    install19($group,$mode eq 'attach') if $p eq 'google';
    if ($p eq 'google' && $mode eq 'attach' && exists $group->{enabled}){$group->{enabled}=JSON::PP::true}
    if (!keys %$group) {delete $doc->{$key}}
    my $out=$pretty->encode($doc);
    if ($mode eq 'attach') {
        my $helper=bytes($0);
        die "Missing hook resource" if !defined $helper;
        write_atom($agent,$helper) if (bytes($agent)//'') ne $helper;
    }
    if (defined $old) {
        return if $old eq $out;
        my $backup="$base/Backups/$p-".int(time*1000)."-$$.json";
        write_atom($backup,$old,1,undef);
    }
    write_atom($file,$out,1,$old);
}
sub setup {
    my ($mode,$p)=@_;
    make_path($base,{mode=>0700}) unless -d $base;
    die "Unsafe application support" if -l $base || !-O $base;
    my $lock=lockfile('settings.lock');
    if ($mode eq 'attach' || $mode eq 'detach') { configure($mode,$p) }
    my (%status,%legacy);
    for my $a (@apps) {
        my $d=eval{obj($path{$a})};
        $status{$a}=$@ ? -1 : has($d,$a) ? 1 : 0;
        if($a eq 'google' && $status{$a}==1 && !($d->{$tag}{enabled}//1)){$status{$a}=0}
        if($status{$a}==1){
            my $h=pre16($d,$a);
            if($h && ($h->{timeout}//0)==540){
                if(($mode eq 'inspect' && $a ne 'codex')||($mode eq 'extend' && $a eq 'codex')) {
                    my $ok=eval{migrate16($d,$a)};
                    $legacy{$a}=1 unless $ok;
                }else{$legacy{$a}=1}
            }
        }
    }
    if($mode eq 'extend' && ($legacy{codex}||$status{codex}!=1)){die "Cannot update custom Codex hook"}
    write_atom("$base/legacy16.json",$json->encode(\%legacy));
    # Refresh a previous version's helper without rewriting its approved hook entries.
    if ($mode eq 'inspect' && grep { $_==1 } values %status) {
        my $helper=bytes($0);
        die "Missing hook resource" unless length($helper);
        write_atom($agent,$helper) if (bytes($agent)//'') ne $helper;
    }
    if($mode eq 'inspect' && $status{google}==1){
        eval {migrate19(obj($path{google}))};
    }
    write_atom("$base/links.json",$json->encode(\%status));
}

# Only inspect a proposed tool's name and command to classify demand.
# Persist the provider, type, timestamps and a digest of the call ID only.
# A bounded lexical scan, never evaluate the command. Check each executable,
# not ordinary words in an echo, grep, git message or quoted string.
sub task_kind {
    my ($name,$cmd)=@_;
    return 'agent' if $name =~ /^(?:Agent|Task|spawn_agent|invoke_subagent)$/;
    return '' unless $name eq 'Bash' || $name eq 'run_command';
    return '' if !defined $cmd || ref $cmd || !length $cmd;
    return scan_line(substr($cmd,0,131072),0);
}
sub scan_line {
    my ($cmd,$depth)=@_;
    return '' if $depth>3;
    $cmd =~ s/\\\n/ /g;
    my (@args,$word,$kind); $word='';
    my $flush=sub {
        if(length $word){push @args,$word;$word=''}
    };
    # Separators inside a quote are data. Ordinary command substitutions
    # outside quotes are split into their own command segments.
    while ($cmd =~ /\G('(?:[^']*)'|"(?:[^"\\]++|\\.)*"|\\.|\#[^\n]*|[ \t\r]++|[\n;|&()\x60]|[^'"\s;|&()\\\x60\#]++|.)/gcs) {
        my $t=$1;
        if($t =~ /^[ \t\r]/){$flush->();next}
        next if substr($t,0,1) eq '#' && !length($word);
        if($t =~ /^[\n;|&()\x60]/) {
            $flush->(); $kind=classify_words($depth,@args);
            return $kind if $kind;
            @args=(); next;
        }
        if ($t =~ /^['"]/ && length($t)>1) {
            if (substr($t,0,1) eq '"' && $t =~ /\$\(([^()]+)\)/) {
                $kind=scan_line($1,$depth+1);return $kind if $kind
            }
            $t=substr($t,1,-1);
        } elsif($t =~ /^\\/){$t=substr($t,1)}
        $word.=$t;
    }
    $flush->();
    return classify_words($depth,@args);
}
sub classify_words {
    my ($depth,@args)=@_;
    while(@args) {
        my $exe=lc shift @args; next if $exe=~/^[a-z_]\w*=/; $exe=~s{.*/}{};
        next if $exe =~ /^(?:env|time|command|exec|nohup|nice|sudo|xcrun|npx|corepack|then|do|if|!|uvx)$/ || $exe =~ /^(?:[\w.]+=|-)/;
        if ($exe =~ /^(?:bash|sh|zsh|fish)$/) {
            while(@args>1){my $op=shift @args;return scan_line($args[0],$depth+1) if $op=~/^-\w*c$/}
            return '';
        }
        if($exe eq 'uv' && @args && $args[0] eq 'run'){shift @args;next}
        if($exe eq 'timeout' && @args){shift @args;next}
        return '' if @args && $args[0]=~/^(?:--help|--version|-h|-V|help|version)$/;
        my $args=join(' ',@args);
        # Lightweight inspection and service starts use distinct admission rules.
        return '' if $args =~ /(?:^|\s)(?:--help|--version)(?:\s|$)/;
        return '' if $exe eq 'xcodebuild' && $args =~ /(?:^|\s)-(?:version|list|showsdks|showdestinations|showBuildSettings|showTestPlans|help)(?:\s|$)/;
        if ($exe =~ /^(?:docker|docker-compose|podman|podman-compose)$/) {
            my @a=@args;
            my $compose=$exe=~/-compose$/;
            while(@a){
                my $w=shift @a;
                if($w=~/^(?:-f|-p|-H|-c|--context|--host|--project-name|--env-file|--project-directory|--file|--profile|--config)$/){shift @a;next}
                next if $w=~/^-/;
                if($w eq 'compose'){$compose=1;next}
                next if $w=~/^(?:container|image|buildx)$/;
                return 'service' if $w=~/^(?:run|start|restart)$/||($compose&&$w eq 'up');
                return 'build' if $w=~/^(?:build|pull|push|load|import|bake)$/;
                return scan_line(join(' ',@a[1..$#a]),$depth+1) if $w eq 'exec' && @a>1;
                return '';
            }
            return '';
        }
        if($exe=~/^(?:npm|pnpm|yarn|bun)$/){
            my @a=@args;
            while(@a){
                my $w=shift @a;
                if($w=~/^(?:-C|-w|--prefix|--workspace|--filter|--cwd|--dir)$/){shift @a;next}
                next if $w=~/^(?:-|$)/ || $w=~/^(?:run|run-script|exec|dlx)$/;
                return 'service' if $w=~/^(?:dev|serve|start|preview|watch|storybook)(?:$|[:.])/i;
                return '' if $w=~/^(?:ls|list|show|view|info|why|config|get|help|outdated|explain|search)$/;
                last;
            }
        }
        if($exe=~/^(?:node|nodejs|tsx|ts-node|deno|bun)$/ && @args && $args[0]!~/^-(?:p|e|c|i|r|h|v|-(?:print|eval|check|require))$/){
            my ($script)=grep {$_!~/^-/&&$_ ne 'run'} @args;
            return 'service' if defined $script && $script=~m{(?:^|/)(?:dev|serve|server|watch|start)\.[cm]?[jt]sx?$}i;
            return 'build' if defined $script && $script=~m{(?:^|/)(?:build|bundle|compile|test|train|render|benchmark)(?:[-_][\w-]+)?\.[cm]?[jt]sx?$}i;
        }
        return 'service' if $exe=~/^(?:http\.server|uvicorn|gunicorn|http-server|webpack-dev-server)$/;
        return 'service' if $exe=~/^(?:vite|next|nuxt|astro)$/ && $args=~/^(?:$|-|(?:dev|start|preview|serve)(?:\s|$))/;
        return 'service' if $exe=~/^(?:webpack|tsc|rollup)$/ && $args=~/(?:^|\s)(?:-w|--watch)(?:\s|$)/;
        if ($exe =~ /^python(?:\d+(?:\.\d+)*)?$/) {
            shift @args while @args && $args[0] =~ /^-(?:B|u|I|q|E)$/;
            return '' unless @args;
            if($args[0] eq '-m'){shift @args;next}
            return $args[0]=~m{(?:^|/)(train|build|index|render)\.py$}i?'build':'';
        }
        if ($exe =~ /^(?:unittest|pytest|py\.test|jest|vitest)$/) {
            return 'build' if $args=~/(?:playwright|e2e|integration|selenium)/i || $args=~/(?:^|\s)(?:discover|--?n(?:\s|\d|=)|--(?:workers|maxWorkers|numprocesses|browser|cov|parallel))/i;
            my @targets=grep { $_ !~ /^(?:-[qvsfx]+|--quiet|--verbose|--runInBand|run|--run)$/ } @args;
            return '' if @targets==1 && $targets[0]=~m{^[\w./:-]+\.(?:py|[jt]sx?)(?:::[\w.:-]+)?$}i;
            return 'build';
        }
        if ($exe =~ /^(?:make|gmake|ninja)$/) {
            return '' if $args=~/(?:^|\s)(?:--dry-run|--just-print|-[nq])(?:\s|$)/ || $args=~/^(?:list|status|help)$/;
            return 'build';
        }
        return 'build' if $exe =~ /^(?:xcodebuild|tsc|webpack|rollup|rustc|clang\+\+|ffmpeg|cypress|chromium|puppeteer|compileall|build)$/;
        return 'build' if $exe=~/^(?:next|vite|playwright|flutter)$/ && $args!~/^(?:show-report|list|devices|doctor)(?:\s|$)/;
        return 'build' if $exe eq 'cmake' && $args=~/--build/;
        return 'build' if $exe=~/^(?:pip3?|uv)$/ && $args=~/\b(?:sync|install)\b/;
        return 'build' if $exe=~/^(?:npm|pnpm|bun|yarn|cargo|swift|go|dotnet|mvn|gradle|gradlew|bazel)$/ &&
          $args=~/(?:^|\s)(?:test|build|ci|install|typecheck|check|lint|e2e|bundle|archive|compile|package|clippy|assemble|buildx|verify|playwright|vitest|jest|webpack|tsc)(?:$|[\s:.-])/i;
        return '';
    }
    return '';
}

my $bridge40;
sub deny {
    if($bridge40){$bridge40->{decision}='deny';return}
    my ($p,$reason)=@_;
    my $msg="MacQueue: $reason. This operation did not start. Do not bypass the queue or replay it automatically.";
    my $r=$p eq 'google' ? {decision=>'deny',reason=>$msg}
        : {hookSpecificOutput=>{hookEventName=>'PreToolUse',permissionDecision=>'deny',permissionDecisionReason=>$msg}};
    print $json->encode($r),"\n";
}
# Aggregates only. No raw command, tool input, project path or call IDs are
# copied to a report. Day keys are local calendar dates. Existing v1.1
# lifetime counts are deliberately not backfilled into the first day.
sub day_counts {
    my ($q,$app,$now,$collect)=@_;
    return {} unless $collect && ($app//'') =~ /^(?:claude|codex|google|community)$/;
    my $day=POSIX::strftime('%Y-%m-%d',localtime($now));
    my $stats=$q->{daily12}//={};
    my @prev=sort grep {$_ ne $day} keys %$stats;
    while(@prev>2){delete $stats->{shift @prev}}
    return $stats->{$day}{$app}//={};
}
sub record_wait {
    my ($stats,$ms)=@_;
    $stats->{waitMs}+=$ms;
    $stats->{waitMaxMs}=$ms if $ms>($stats->{waitMaxMs}//0);
    $stats->{waitOver60}++ if $ms>=60000;
}

# Only bind events to the observed desktop app. Native hooks may also fire
# from an unrelated CLI. Do not read any process arguments.
sub desktop19 {
    my ($pid)=@_;
    return 0 unless $pid && $pid>1;
    my $p=getppid();
    open(my $f,'-|','/bin/ps','-axo','pid=,ppid=') or return 0;
    my %up;while(<$f>){$up{$1}=$2 if /^\s*(\d+)\s+(\d+)\s*$/}
    close $f or return 0;
    for(1..40){return 1 if $p==$pid;last if $p<=1;$p=$up{$p}//0}
    return 0;
}
# Legacy controllers coupled telemetry to admission. In 2.1 the two
# decisions are independent. A stale controller never accepts evidence.
sub tracking21 {
    my ($c,$p)=@_;
    return 0 unless ($c->{links}{$p}//0)==1;
    return $c->{track21} if exists $c->{track21};
    return $c->{on} && $c->{collect};
}
sub lifecycle19 {
    my ($in,$ev)=@_;
    my $ctrl="$base/control.json";my $out="$base/activity19.json";
    my $lock=lockfile('activity19.lock');
    my $c=obj($ctrl);my $scope=$c->{scope19}//'';
    return unless $scope=~/^[A-F0-9-]{36}$/ && (exists $c->{track21} ? tracking21($c,'google') : $c->{on} && ($c->{links}{google}//0)==1);
    my $elapsed=time-((stat($ctrl))[9]//0);return if $elapsed< -1 || $elapsed>8;
    my $doc=obj($out);
    $doc={scope=>$scope,entries=>{}} if ($doc->{scope}//'') ne $scope;
    my $m=$doc->{entries};
    my $cid=$in->{conversationId};
    my $now=time;
    if(!defined $cid || ref $cid || !length($cid) || length($cid)>512 || !desktop19($c->{desktop19})){
        # Ambiguous events can only prevent a restart.
        $doc->{uncertain}=$now;
    }else{
        my $key=sha256_hex(encode('UTF-8',"$scope\0$cid"));
        if(!exists $m->{$key} && keys(%$m)>=256){$doc->{overflow}=1}
        else{
            my $item=$m->{$key}//={};
            my $stop=$ev eq 'Stop';
            my $seen=$ev eq 'PreInvocation' || $ev eq 'SessionStart';
            $item->{seen}=1 if $seen;
            my $ok=$stop && $item->{seen} && JSON::PP::is_bool($in->{fullyIdle}) && $in->{fullyIdle} && !($in->{error}//'');
            $item->{state}=$ok?2:($stop && !JSON::PP::is_bool($in->{fullyIdle})?0:1);
            $item->{at}=$now;
        }
    }
    $doc->{at}=$now;
    $doc->{seq}=1+($doc->{seq}//0);
    write_atom($out,$json->encode($doc));
}

# Separate from admission. Ignore synthetic stdin delivered by another program.
# No command-line arguments or environment are read from the process table.
sub source20 {
    my ($p,$ctl)=@_;
    my $pid=getppid();
    open(my $f,'-|','/bin/ps','-axo','pid=,ppid=,comm=') or return;
    my (%up,%exe);while(<$f>){if(/^\s*(\d+)\s+(\d+)\s+(.+?)\s*$/){$up{$1}=$2;$exe{$1}=$3}}
    close $f or return;
    # A launcher shell can sit between the client and hook. Do not walk past
    # test runners, arbitrary workers, or a nested client to find a desktop.
    for(1..4){
        my $s=$exe{$pid}//'';
        last unless $s=~m{^/(?:usr/)?bin/(?:sh|zsh|bash|env|dash)$};
        $pid=$up{$pid}//0;
    }
    my $s=$exe{$pid}//'';
    return unless $pid>1 && (
       ($p eq 'google' && $s=~m{(?:^|/)(?:Antigravity\.app/Contents/Resources/bin/language_server|agy)$} || ($p eq 'google' && $s eq 'language_server' && $up{$pid}==($ctl->{desktop19}//0))) ||
       ($p eq 'codex' && $s=~m{(?:^|/)codex$}) ||
       ($p eq 'claude' && $s=~m{(?:^|/)(?:claude|claude-code)$}));
    my $k=$up{$pid}//0;
    for(1..6) {
        last if $k<=1;
        my $n=$exe{$k}//'';
        return ($pid,2) if ($p eq 'google' && $k==($ctl->{desktop19}//0) && $n=~m{/Antigravity\.app/Contents/MacOS/Antigravity$}) ||
          ($p eq 'codex' && $n=~m{/(?:ChatGPT|Codex)\.app/Contents/MacOS/(?:ChatGPT|Codex)$}) ||
          ($p eq 'claude' && $n=~m{/Claude\.app/Contents/(?:MacOS/Claude|Frameworks/Claude Helper[^/]*/Contents/MacOS/Claude Helper[^/]*)$});
        last if $n=~m{(?:^|/)(?:codex|claude|agy|language_server)$};
        $k=$up{$k}//0;
    }
    return ($pid,1);
}
sub descriptor20 {
    my ($cmd,$kind,$name)=@_;
    $cmd='' if ref $cmd; $cmd=substr($cmd//'',0,8192);
    # Fixed task categories. Only a restricted Python script basename can be
    # displayed locally. Never retain flags, code, prompts or working paths.
    my $label='';
    my $py=$cmd=~m{(?:^|[\s;&|(/])python(?:[23](?:\.\d+)?)?(?:["']?[\s]|$)}i;
    if($py && $cmd=~m{(?:^|[\s;&|(/])python(?:[23](?:\.\d+)?)?["']?\s+(?:-[BuIOqE]+\s+)*["']?(?:[^\s"';&|]*/)?([a-zA-Z0-9_][a-zA-Z0-9_.-]{0,43}\.py)(?=["'\s;&|]|$)}i){$label=$1}
    my $code=$kind eq 'agent'?8:
        $cmd=~m{(?:^|[\s/])(?:pytest|unittest|py\.test)(?:\s|$)}i?3:
        $py && $cmd=~m{(?:train|fit)(?:[_.-])}i?4:
        $py && $cmd=~m{(?:render|video|transcode)(?:[_.-])}i?5:
        $py && $cmd=~m{(?:index|process|convert|analy[sz]e|extract|export|data)(?:[_.-])}i?6:
        $py && $cmd=~m{\s-c\s}?2:$py?1:
        $cmd=~/\b(?:playwright|puppeteer|cypress)\b/i?9:
        $kind eq 'service'?10:$cmd=~/\b(?:test|jest|vitest)\b/i?11:
        $kind eq 'build'?7:$cmd=~/^\s*(?:node|npm|pnpm|yarn|bun)\b/?12:0;
    return ($code,$label);
}
# The same memory rule is used by Shadow and real admission. Never persist
# plaintext commands, directory names, or arguments in the prediction store.
sub enabled30 {
    my ($c,$p)=@_;
    return tracking21($c,$p) && $c->{collect} && $c->{predict30} &&
      ($c->{on} || ($c->{shadow30} && $c->{monitor21}));
}
sub lookup30 {
    my ($p,$c,$meta,$name,$cmd,$in,$inp,$kind)=@_;
    return unless enabled30($c,$p) && ($name eq 'Bash'||$name eq 'run_command') &&
        !ref($cmd) && length($cmd) && length($cmd)<=131072 && $kind ne 'service';
    my $age=time-((stat("$base/control.json"))[9]//0);
    return unless $age>=-1 && $age<18 && ($c->{scope20}//'')=~/^[A-F0-9-]{36}$/;
    my ($client,$lane)=source20($p,$c);return unless $client;
    my $file="$base/predictions-v30.json";
    my $raw=bytes($file,524288);return unless defined $raw;
    my $model=$json->decode($raw);
    return unless $model->{schema}==1 && ($model->{secret}//'')=~/^[0-9a-f]{64}$/ &&
        ($model->{epoch}//'')=~/^[A-F0-9-]{36}$/;
    my $wd=$inp->{Cwd}//$inp->{cwd}//$inp->{workdir}//$inp->{WorkingDirectory}//'';
    my $root=$in->{cwd}//$in->{workspaceRoot}//'';
    return if ref($wd)||ref($root)||length($wd)>8192||length($root)>8192;
    # No absolute project directory? Do not mix relative names between sessions.
    $root='' if $wd=~m{^/};
    $root=$meta->{root} if $root!~m{^/} && $wd!~m{^/};
    my $key=hmac_sha256_hex($json->encode([$p,$name,$root,$wd,$cmd]),pack('H*',$model->{secret}));
    my $list=$model->{profiles}{$key}//[];
    return unless ref($list) eq 'ARRAY' && @$list<=8;
    my ($count,$peak)=(0,0);
    for my $x(@$list){
        next if ref($x) ne 'HASH' || ($x->{at}//'')!~/^\d{1,10}$/ || $x->{at}>time || time-$x->{at}>=14*86400;
        my $m=$x->{m}//0;next unless $m=~/^\d{1,7}$/ && $m>0 && $m<=1048576;
        $count++;$peak=$m if $m>$peak;
    }
    my $estimate=$count>=2?$peak:0;
    my $reserve=int(($estimate*115+99)/100);
    $meta->{origin30}=[$client,$lane];$meta->{scope30}=$c->{scope20};
    $meta->{plan30}={key30=>$key,epoch30=>$model->{epoch},mode30=>($c->{on}?2:1),
        samples30=>$count,estimate30=>$estimate,reserve30=>$reserve,
        managed30=>($kind eq 'build'||$estimate>=384?1:0),class30=>$meta->{class30}};
}
sub plan30 {
    my ($meta,$c,$p)=@_;
    return unless $meta && $meta->{plan30} && enabled30($c,$p) && ($c->{scope20}//'') eq $meta->{scope30}
        && ($c->{on}?2:1)==$meta->{plan30}{mode30};
    return $meta->{plan30};
}
# 0 start, 1 forecast, 2 pressure/settling, 3 CPU, 4 missing sensors, 5 queue, 6 protected foreground.
sub reason30 {
    my ($c,$plan,$run,$now,$elapsed,$stale)=@_;
    return 4 if $stale;
    return 2 if ($c->{pressure}//0)>=2 || $now<($c->{hold}//0);
    return 3 if $c->{cpuHold};
    return 6 if $c->{guardHold40};
    return 0 unless $plan && $plan->{managed30};
    my $need=$plan->{reserve30};
    my $budget=$c->{budget}//0;
    for my $r(values %$run){
        my $prev=$r->{reserve30}//0;

        $need+=$prev;
    }
    return 0 if !$need || $need<=$budget;
    # Limit a forecast-only stall on an otherwise healthy, idle machine.
    # A real sensor hold or another managed call can never be bypassed here.
    if(!keys(%$run) && $elapsed>=90){$plan->{fallback30}=1;return 0}
    return 1;
}
sub simulate30 {
    my ($plan,$d,$c,$now)=@_;
    my %active;
    for my $k(keys %{$d->{items}}){
        my $r=$d->{items}{$k};
        next unless $r->{phase}==2 && $now-$r->{go}<1800 && $r->{managed30};
        $active{$k}=$r;
    }
    my $reason=0;
    if($plan->{managed30}){
        my $age=$now-($c->{measured}//0);
        $reason=reason30($c,$plan,\%active,$now,0,$age<0||$age>=5||!$c->{pressure}||($c->{cpuPct}//-1)<0);
        my $slots=$c->{slots}//1;
        $slots=1 if $c->{cpuSingle};
        if($slots==2 && $c->{auto30} && keys %active){
            my ($r)=values %active;my $costs=$c->{costs}//{};
            my $a=$costs->{$plan->{class30}}//0;my $b=$costs->{$r->{class30}}//0;
            $slots=1 unless $age<4 && $a && $b && $a+$b<=($c->{budget}//0);
        }
        $reason||=5 if keys(%active)>=$slots || $now<($d->{next30}//0);
        $d->{next30}=$now+.35;
    }
    $plan->{reason30}=$reason;$plan->{budget30}=0+($c->{budget}//0);
}

sub trace20 {
    my ($p,$ctl,$meta,$phase)=@_;
    my $scope=$ctl->{scope20}//'';
    return unless $scope=~/^[A-F0-9-]{36}$/ && tracking21($ctl,$p);
    my ($root,$lane)=$meta->{origin30}?@{$meta->{origin30}}:source20($p,$ctl);return unless $root;
    my $lock=lockfile('tasks20.lock');
    # Re-check after the ancestry walk in case the user stopped tracking.
    my $current=obj("$base/control.json");
    my $age=time-((stat("$base/control.json"))[9]//0);
    return unless $age>=-1 && $age<18 && tracking21($current,$p) && ($current->{scope20}//'') eq $scope;
    my $dst="$base/tasks20.json";my $d=obj($dst);
    $d={scope=>$scope,items=>{},seq=>0+($d->{seq}//0)} unless ($d->{scope}//'') eq $scope;
    my $items=$d->{items};my $now=time;
    my $key=sha256_hex("$scope\0$meta->{token}");
    my $v=$items->{$key};
    my $session=substr(sha256_hex("$scope\0$meta->{session}"),0,12);
    my $baseid=substr(sha256_hex("$scope\0$meta->{root}"),0,12);
    my $pre=$phase==1 || $phase==2;
    if(!$pre) {
        return unless $v && $v->{client}==$root && $v->{app} eq $p && $v->{session} eq $session && ($v->{phase}==2 || ($phase==5 && $v->{phase}==1));
        $v->{phase}=$phase;$v->{post}=$now;
    }elsif($phase==2 && $v && $v->{phase}==1 && $v->{client}==$root && $v->{session} eq $session){
        $v->{phase}=2;$v->{go}=$now;
        $v->{solo40}=1 if $meta->{solo40};
        $v->{fallback30}=1 if $meta->{plan30} && $meta->{plan30}{fallback30};
    }else{
        return if $v && $v->{phase}<=2;
        my $plan=plan30($meta,$current,$p);
        simulate30($plan,$d,$current,$now) if $plan && !$current->{on};
        my $num=++$d->{seq};
        my $ordinal=$num;my $group=$num;
        for my $r(values %$items){
            $ordinal=$r->{ordinal} if $r->{session} eq $session;
            $group=$r->{group} if $r->{baseid} eq $baseid;
            $group=$r->{ordinal} if $r->{session} eq $baseid;
        }
        $ordinal=$group if $session eq $baseid;
        $v=$items->{$key}={app=>$p,session=>$session,baseid=>$baseid,ordinal=>$ordinal,group=>$group,seq=>$num,
            phase=>$phase,kind=>$meta->{kind},script=>$meta->{script},short=>$meta->{short},
            lane=>$lane,client=>0+$root,pre=>$now,go=>($phase==2?$now:0),%{$plan||{}}};
    }
    $v->{at}=$now;
    my %count;my $active=0;
    for my $k(sort {$items->{$b}{at}<=>$items->{$a}{at}} keys %$items){
        my $r=$items->{$k};
        if($now-$r->{at}>86400 || ($r->{phase}<=2 && $now-$r->{at}<15000 ? ++$active>128 : ++$count{$r->{app}}>40)){
            delete $items->{$k};
        }
    }
    write_atom($dst,$json->encode($d));
}


sub gate {
    my $p=shift; return unless ($path{$p} || $bridge40) && -d $base;
    my $raw=''; my $buf;
    while (!$bridge40 && (my $n=read(STDIN,$buf,65536))) {
        $raw.=$buf;
        if(length $raw>8388608){eval { lifecycle19({},'Unknown') } if $p eq 'google';return}
    }
    my $in=$bridge40 ? $bridge40->{event} : eval {$json->decode($raw)};
    if(ref $in ne 'HASH'){eval { lifecycle19({},'Unknown') } if $p eq 'google';return}
    my $g=$p eq 'google';
    my $ev=($g?$in->{hookEventName}:$in->{hook_event_name})//'';
    if($g && $ev =~ /^(SessionStart|PreInvocation|Stop|PreToolUse|PostToolUse)$/){
        eval { lifecycle19($in,$ev) };
    }elsif($g){eval { lifecycle19({},'Unknown') }}
    return unless $ev =~ /^(PreToolUse|PostToolUse|PostToolUseFailure)$/;
    my $pre=$ev eq 'PreToolUse';
    my $t= $g ? $in->{toolCall} : $in;
    return if ref $t ne 'HASH';
    my $name=($g?$t->{name}:$t->{tool_name})//'';
    my $inp=($g?$t->{args}:$t->{tool_input})//{};
    my $cmd=ref $inp eq 'HASH' ? ($inp->{CommandLine}//$inp->{command}//$inp->{cmd}//'') : '';
    my $kind=$pre?($bridge40?$bridge40->{kind}:task_kind($name,$cmd)):'';
    # Discard the original text after classification. Adaptive records only use fixed enums.
    my $family='build';
    if ($kind eq 'build') {
        $family='suite' if $cmd=~/\b(?:test|unittest|pytest|jest|vitest|check|lint|typecheck)\b/i;
        $family='web' if $cmd=~/\b(?:cypress|playwright|puppeteer|chromium|e2e)\b/i;
        $family='compute' if $cmd=~/\b(?:ffmpeg|docker|train\.py|render\.py)\b/i;
    }
    my $id=$g?$t->{id}:$t->{tool_use_id};
    my $sid=($g?$in->{conversationId}:$in->{session_id})//'';
    my $match=defined $id && !ref $id && length $id;
    my $token=sha256_hex(encode('UTF-8',join("\0",$p,$sid,($match?$id:"anon-$$-".time))));
    my $meta;
    if(!$bridge40 && $match && defined($sid) && !ref($sid) && length($sid) && length($sid)<=512){
        my $agentid=$p eq 'claude' ? ($in->{agent_id}//$sid) : $sid;
        my $rootid=$g ? ($in->{rootConversationId}//$sid) : $sid;
        $rootid=$sid if ref($rootid)||!length($rootid)||length($rootid)>512;
        $agentid=$sid if ref($agentid)||!length($agentid)||length($agentid)>512;
        my ($code,$label)=descriptor20($cmd,$kind,$name);
        my $short=$agentid=~/^[0-9a-fA-F]{8}-[0-9a-fA-F-]{27}$/ ? substr($agentid,-8) : '';
        my $bad=$ev eq 'PostToolUseFailure'||($g && ($in->{error}//'') ne '');
        my $out=$in->{tool_response};
        if(!$pre && ref($out) eq 'HASH'){
            my $exit=$out->{exit_code}//$out->{exitCode}//0;
            $bad=1 if $out->{is_error} || $out->{interrupted} || (!ref($exit) && $exit=~/^-?\d+$/ && $exit!=0);
        }
        $meta={token=>$token,session=>sha256_hex(encode('UTF-8',"$p\0$agentid")),root=>sha256_hex(encode('UTF-8',"$p\0$rootid")),short=>$short,kind=>$code,script=>$label,post=>$bad?4:3};
    }
    my $policy=obj("$base/control.json");
    if($pre && $meta && $policy->{predict30}){
        $meta->{class30}="$p.$family";
        eval {lookup30($p,$policy,$meta,$name,$cmd,$in,$inp,$kind)};
    }
    my $original=$kind;
    $kind='build' if $pre && !$kind && $meta && $meta->{plan30} && $meta->{plan30}{managed30};
    undef $inp; undef $t; undef $in; undef $raw; undef $buf; undef $sid; undef $id; undef $cmd;
    # A passive pre-call bypasses the scheduler entirely, including its lock,
    # deadlines and learning counters. A post can still owe a managed slot.
    my $owed=0;
    if(!$pre && !$policy->{on} && -f "$base/jobs.json"){
        my $j=eval{obj("$base/jobs.json")};
        $owed=1 if $j && exists $j->{run}{$token};
    }
    if(exists $policy->{track21} && !$policy->{on} && !$owed){
        eval { trace20($p,$policy,$meta,$pre?2:$meta->{post}) } if $meta && tracking21($policy,$p);
        return;
    }
    my $start=clock_gettime(CLOCK_MONOTONIC);
    my $first=1;my $solo30;
    my $limit=$bridge40?$bridge40->{limit}:WAIT16;
    if ($pre && $kind && !$bridge40) {
        my $handler=eval{pre16(obj($path{$p}),$p)};
        my $seconds=$handler ? $handler->{timeout} : undef;
        if(defined $seconds && $seconds=~/^\d+$/ && $seconds<CLIENT16){
            $limit=$seconds>120 ? $seconds-60 : ($seconds>4 ? $seconds-3 : 1);
            $limit=WAIT16 if $limit>WAIT16;
        }
    }
    my $parent=getppid();
    while (1) {
        my $lock=lockfile('jobs.lock');
        my $ctl=obj("$base/control.json");
        my $now=time;
        my $age=$now-((stat("$base/control.json"))[9]//0);
        my $fresh=$age>=-1 && $age<18;
        my $elapsed16=clock_gettime(CLOCK_MONOTONIC)-$start;
        my $linked=$bridge40 ? allowed40($ctl,$bridge40->{id}) : (!exists $ctl->{links} || ($ctl->{links}{$p}//0)==1);
        my $live=($ctl->{on}//0) && $fresh && $linked;
        my $plan=$pre?plan30($meta,$ctl,$p):undef;
        # A small command exits before the managed queue branch. Record its
        # actual arrival budget as well, even though it takes no slot.
        if($first && $plan){
            $plan->{reason30}=0;
            $plan->{budget30}=0+($ctl->{budget}//0);
        }
        $kind=$original if !$plan && !$original;
        my $q=obj("$base/jobs.json");
        my $wait=$q->{wait}//={}; my $run=$q->{run}//={};
        my $collect=($ctl->{collect}//0) && $fresh;
        my $stats=day_counts($q,$p,$now,$collect);
        my $dirty=0;
        for (keys %$wait) {
            my $r=$wait->{$_};
            # Keep a living waiter's place across wake and sampling gaps.
            my $gone=$r->{pid} && !kill(0,$r->{pid}) && $!{ESRCH};
            if($gone || ($now-$r->{seen}>15 && (!$r->{mq16} || !$r->{pid} || $now-$r->{seen}>WAIT16+180))){
                day_counts($q,$r->{app},$now,$collect)->{lostWaiter}++; delete $wait->{$_};$dirty=1;
            }
        }
        for (keys %$run) {
            if($now >= $run->{$_}{until}){day_counts($q,$run->{$_}{app},$now,$collect)->{missingReturn}++;delete $run->{$_};$q->{unconfirmed}++;$dirty=1}
        }
        my $done=1; my $reject=0;
        my $ago=$q->{seen}{$p}//0;
        if ($first && $live && $now-$ago>=15) { $q->{seen}{$p}=int($now); $dirty=1 }
        if (!$first && $parent>1 && getppid()!=$parent) {
            if($wait->{$token} && ($wait->{$token}{pid}//0)==$$){delete $wait->{$token};$stats->{lostWaiter}++;$dirty=1}
            $reject='client closed';
        } elsif ($pre && $kind && $live && (exists $run->{$token} || ($wait->{$token} && $wait->{$token}{pid}!=$$))){
            $reject='this call is already active';
        } elsif (!$pre) {
            if(my $r=delete $run->{$token}) {
                if ($r->{seq14} && $ctl->{adaptive} && $live && $collect) {
                    my $recent=$q->{done14}//=[];
                    push @$recent, {seq=>$r->{seq14},at=>$now,ok=>($ev eq 'PostToolUse' && (!$meta||$meta->{post}==3)?1:0)};
                    shift @$recent while @$recent>32;
                }
                $stats->{returned}++;

                $stats->{failureSignal}++ if $ev eq 'PostToolUseFailure';
                my $elapsed=int(1000*($now-$r->{at}));
                $stats->{runMs}+=($elapsed>0?$elapsed:0);
                $q->{returned}++;$dirty=1;
                if(!keys %$run && ($q->{ramp}//0)<$now){$q->{next}=0}
            }
        } elsif ((!$live && ($first || $fresh)) || !$kind || exists $run->{$token}) {
            if(delete $wait->{$token}){$stats->{bypassedMs40}+=int(1000*$elapsed16);$stats->{bypassed}++;$dirty=1}
            if($live && !$kind){$stats->{light}++;$q->{light}++;$dirty=1}
        } else {
            my $slot=$wait->{$token}//={at=>$now,app=>$p,type=>$kind,seq=>++$q->{counter},pid=>$$,mq16=>1,max16=>$limit};
            my $slots=($ctl->{slots}//1)==2?2:1;
            my $pressure=$ctl->{pressure}//0;
            # The menu app sets a ceiling. Enforce the pair budget under the same lock
            # used for admission, even when two callbacks arrive together.
            if ($ctl->{adaptive} && $slots==2) {
                my $map=$ctl->{costs}//{};
                my ($other)=values %$run;
                my $a=$map->{"$p.$family"}//0;
                my $b=$other ? ($map->{$other->{class14}//''}//0) : 0;
                $slots=1 unless $pressure==1 && $now>=($ctl->{measured}//0) && $now-($ctl->{measured}//0)<4
                    && $match && $kind eq 'build' && $a>0 && $b>0 && $a+$b<=($ctl->{budget}//0);
            }

            my $hold=$ctl->{hold}//0;
            my $cpuFresh=$now>=($ctl->{measured}//0) && $now-($ctl->{measured}//0)<5;
            my $cpuBlocked=$cpuFresh && $ctl->{cpuHold};
            $slots=1 if $ctl->{joint15} && (!$cpuFresh || $ctl->{cpuSingle});
            my $stale=!$fresh || ($ctl->{wait16} && (!$cpuFresh || $pressure<1 || ($ctl->{cpuPct}//-1)<0));
            my $blocked=$pressure>=2 || $now<$hold || $cpuBlocked || $stale || $ctl->{guardHold40};
            if($blocked||keys(%$run)||!$plan||$now<($q->{next}//0)){undef $solo30}
            else{$solo30//=$elapsed16}
            my $reason=reason30($ctl,$plan,$run,$now,defined($solo30)?$elapsed16-$solo30:0,$stale);
            $blocked=1 if $reason==1;
            $plan->{reason30}=$reason if $first && $plan;
            # Drain a backlog one job at a time. No probe starts on yellow or red.
            my $long=$elapsed16>=480;
            $slots=1 if $long || $now<($q->{drain16}//0);
            if($long && !$slot->{long16}){
                $slot->{long16}=1;$stats->{longQueued}++;$dirty=1;
            }
            my $spawn=$kind eq 'agent';
            my $ready=!$blocked && $now>=($q->{next}//0) && (!$spawn || $now>=($q->{spawnNext}//0));
            my ($head)=sort { $wait->{$a}{seq} <=> $wait->{$b}{seq} } keys %$wait;
            $slot->{other40}=1 if ($reason!=1 && $reason!=0) || $head ne $token || keys(%$run) || $now<($q->{next}//0);
            if ($ready && $head eq $token && scalar(keys %$run)<$slots) {
                delete $wait->{$token};
                my $tracked=$kind eq 'build' && $match;
                if ($tracked) {
                    my $r=$run->{$token}={app=>$p,until=>$now+1800,at=>$now};
                    $r->{reserve30}=$plan->{reserve30} if $plan && $plan->{reserve30};
                    if($ctl->{adaptive} && $collect){
                        $r->{seq14}=$slot->{seq};$r->{class14}="$p.$family";
                        $r->{free14}=$ctl->{headroom}//0;$r->{swap14}=$ctl->{swapMiB}//-1;
                        if(keys(%$run)>1){$_->{pair14}=1 for values %$run}
                    }
                }

                # Use completion instead of a 4s fixed gap on a healthy Mac.
                # After pressure, ramp up even when two slots are configured.
                if($long){$q->{drain16}=$now+15;$stats->{longResumed}++;$q->{longResumed}++}
                my $recover=$long||($hold>0 && $now<$hold+12)||$slot->{cpu15};
                $q->{next}=$now+($tracked?($recover?3:0.35):($spawn?1:8));
                $q->{ramp}=$kind eq 'service'?$now+8:$recover?$now+3:0;
                $stats->{services}++ if $kind eq 'service';
                $q->{spawnNext}=$now+6 if $spawn;
                $stats->{$spawn?'subagent':'heavy'}++;
                if ($slot->{queued}){
                    $meta->{solo40}=1 if $meta && $slot->{budget40} && !$slot->{other40};
                    $stats->{cpuResumed}++ if $slot->{cpu15};$stats->{resumed}++;$stats->{recovered}++ if $slot->{pressure};
                    record_wait($stats,int(1000*$elapsed16));
                    $q->{resumed}++;$q->{recovered}++ if $slot->{pressure}}
                $q->{started}++;$dirty=1;
                $q->{last}={app=>$p,at=>int($now),type=>$kind,delay=>int($now-$slot->{at})};
            } elsif ($elapsed16>=$limit) {
                my $reason=$stale?'Sensor':$pressure>=2||$now<$hold?'Memory':$cpuBlocked?'CPU':$ctl->{guardHold40}?'Foreground':'Slot';
                $stats->{expiredMs40}+=int(1000*$elapsed16);
                $stats->{"expired$reason"}++;$stats->{expired}++;
                delete $wait->{$token}; $q->{expired}++; $dirty=1;
                $reject="still waiting for resources after $limit seconds ($reason)";

            } else {
                $plan->{reason30}||=5 if $plan && $first;
                if($reason==1){$slot->{budget40}=1;$slot->{forecast30}=1;$slot->{need30}=$plan->{reserve30}}
                else{delete $slot->{forecast30};delete $slot->{need30}}
                if($ctl->{guardHold40}&&!$slot->{guard40}){$stats->{guardWait40}++;$slot->{guard40}=1;$dirty=1}
                if(!$slot->{queued}){$stats->{queued}++;$q->{queued}++;$slot->{queued}=1;$dirty=1}
                if($cpuBlocked&&!$slot->{cpu15}){$stats->{cpuQueued}++;$slot->{cpu15}=1;$dirty=1}
                if(($pressure>=2||$now<$hold)&&!$slot->{pressure}){$stats->{pressureQueued}++;$slot->{pressure}=1;$dirty=1}
                if($now-($slot->{seen}//0)>=3){$slot->{seen}=$now;$dirty=1}
                $done=0;
            }
        }
        write_atom("$base/jobs.json",$json->encode($q)) if $dirty;
        close $lock;
        if ($meta && $fresh && tracking21($ctl,$p) && ($first || $done || $reject)){
            my $phase=$reject?5:!$pre?$meta->{post}:$done?2:1;
            eval { trace20($p,$ctl,$meta,$phase) };
        }
        if ($reject) {deny($p,$reject);return}
        if($bridge40 && $done){
            $bridge40->{decision}=$pre?($live?'pass':'bypass'):'closed';
            $bridge40->{wait}=int(1000*$elapsed16);
        }
        return if $done;
        $first=0;
        sleep (($ctl->{pressure}//0)>=2?0.85:(keys %$wait>5?0.55:0.20));
    }
}

# A cooperative client owns both halves of its call. No executable, command
# arguments, arbitrary plugin path or session transcript cross this boundary.
sub allowed40 {
    my ($c,$id)=@_;
    return ref($c->{adapters40}) eq 'ARRAY' && scalar grep {$_ eq $id} @{$c->{adapters40}};
}
sub bridge40 {
    my ($id)=@_;
    die unless defined($id) && $id=~/\A[a-z][a-z0-9-]{1,30}\z/ && !$path{$id};
    my $raw='';
    while(my $n=read(STDIN,my $part,4097)){ $raw.=$part;die if length($raw)>4096 }
    my $r=$json->decode($raw);
    die unless ref($r) eq 'HASH' && !grep { !/\A(?:v|event|call|work|maxWait)\z/ || ref $r->{$_} } keys %$r;
    die unless ($r->{v}//'') eq '1' && ($r->{call}//'')=~/\A[a-zA-Z0-9_.-]{1,96}\z/;
    my $phase=$r->{event}//'';
    die unless $phase=~/\A(?:before|after|failed)\z/;
    my $limit=$r->{maxWait}//WAIT16;
    die unless $limit=~/\A[1-9]\d{0,4}\z/ && $limit<=WAIT16;
    my $pre=$phase eq 'before';
    my $work=$r->{work}//'';
    die if $pre && $work!~/\A(?:heavy|light)\z/;
    my $ctl=obj("$base/control.json");
    return {decision=>'bypass'} if $pre && (!$ctl->{on} || !allowed40($ctl,$id));
    $bridge40={id=>$id,decision=>'bypass',limit=>$limit,kind=>($work eq 'heavy'?'build':''),
      event=>{hook_event_name=>$pre?'PreToolUse':$phase eq 'failed'?'PostToolUseFailure':'PostToolUse',
      session_id=>$id, tool_use_id=>$r->{call}, tool_name=>'Bridge'}};
    gate('community');
    return {decision=>$bridge40->{decision},waitMs=>0+($bridge40->{wait}//0)};
}
if (($action//'') eq 'bridge') {
    my $r=eval{local $SIG{ALRM}=sub{die};alarm(WAIT16+60);my $out=bridge40($provider);alarm 0;$out};
    print $json->encode($r||{decision=>'error'}),"\n";
    exit 0;
}

if (($action//'') eq 'hook') {
    # No approve, rewrite or execution. An empty response leaves ordinary permissions unchanged.
    eval { local $SIG{ALRM}=sub{die "timeout"}; alarm(WAIT16+60); gate($provider); alarm 0 };
    exit 0;
}
die "Invalid mode\n" unless $action =~ /^(?:attach|detach|inspect|extend)$/;
setup($action,$provider);
