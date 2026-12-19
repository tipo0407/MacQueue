// All settings, profiles, synthetic readings and queue records stay under a new test home.
'use strict';
const assert=require('node:assert/strict'), fs=require('node:fs'),p=require('node:path'),cp=require('node:child_process');
const sleep=ms=>new Promise(r=>setTimeout(r,ms)), n=o=>Object.keys(o||{}).length;
const home=fs.mkdtempSync(p.join(require('node:os').tmpdir(),'mq16-tests-'));
const env={HOME:home,PATH:'/usr/bin:/bin'}, root=home+'/Library/Application Support/MacQueue/';
const paths={google:home+'/.gemini/config/hooks.json',codex:home+'/.codex/hooks.json',claude:home+'/.claude/settings.json'};
const read=f=>JSON.parse(fs.readFileSync(f)), put=(f,d)=>{fs.mkdirSync(p.dirname(f),{recursive:true});fs.writeFileSync(f+'.new',JSON.stringify(d));fs.renameSync(f+'.new',f)};
const jobs=()=>read(root+'jobs.json');
const stats=field=>Object.values(jobs().daily12).reduce((v,d)=>v+(d.google?.[field]||0),0);
const now=()=>Date.now()/1000;
const src=p.join(__dirname,'Agent.pl');
const config=(...args)=>cp.execFileSync('/usr/bin/perl',['-f',src,...args],{env});
const pre=d=>(d.hooks||d['macqueue-local-v1']).PreToolUse.at(-1).hooks[0];
const until=async cond=>{for(let i=0;i<120;i++){if(cond())return;await sleep(50)}throw Error('condition timed out')};
let ctl={on:1,collect:1,pressure:2,slots:2,wait16:true,joint15:true,cpuPct:41,cpuHold:0};
let stale=false;
function signal(overrides={}){Object.assign(ctl,overrides);put(root+'control.json',{...ctl,measured:stale?1:Math.floor(now())})}
const pulse=setInterval(signal,400);pulse.unref();
const pending=new Set();
function hook(id,post=false,script=root+'Agent.pl',cmd='make build'){
 const c=cp.spawn('/usr/bin/perl',['-f',script,'hook','google'],{env});pending.add(c);
 const toolCall={name:'run_command',args:{CommandLine:cmd},id};
 c.stdin.end(JSON.stringify({hookEventName:post?'PostToolUse':'PreToolUse',conversationId:'not-in-state',toolCall}));
 let text='',err='';c.stdout.on('data',b=>text+=b);c.stderr.on('data',b=>err+=b);
 const done=new Promise(resolve=>c.on('close',(rc,sig)=>{pending.delete(c);resolve({rc,sig,text,err})}));
 return {c,done};
}
async function passed(h){let r=await h.done;assert.equal(r.rc,0);assert.equal(r.text,'');assert.equal(r.err,'')}
async function main(){
 const original={};
 for(const [a,path] of Object.entries(paths)){
    config('attach',a);let doc=read(path);assert.equal(pre(doc).timeout,14520);
    pre(doc).timeout=540;doc.other={privately:'preserve'};
    (doc.hooks||doc['macqueue-local-v1']).PreToolUse.unshift({hooks:[{type:'command',command:'echo unrelated',timeout:540}]});
    put(path,doc);original[a]=fs.readFileSync(path,'utf8');
 }
 config('inspect');
 assert.deepEqual(read(root+'legacy16.json'),{codex:1});
 for(const [a,path] of Object.entries(paths)){
    let d=JSON.parse(original[a]);if(a!=='codex')pre(d).timeout=14520;
    assert.deepEqual(read(path),d);
 }
 assert.equal(fs.readFileSync(paths.codex,'utf8'),original.codex);
 config('extend','codex');assert.equal(pre(read(paths.codex)).timeout,14520);
 assert.deepEqual(read(root+'legacy16.json'),{});
 config('inspect');assert.equal(fs.readdirSync(root+'Backups').length,3);
 for(const a in paths)assert.ok(fs.readdirSync(root+'Backups').some(f=>f.startsWith(a+'-')&&fs.readFileSync(root+'Backups/'+f,'utf8')===original[a]));
 const disabled=JSON.parse(original.google);disabled['macqueue-local-v1'].enabled=false;
 put(paths.google,disabled);config('inspect');assert.deepEqual(read(paths.google),disabled);
 const custom=JSON.parse(original.google);pre(custom).timeout=1200;
 put(paths.google,custom);config('inspect');assert.deepEqual(read(paths.google),custom);
 put(paths.google,JSON.parse(original.google));config('inspect');
 console.log('PASS migration, backups, Codex opt-in, idempotence, custom and disabled hooks');
 signal();put(root+'jobs.json',{});
 let cancel=hook('cancel');await until(()=>n(jobs().wait)===1);
 const duplicate=await hook('cancel').done;assert.equal(JSON.parse(duplicate.text).decision,'deny');assert.equal(n(jobs().wait),1);
 cancel.c.kill('SIGTERM');await cancel.done;
 let next=hook('next');await until(()=>stats('lostWaiter')===1&&n(jobs().wait)===1);
 assert.equal(Object.values(jobs().wait)[0].max16,14400);
 stale=true;signal({pressure:1});await sleep(1200);assert.equal(n(jobs().wait),1);
 stale=false;signal({cpuHold:1});await sleep(560);assert.equal(n(jobs().wait),1);
 signal({cpuHold:0,hold:now()+1.1});await sleep(720);assert.equal(n(jobs().wait),1);
 await passed(next);assert.equal(n(jobs().run),1);assert.equal(JSON.parse((await hook('next').done).text).decision,'deny');
 await passed(hook('next',true));assert.equal(n(jobs().run),0);
 console.log('PASS duplicate pending and active requests denied, cancellation, stale reading, CPU and cool-off');
 // Accelerate only the monotonic clock of a temporary copy after the first loop.
 const source=fs.readFileSync(src,'utf8'), fake=home+'/accelerated.pl';
 function speed(seconds){
  const changed=source.replace('my $elapsed16=clock_gettime(CLOCK_MONOTONIC)-$start;', 'my $elapsed16=clock_gettime(CLOCK_MONOTONIC)-$start+($first?0:'+seconds+');');
  assert.notEqual(changed,source);fs.writeFileSync(fake,changed)
 }
 speed(14401);
 for(const reason of ['Memory','CPU','Slot','Sensor']){
    stale=reason==='Sensor';signal({pressure:reason==='Memory'?4:1,cpuHold:reason==='CPU'?1:0,hold:0});
    if(reason==='Slot'){const j=jobs();j.next=now()+90;put(root+'jobs.json',j)}
    const res=await hook('limit'+reason,false,fake).done;
    assert.equal(JSON.parse(res.text).decision,'deny');assert.equal(stats('expired'+reason),1);assert.equal(n(jobs().wait),0);
 }
 console.log('PASS 4 h cutoff and reason counters using accelerated clock');
 stale=false;signal({pressure:4,cpuHold:0});put(root+'jobs.json',{});speed(1801);
 const batch=[];
 for(let i=0;i<16;i++){batch.push(hook('burst'+i,false,fake));await until(()=>n(jobs().wait)===i+1)}
 await until(()=>stats('longQueued')===16);
 await passed(hook('light',false,src,'git status'));assert.equal(n(jobs().run),0);
 signal({pressure:2});await sleep(1100);assert.equal(n(jobs().wait),16);
 signal({pressure:1,hold:now()+1});await sleep(500);assert.equal(n(jobs().wait),16);
 for(let i=0;i<16;i++){
  await passed(batch[i]);assert.equal(n(jobs().run),1);assert.equal(n(jobs().wait),15-i);
  if(i===0){signal({pressure:4});await sleep(3500);assert.equal(n(jobs().wait),15);signal({pressure:1,hold:now()+.9})}
  await passed(hook('burst'+i,true));assert.equal(n(jobs().run),0);
 }
 assert.equal(stats('returned'),16);assert.equal(stats('longResumed'),16);assert.equal(stats('expired'),0);
 assert.ok(!/not-in-state|make build|git status|burst\d+/.test(JSON.stringify(jobs())));
 console.log('PASS 16 long-wait Antigravity requests, pressure relapse, FIFO, single release, 16 returns and 0 expirations');
}
const limit=setTimeout(()=>{console.error('Long-wait regression timed out');for(const c of pending)c.kill();process.exit(1)},110000);
main().then(()=>{clearTimeout(limit);clearInterval(pulse)}).catch(e=>{console.error(e);for(const c of pending)c.kill();process.exit(1)});

